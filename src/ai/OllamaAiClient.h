#pragma once

#include "AiClient.h"

#include <QString>
#include <QByteArray>

/**
 * OllamaAiClient
 * --------------
 * Local Ollama implementation of the provider-agnostic AiClient interface
 * (PRD Section 5). It talks to a locally-running Ollama server over HTTP:
 *
 *   POST <baseUrl>/api/chat
 *   headers: content-type: application/json
 *   body:    { "model", "messages":[{role,content}], "stream": false,
 *              "format": "json" }
 *
 * The rest of the app NEVER constructs this request itself — it builds an
 * `AiRequest` and calls `sendMessage()`. Ollama exposes a simple REST API, so
 * this client speaks it directly via Qt Network.
 *
 * Like OpenAI Chat Completions (and unlike Claude, which uses a dedicated
 * top-level "system" field), the Ollama chat API expects the system prompt as
 * the FIRST element of the "messages" array with role "system". This client
 * folds the request's systemPrompt + workspaceContext + selectedDocumentContext
 * into that leading system message. `"stream": false` is always sent so the
 * whole reply arrives as a single JSON object.
 *
 * Unlike the hosted providers, Ollama is LOCAL and needs no API token. Instead
 * it is configured with a base URL (default "http://localhost:11434") and a
 * model name. Because there is no token, nothing secret is ever sent or logged.
 *
 * Defaults:
 *   - baseUrl: "http://localhost:11434".
 *   - timeoutMs: 60000 (the synchronous send aborts and returns a failure if the
 *     server does not respond within this window).
 *
 * Contract (see AiClient):
 *   - `sendMessage()` is SYNCHRONOUS and never throws. It spins a local event
 *     loop to await the reply. On any network/HTTP/parse failure it returns
 *     `AiResponse::failure(...)` with a UI-safe message; on success it returns
 *     `AiResponse::success(text)` where `text` is the assistant message content.
 *   - `providerId()` returns AiProvider::Ollama ("ollama").
 *   - `isEnabled()` is true iff a non-empty base URL AND model were supplied; a
 *     client missing either fails gracefully without contacting the network.
 *
 * The request-building and response-parsing logic is exposed as static helpers
 * so the wire format can be unit-tested without performing real network calls
 * (PRD: "The AI interface can be tested independently from the UI").
 */
class OllamaAiClient : public AiClient {
public:
    // The default Ollama base URL (a locally-running server).
    static constexpr const char* DefaultBaseUrl = "http://localhost:11434";

    // Construct an Ollama client.
    //   baseUrl   - the Ollama server base URL (e.g. "http://localhost:11434").
    //               The "/api/chat" path is appended automatically; a trailing
    //               slash is tolerated. An empty base URL leaves the client
    //               not-enabled.
    //   model     - the model name to request (e.g. "llama3"). An empty model
    //               leaves the client not-enabled.
    //   timeoutMs - how long sendMessage() waits before aborting (default 60s).
    explicit OllamaAiClient(QString baseUrl,
                            QString model,
                            int timeoutMs = 60000);

    // Send the request to the Ollama chat API and return the reply. Never throws;
    // failures (not-enabled, network error, HTTP error, malformed JSON) are
    // reported via AiResponse::failure() with a token-free message.
    AiResponse sendMessage(const AiRequest& request) override;

    // Always AiProvider::Ollama ("ollama").
    QString providerId() const override;

    // True iff a non-empty base URL AND model were supplied.
    bool isEnabled() const override;

    // -----------------------------------------------------------------------
    // Static helpers (no network I/O) — exposed for testing the wire format.
    // -----------------------------------------------------------------------

    // Build the JSON request body for the Ollama chat API from a generic
    // AiRequest. The body always carries "model", a "messages" array of
    // {role, content} objects, "stream": false, and "format": "json" (Ollama's
    // JSON mode, so the reply is constrained to valid JSON — PRD Section 7). When
    // the request's
    // systemPrompt and/or workspaceContext/selectedDocumentContext are non-empty
    // they are combined (newline-separated, in that order) into a leading
    // {role:"system"} message; if all three are empty no system message is
    // prepended. Returns compact UTF-8 JSON.
    static QByteArray buildRequestBody(const AiRequest& request,
                                       const QString& model);

    // Join a base URL and the "/api/chat" path, tolerating a trailing slash on
    // the base URL. Exposed for testing.
    static QString chatEndpoint(const QString& baseUrl);

    // Parse an HTTP result from the Ollama chat API into an AiResponse.
    //   statusCode         - the HTTP status code (0 if unknown).
    //   body               - the raw response body bytes.
    //   networkError       - true if Qt reported a transport-level error.
    //   networkErrorString - a UI-safe transport error description; used when the
    //                        body has no usable error message.
    // On a 2xx response with parseable content this returns AiResponse::success()
    // with the assistant message content ("message":{"content":...}). On an API
    // error body ({"error":...}) it returns AiResponse::failure() with the API
    // message and statusCode. On a transport error or unparseable body it returns
    // a failure with a generic message.
    static AiResponse parseHttpResponse(int statusCode,
                                        const QByteArray& body,
                                        bool networkError,
                                        const QString& networkErrorString);

private:
    QString m_baseUrl;
    QString m_model;
    int m_timeoutMs;
};
