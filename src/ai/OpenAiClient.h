#pragma once

#include "AiClient.h"

#include <QString>
#include <QByteArray>

/**
 * OpenAiClient
 * ------------
 * OpenAI / ChatGPT implementation of the provider-agnostic AiClient interface
 * (PRD Section 5). It talks to the OpenAI Chat Completions API over HTTPS:
 *
 *   POST https://api.openai.com/v1/chat/completions
 *   headers: Authorization: Bearer <token>, content-type: application/json
 *   body:    { "model", "max_tokens", "response_format":{"type":"json_object"},
 *              "messages":[{role,content}] }
 *
 * The rest of the app NEVER constructs this request itself — it builds an
 * `AiRequest` and calls `sendMessage()`. There is no first-party OpenAI C++ SDK,
 * so this client speaks the REST API directly via Qt Network (raw HTTP is the
 * documented fallback for languages without an official SDK).
 *
 * Unlike Claude (which carries the system prompt in a dedicated top-level
 * "system" field), OpenAI Chat Completions expects the system prompt as the
 * FIRST element of the "messages" array with role "system". This client folds
 * the request's systemPrompt + workspaceContext + selectedDocumentContext into
 * that leading system message.
 *
 * Defaults:
 *   - model: "gpt-4o" (a broadly available, capable Chat Completions model).
 *   - maxTokens: 4096.
 *   - timeoutMs: 60000 (the synchronous send aborts and returns a failure if the
 *     provider does not respond within this window).
 *
 * Contract (see AiClient):
 *   - `sendMessage()` is SYNCHRONOUS and never throws. It spins a local event
 *     loop to await the reply. On any network/HTTP/parse failure it returns
 *     `AiResponse::failure(...)` with a UI-safe message; on success it returns
 *     `AiResponse::success(text)` where `text` is the first choice's message
 *     content. The API token is sent only in the Authorization header and is
 *     NEVER included in any returned error message.
 *   - `providerId()` returns AiProvider::OpenAi ("openai").
 *   - `isEnabled()` is true iff a non-empty API token was supplied; a client with
 *     an empty token fails gracefully without contacting the network.
 *
 * The request-building and response-parsing logic is exposed as static helpers
 * so the wire format can be unit-tested without performing real network calls
 * (PRD: "The AI interface can be tested independently from the UI").
 */
class OpenAiClient : public AiClient {
public:
    // The default OpenAI Chat Completions API endpoint.
    static constexpr const char* DefaultEndpoint = "https://api.openai.com/v1/chat/completions";
    // The default model id.
    static constexpr const char* DefaultModel = "gpt-4o";

    // Construct an OpenAI client.
    //   apiToken  - the OpenAI API token (plaintext; sent only in the
    //               Authorization header, never logged or returned in errors). An
    //               empty token leaves the client not-enabled.
    //   model     - the model id to request (defaults to DefaultModel).
    //   maxTokens - the max_tokens to request (defaults to 4096).
    //   timeoutMs - how long sendMessage() waits before aborting (default 60s).
    explicit OpenAiClient(QString apiToken,
                          QString model = QString::fromLatin1(DefaultModel),
                          int maxTokens = 4096,
                          int timeoutMs = 60000);

    // Send the request to the OpenAI Chat Completions API and return the reply.
    // Never throws; failures (not-enabled, network error, HTTP error, malformed
    // JSON) are reported via AiResponse::failure() with a token-free message.
    AiResponse sendMessage(const AiRequest& request) override;

    // Always AiProvider::OpenAi ("openai").
    QString providerId() const override;

    // True iff a non-empty API token was supplied.
    bool isEnabled() const override;

    // -----------------------------------------------------------------------
    // Static helpers (no network I/O) — exposed for testing the wire format.
    // -----------------------------------------------------------------------

    // Build the JSON request body for the OpenAI Chat Completions API from a
    // generic AiRequest. The body always carries "model", "max_tokens", a
    // "response_format" of {"type":"json_object"} (OpenAI JSON mode, so the reply
    // is a valid JSON object — PRD Section 7), and a "messages" array of
    // {role, content} objects. When the request's
    // systemPrompt and/or workspaceContext/selectedDocumentContext are non-empty
    // they are combined (newline-separated, in that order) into a leading
    // {role:"system"} message; if all three are empty no system message is
    // prepended. Returns compact UTF-8 JSON.
    static QByteArray buildRequestBody(const AiRequest& request,
                                       const QString& model,
                                       int maxTokens);

    // Parse an HTTP result from the OpenAI Chat Completions API into an
    // AiResponse.
    //   statusCode         - the HTTP status code (0 if unknown).
    //   body               - the raw response body bytes.
    //   networkError       - true if Qt reported a transport-level error.
    //   networkErrorString - a UI-safe transport error description (must not
    //                        contain a token); used when the body has no usable
    //                        error message.
    // On a 2xx response with parseable content this returns
    // AiResponse::success() with the first choice's message content. On an API
    // error body ({"error":{"message",...}}) it returns AiResponse::failure()
    // with the API message and statusCode. On a transport error or unparseable
    // body it returns a failure with a generic, token-free message.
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
