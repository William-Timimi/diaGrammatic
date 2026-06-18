#include "ai/OpenAiClient.h"

#include "Settings.h"  // AiProvider constants
#include "ai/AiTypes.h"  // AiRole

#include <QEventLoop>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QStringList>
#include <QTimer>
#include <QUrl>

#include <utility>

OpenAiClient::OpenAiClient(QString apiToken, QString model, int maxTokens, int timeoutMs)
    : m_apiToken(std::move(apiToken)),
      m_model(std::move(model)),
      m_maxTokens(maxTokens),
      m_timeoutMs(timeoutMs) {}

QString OpenAiClient::providerId() const {
    return QString::fromLatin1(AiProvider::OpenAi);
}

bool OpenAiClient::isEnabled() const {
    return !m_apiToken.trimmed().isEmpty();
}

QByteArray OpenAiClient::buildRequestBody(const AiRequest& request,
                                          const QString& model,
                                          int maxTokens) {
    QJsonObject root;
    root.insert("model", model);
    root.insert("max_tokens", maxTokens);
    // Request a structured JSON reply at the transport level (PRD Section 7: "AI
    // responses are requested as structured JSON"), in addition to the system
    // prompt's instruction. OpenAI's JSON mode guarantees the reply is a valid
    // JSON object, so the StructuredAiResponseParser downstream has well-formed
    // input to validate.
    {
        QJsonObject responseFormat;
        responseFormat.insert("type", QStringLiteral("json_object"));
        root.insert("response_format", responseFormat);
    }

    QJsonArray messages;

    // OpenAI Chat Completions expects the system prompt as a leading
    // {role:"system"} message rather than a dedicated top-level field. Combine
    // the system prompt with any attached context (system prompt first, then
    // workspace, then the selected-document context). Prepend nothing when all
    // are empty.
    QStringList systemParts;
    if (!request.systemPrompt.isEmpty())
        systemParts << request.systemPrompt;
    if (!request.workspaceContext.isEmpty())
        systemParts << request.workspaceContext;
    if (!request.selectedDocumentContext.isEmpty())
        systemParts << request.selectedDocumentContext;
    if (!systemParts.isEmpty()) {
        QJsonObject sys;
        sys.insert("role", QString::fromLatin1(AiRole::System));
        sys.insert("content", systemParts.join(QStringLiteral("\n\n")));
        messages.append(sys);
    }

    for (const AiMessage& m : request.messages) {
        QJsonObject msg;
        msg.insert("role", m.role);
        msg.insert("content", m.content);
        messages.append(msg);
    }
    root.insert("messages", messages);

    return QJsonDocument(root).toJson(QJsonDocument::Compact);
}

AiResponse OpenAiClient::parseHttpResponse(int statusCode,
                                           const QByteArray& body,
                                           bool networkError,
                                           const QString& networkErrorString) {
    // Try to parse the body as JSON first — the OpenAI API returns a JSON error
    // object even on HTTP error statuses, and its message is the most useful
    // (token-free) thing to show the user.
    QJsonParseError jsonErr{};
    const QJsonDocument doc = QJsonDocument::fromJson(body, &jsonErr);

    if (doc.isObject()) {
        const QJsonObject obj = doc.object();

        // API error shape: { "error": { "message": ..., "type": ... } }
        if (obj.contains("error")) {
            const QJsonObject err = obj.value("error").toObject();
            QString message = err.value("message").toString();
            if (message.isEmpty())
                message = QStringLiteral("OpenAI API request failed.");
            return AiResponse::failure(message, statusCode);
        }

        // Success shape:
        //   { "choices": [ { "message": { "role":"assistant", "content": ... } } ] }
        if (obj.contains("choices")) {
            const QJsonArray choices = obj.value("choices").toArray();
            if (!choices.isEmpty()) {
                const QJsonObject message =
                    choices.at(0).toObject().value("message").toObject();
                return AiResponse::success(message.value("content").toString());
            }
        }
    }

    // No usable JSON body. Fall back to the transport error (if any) or a
    // generic, token-free message keyed on the status code.
    if (networkError && !networkErrorString.isEmpty())
        return AiResponse::failure(networkErrorString, statusCode);
    if (statusCode != 0)
        return AiResponse::failure(
            QStringLiteral("OpenAI API request failed (HTTP %1).").arg(statusCode), statusCode);
    return AiResponse::failure(QStringLiteral("OpenAI API request failed: no response."), 0);
}

AiResponse OpenAiClient::sendMessage(const AiRequest& request) {
    if (!isEnabled()) {
        return AiResponse::failure(
            QStringLiteral("OpenAI is not configured: set an API token in Settings."), 0);
    }

    const QByteArray body = buildRequestBody(request, m_model, m_maxTokens);

    QNetworkAccessManager manager;
    QNetworkRequest req{QUrl(QString::fromLatin1(DefaultEndpoint))};
    req.setHeader(QNetworkRequest::ContentTypeHeader, QByteArrayLiteral("application/json"));
    req.setRawHeader(QByteArrayLiteral("Authorization"),
                     QByteArrayLiteral("Bearer ") + m_apiToken.toUtf8());

    QNetworkReply* reply = manager.post(req, body);

    // Block until the reply finishes or the timeout elapses, without freezing
    // the whole app: a local event loop quit by either the reply or a timer.
    QEventLoop loop;
    QTimer timer;
    timer.setSingleShot(true);
    QObject::connect(&timer, &QTimer::timeout, &loop, &QEventLoop::quit);
    QObject::connect(reply, &QNetworkReply::finished, &loop, &QEventLoop::quit);
    timer.start(m_timeoutMs);
    loop.exec();

    if (!reply->isFinished()) {
        // Timed out: abort and report a token-free failure.
        reply->abort();
        reply->deleteLater();
        return AiResponse::failure(
            QStringLiteral("OpenAI API request timed out."), 0);
    }

    const int statusCode =
        reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
    const QByteArray responseBody = reply->readAll();
    const bool networkError = reply->error() != QNetworkReply::NoError;
    const QString networkErrorString = networkError ? reply->errorString() : QString();
    reply->deleteLater();

    // Defense in depth: scrub the API token from any error message that may have
    // echoed it back (provider error body / transport error string) before it can
    // reach the UI. Success responses carry no token.
    AiResponse response =
        parseHttpResponse(statusCode, responseBody, networkError, networkErrorString);
    if (response.hasError())
        response.error.message = maskToken(response.error.message, m_apiToken);
    return response;
}
