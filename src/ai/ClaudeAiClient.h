#pragma once

#include "AiClient.h"

#include <QString>
#include <QByteArray>

/**
 * ClaudeAiClient
 * --------------
 * Claude (Anthropic) implementation of the provider-agnostic AiClient interface
 * (PRD Section 5). It talks to the Anthropic Messages API over HTTPS:
 *
 *   POST https://api.anthropic.com/v1/messages
 *   headers: x-api-key: <token>, anthropic-version: 2023-06-01,
 *            content-type: application/json
 *   body:    { "model", "max_tokens", "system"?, "messages":[{role,content}] }
 *
 * The rest of the app NEVER constructs this request itself — it builds an
 * `AiRequest` and calls `sendMessage()`. There is no Anthropic C++ SDK, so this
 * client speaks the REST API directly via Qt Network (raw HTTP is the documented
 * fallback for languages without an official SDK).
 *
 * Defaults:
 *   - model: "claude-opus-4-8" (the current most capable Opus-tier model — the
 *     documented default for new Claude integrations).
 *   - maxTokens: 4096.
 *   - timeoutMs: 60000 (the synchronous send aborts and returns a failure if the
 *     provider does not respond within this window).
 *
 * Contract (see AiClient):
 *   - `sendMessage()` is SYNCHRONOUS and never throws. It spins a local event
 *     loop to await the reply. On any network/HTTP/parse failure it returns
 *     `AiResponse::failure(...)` with a UI-safe message; on success it returns
 *     `AiResponse::success(text)` where `text` is the concatenation of the
 *     reply's text content blocks. The API token is sent only in the request
 *     header and is NEVER included in any returned error message.
 *   - `providerId()` returns AiProvider::Claude ("claude").
 *   - `isEnabled()` is true iff a non-empty API token was supplied; a client with
 *     an empty token fails gracefully without contacting the network.
 *
 * The request-building and response-parsing logic is exposed as static helpers
 * so the wire format can be unit-tested without performing real network calls
 * (PRD: "The AI interface can be tested independently from the UI").
 */
class ClaudeAiClient : public AiClient {
public:
    // The default Anthropic Messages API endpoint.
    static constexpr const char* DefaultEndpoint = "https://api.anthropic.com/v1/messages";
    // The default model id (current most capable Opus-tier model).
    static constexpr const char* DefaultModel = "claude-opus-4-8";
    // The Anthropic API version header value this client targets.
    static constexpr const char* AnthropicVersion = "2023-06-01";

    // Construct a Claude client.
    //   apiToken  - the Anthropic API token (plaintext; sent only in the
    //               x-api-key header, never logged or returned in errors). An
    //               empty token leaves the client not-enabled.
    //   model     - the model id to request (defaults to DefaultModel).
    //   maxTokens - the max_tokens to request (defaults to 4096).
    //   timeoutMs - how long sendMessage() waits before aborting (default 60s).
    explicit ClaudeAiClient(QString apiToken,
                            QString model = QString::fromLatin1(DefaultModel),
                            int maxTokens = 4096,
                            int timeoutMs = 60000);

    // Send the request to the Anthropic Messages API and return the reply.
    // Never throws; failures (not-enabled, network error, HTTP error, malformed
    // JSON) are reported via AiResponse::failure() with a token-free message.
    AiResponse sendMessage(const AiRequest& request) override;

    // Always AiProvider::Claude ("claude").
    QString providerId() const override;

    // True iff a non-empty API token was supplied.
    bool isEnabled() const override;

    // -----------------------------------------------------------------------
    // Static helpers (no network I/O) — exposed for testing the wire format.
    // -----------------------------------------------------------------------

    // Build the JSON request body for the Anthropic Messages API from a generic
    // AiRequest. The body always carries "model" and "max_tokens" and a
    // "messages" array of {role, content} objects (one per AiMessage). When the
    // request's systemPrompt and/or workspaceContext/selectedDocumentContext are
    // non-empty they are combined (newline-separated, in that order) into the
    // top-level "system" field; if all three are empty the "system" field is
    // omitted. Returns compact UTF-8 JSON.
    static QByteArray buildRequestBody(const AiRequest& request,
                                       const QString& model,
                                       int maxTokens);

    // Parse an HTTP result from the Anthropic Messages API into an AiResponse.
    //   statusCode         - the HTTP status code (0 if unknown).
    //   body               - the raw response body bytes.
    //   networkError       - true if Qt reported a transport-level error.
    //   networkErrorString - a UI-safe transport error description (must not
    //                        contain a token); used when the body has no usable
    //                        error message.
    // On a 2xx response with parseable content this returns
    // AiResponse::success() with the concatenated text blocks. On an API error
    // body ({"error":{"type","message"}}) it returns AiResponse::failure() with
    // the API message and statusCode. On a transport error or unparseable body
    // it returns a failure with a generic, token-free message.
    static AiResponse parseHttpResponse(int statusCode,
                                        const QByteArray& body,
                                        bool networkError,
                                        const QString& networkErrorString);

private:
    QString m_apiToken;
    QString m_model;
    int m_maxTokens;
    int m_timeoutMs;
};
