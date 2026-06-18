#pragma once

#include <QString>
#include <QList>
#include <utility>

/**
 * AiTypes
 * -------
 * Provider-agnostic request/response value types for the AI subsystem (PRD
 * Section 5). These are pure data structs with no knowledge of any specific
 * backend — Claude, OpenAI/ChatGPT, and Ollama all map onto the SAME request and
 * response shapes. The rest of the app talks only in these types; the concrete
 * AiClient interface and the per-provider implementations are separate tasks that
 * build on top of them.
 *
 * This file ONLY defines the types. It deliberately does NOT perform any network
 * I/O, read settings, or parse the structured JSON described in PRD Section 7 —
 * those belong to later tasks.
 *
 * The abstraction mirrors the PRD's suggested shape:
 *
 *   AiRequest
 *     systemPrompt              instructions for the model (e.g. the structured
 *                               response system prompt)
 *     messages                  the running conversation (role + content)
 *     workspaceContext          a serialized summary of the whole workspace
 *     selectedDocumentContext   a serialized summary of the active document
 *
 *   AiResponse
 *     rawText                   the model's raw reply text, exactly as returned
 *     parsedStructuredMessage   the user-facing "message" extracted from a
 *                               structured (JSON) reply, when one is present;
 *                               empty until a later parsing task fills it in
 *     error                     populated when the call failed (see AiError)
 *
 * Security note: an AiResponse error message must never contain a full API token
 * (PRD Section 5). The helpers here do not embed tokens; callers that build
 * failures from provider/network errors are responsible for masking.
 */

// Conversation roles. Also the on-the-wire role strings shared by every provider
// (Claude/OpenAI/Ollama all use "system" / "user" / "assistant").
namespace AiRole {
    inline constexpr const char* System    = "system";
    inline constexpr const char* User       = "user";
    inline constexpr const char* Assistant = "assistant";
}

// One message in the conversation.
struct AiMessage {
    QString role;     // one of the AiRole strings
    QString content;  // the message text

    AiMessage() = default;
    AiMessage(QString role_, QString content_)
        : role(std::move(role_)), content(std::move(content_)) {}
};

// A request to send to whichever provider is enabled in settings.
struct AiRequest {
    // Instructions for the model (its "system prompt"). May be empty.
    QString systemPrompt;

    // The running conversation, oldest first. Each entry is a user/assistant turn
    // (the system prompt is carried separately in `systemPrompt`).
    QList<AiMessage> messages;

    // A serialized summary of the whole workspace (open documents, etc.), or
    // empty when no workspace context is attached.
    QString workspaceContext;

    // A serialized summary of the currently selected document, or empty.
    QString selectedDocumentContext;

    // Convenience constructors for conversation turns.
    static AiMessage userMessage(const QString& content) {
        return AiMessage(QString::fromLatin1(AiRole::User), content);
    }
    static AiMessage assistantMessage(const QString& content) {
        return AiMessage(QString::fromLatin1(AiRole::Assistant), content);
    }
};

// A structured error describing why an AI call failed. `message` is empty on
// success; a non-empty `message` means the call did not produce a usable reply.
struct AiError {
    // Human-readable, UI-safe description. Never contains a full API token.
    QString message;

    // Provider/HTTP status code when applicable (e.g. 401, 429, 500), or 0 when
    // there is no meaningful code (network failure, disabled provider, etc.).
    int statusCode = 0;

    bool isEmpty() const { return message.isEmpty(); }
};

// The reply from an AI call. Exactly one of {a usable reply, an error} is the
// meaningful payload: check ok()/hasError() before reading the text fields.
struct AiResponse {
    // The model's raw reply text, exactly as returned by the provider.
    QString rawText;

    // The user-facing "message" extracted from a structured (JSON) reply, when a
    // later parsing task has populated it. Empty otherwise (including when the
    // reply was not structured, or on error).
    QString parsedStructuredMessage;

    // Populated on failure; empty (isEmpty()) on success.
    AiError error;

    // True when the call succeeded (no error). hasError() is the negation.
    bool ok() const { return error.isEmpty(); }
    bool hasError() const { return !error.isEmpty(); }

    // Build a successful response carrying the given raw reply text.
    static AiResponse success(const QString& rawText) {
        AiResponse r;
        r.rawText = rawText;
        return r;
    }

    // Build a failed response with a UI-safe error message and optional status
    // code. The text fields are left empty.
    static AiResponse failure(const QString& message, int statusCode = 0) {
        AiResponse r;
        r.error.message = message;
        r.error.statusCode = statusCode;
        return r;
    }
};
