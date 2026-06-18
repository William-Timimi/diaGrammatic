#include "ai/ClaudeAiClient.h"

#include "Settings.h"  // AiProvider constants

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

ClaudeAiClient::ClaudeAiClient(QString apiToken, QString model, int maxTokens, int timeoutMs)
    : m_apiToken(std::move(apiToken)),
      m_model(std::move(model)),
      m_maxTokens(maxTokens),
      m_timeoutMs(timeoutMs) {}

QString ClaudeAiClient::providerId() const {
    return QString::fromLatin1(AiProvider::Claude);
}

bool ClaudeAiClient::isEnabled() const {
    return !m_apiToken.trimmed().isEmpty();
}

QByteArray ClaudeAiClient::buildRequestBody(const AiRequest& request,
                                            const QString& model,
                                            int maxTokens) {
    QJsonObject root;
    root.insert("model", model);
    root.insert("max_tokens", maxTokens);

    // Combine the system prompt with any attached context into the single
    // top-level "system" field (system prompt first, then workspace, then the
    // selected-document context). Omit "system" entirely when all are empty.
    QStringList systemParts;
    if (!request.systemPrompt.isEmpty())
        systemParts << request.systemPrompt;
    if (!request.workspaceContext.isEmpty())
        systemParts << request.workspaceContext;
    if (!request.selectedDocumentContext.isEmpty())
        systemParts << request.selectedDocumentContext;
    if (!systemParts.isEmpty())
        root.insert("system", systemParts.join(QStringLiteral("\n\n")));

    QJsonArray messages;
    for (const AiMessage& m : request.messages) {
        QJsonObject msg;
        msg.insert("role", m.role);
        msg.insert("content", m.content);
        messages.append(msg);
    }
    root.insert("messages", messages);

    return QJsonDocument(root).toJson(QJsonDocument::Compact);
}

AiResponse ClaudeAiClient::parseHttpResponse(int statusCode,
                                             const QByteArray& body,
                                             bool networkError,
                                             const QString& networkErrorString) {
    // Try to parse the body as JSON first — the Anthropic API returns a JSON
    // error object even on HTTP error statuses, and its message is the most
    // useful (token-free) thing to show the user.
    QJsonParseError jsonErr{};
    const QJsonDocument doc = QJsonDocument::fromJson(body, &jsonErr);

    if (doc.isObject()) {
        const QJsonObject obj = doc.object();

        // API error shape: { "error": { "type": ..., "message": ... } }
        if (obj.contains("error")) {
            const QJsonObject err = obj.value("error").toObject();
            QString message = err.value("message").toString();
            if (message.isEmpty())
                message = QStringLiteral("Claude API request failed.");
            return AiResponse::failure(message, statusCode);
        }

        // Success shape: { "content": [ { "type": "text", "text": ... }, ... ] }
        if (obj.contains("content")) {
            QString text;
            const QJsonArray content = obj.value("content").toArray();
            for (const QJsonValue& v : content) {
                const QJsonObject block = v.toObject();
                if (block.value("type").toString() == QStringLiteral("text"))
                    text += block.value("text").toString();
            }
            return AiResponse::success(text);
        }
    }

    // No usable JSON body. Fall back to the transport error (if any) or a
    // generic, token-free message keyed on the status code.
    if (networkError && !networkErrorString.isEmpty())
        return AiResponse::failure(networkErrorString, statusCode);
    if (statusCode != 0)
        return AiResponse::failure(
            QStringLiteral("Claude API request failed (HTTP %1).").arg(statusCode), statusCode);
    return AiResponse::failure(QStringLiteral("Claude API request failed: no response."), 0);
}

AiResponse ClaudeAiClient::sendMessage(const AiRequest& request) {
    if (!isEnabled()) {
        return AiResponse::failure(
            QStringLiteral("Claude is not configured: set an API token in Settings."), 0);
    }

    const QByteArray body = buildRequestBody(request, m_model, m_maxTokens);

    QNetworkAccessManager manager;
    QNetworkRequest req{QUrl(QString::fromLatin1(DefaultEndpoint))};
    req.setHeader(QNetworkRequest::ContentTypeHeader, QByteArrayLiteral("application/json"));
    req.setRawHeader(QByteArrayLiteral("x-api-key"), m_apiToken.toUtf8());
    req.setRawHeader(QByteArrayLiteral("anthropic-version"),
                     QByteArray(AnthropicVersion));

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
            QStringLiteral("Claude API request timed out."), 0);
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
