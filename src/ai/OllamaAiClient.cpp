#include "ai/OllamaAiClient.h"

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

OllamaAiClient::OllamaAiClient(QString baseUrl, QString model, int timeoutMs)
    : m_baseUrl(std::move(baseUrl)),
      m_model(std::move(model)),
      m_timeoutMs(timeoutMs) {}

QString OllamaAiClient::providerId() const {
    return QString::fromLatin1(AiProvider::Ollama);
}

bool OllamaAiClient::isEnabled() const {
    return !m_baseUrl.trimmed().isEmpty() && !m_model.trimmed().isEmpty();
}

QString OllamaAiClient::chatEndpoint(const QString& baseUrl) {
    QString base = baseUrl.trimmed();
    while (base.endsWith(QLatin1Char('/')))
        base.chop(1);
    return base + QStringLiteral("/api/chat");
}

QByteArray OllamaAiClient::buildRequestBody(const AiRequest& request,
                                            const QString& model) {
    QJsonObject root;
    root.insert("model", model);
    // Request a single, non-streamed JSON object so sendMessage() can read the
    // whole reply at once.
    root.insert("stream", false);
    // Request a structured JSON reply at the transport level (PRD Section 7: "AI
    // responses are requested as structured JSON"), in addition to the system
    // prompt's instruction. Ollama's "format":"json" constrains the model's reply
    // to valid JSON so the StructuredAiResponseParser downstream has well-formed
    // input to validate.
    root.insert("format", QStringLiteral("json"));

    QJsonArray messages;

    // The Ollama chat API (like OpenAI) expects the system prompt as a leading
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

AiResponse OllamaAiClient::parseHttpResponse(int statusCode,
                                             const QByteArray& body,
                                             bool networkError,
                                             const QString& networkErrorString) {
    // Try to parse the body as JSON first — Ollama returns a JSON error object
    // ({"error":"..."}) even on HTTP error statuses, and its message is the most
    // useful thing to show the user.
    QJsonParseError jsonErr{};
    const QJsonDocument doc = QJsonDocument::fromJson(body, &jsonErr);

    if (doc.isObject()) {
        const QJsonObject obj = doc.object();

        // API error shape: { "error": "model 'x' not found" }
        if (obj.contains("error")) {
            QString message = obj.value("error").toString();
            if (message.isEmpty())
                message = QStringLiteral("Ollama request failed.");
            return AiResponse::failure(message, statusCode);
        }

        // Success shape:
        //   { "message": { "role":"assistant", "content": ... }, "done": true }
        if (obj.contains("message")) {
            const QJsonObject message = obj.value("message").toObject();
            return AiResponse::success(message.value("content").toString());
        }
    }

    // No usable JSON body. Fall back to the transport error (if any) or a
    // generic message keyed on the status code.
    if (networkError && !networkErrorString.isEmpty())
        return AiResponse::failure(networkErrorString, statusCode);
    if (statusCode != 0)
        return AiResponse::failure(
            QStringLiteral("Ollama request failed (HTTP %1).").arg(statusCode), statusCode);
    return AiResponse::failure(QStringLiteral("Ollama request failed: no response."), 0);
}

AiResponse OllamaAiClient::sendMessage(const AiRequest& request) {
    if (!isEnabled()) {
        return AiResponse::failure(
            QStringLiteral("Ollama is not configured: set a base URL and model in Settings."), 0);
    }

    const QByteArray body = buildRequestBody(request, m_model);

    QNetworkAccessManager manager;
    QNetworkRequest req{QUrl(chatEndpoint(m_baseUrl))};
    req.setHeader(QNetworkRequest::ContentTypeHeader, QByteArrayLiteral("application/json"));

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
        // Timed out: abort and report a failure.
        reply->abort();
        reply->deleteLater();
        return AiResponse::failure(QStringLiteral("Ollama request timed out."), 0);
    }

    const int statusCode =
        reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
    const QByteArray responseBody = reply->readAll();
    const bool networkError = reply->error() != QNetworkReply::NoError;
    const QString networkErrorString = networkError ? reply->errorString() : QString();
    reply->deleteLater();

    return parseHttpResponse(statusCode, responseBody, networkError, networkErrorString);
}
