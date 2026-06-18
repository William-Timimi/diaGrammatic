#pragma once

#include "AiTypes.h"

#include <QString>
#include <memory>

/**
 * AiClient
 * --------
 * The provider-agnostic AI client interface (PRD Section 5). The rest of the
 * application NEVER talks to Claude, OpenAI/ChatGPT, or Ollama directly; it
 * sends an `AiRequest` through this interface and receives an `AiResponse`. The
 * concrete per-provider implementations (a Claude client, an OpenAI client, an
 * Ollama client) and the settings-driven factory that picks one are separate,
 * later tasks that subclass / return this interface.
 *
 * Contract for implementers:
 *   - `sendMessage()` must NEVER throw and must NEVER crash the app on a
 *     provider/network error. A failed call returns an `AiResponse` whose
 *     `error` is populated (`AiResponse::failure(...)`); a successful call
 *     returns one whose `error` is empty (`AiResponse::success(...)`).
 *   - Error messages put into `AiResponse::error` must be UI-safe: human
 *     readable and free of any full API token (PRD Section 5 security rule).
 *   - `providerId()` returns the backend's on-disk provider string (one of the
 *     `AiProvider` constants in Settings.h: "none"/"claude"/"openai"/"ollama"),
 *     so callers/tests can identify which implementation they hold without
 *     downcasting.
 *   - `isEnabled()` reports whether this client can actually send. A client for
 *     the disabled ("none") provider, or one missing required configuration
 *     (e.g. an empty API token), returns false; `sendMessage()` on a
 *     not-enabled client must fail gracefully with an explanatory error rather
 *     than attempting a call.
 *
 * The interface is intentionally synchronous and minimal so it can be tested
 * independently of the UI with a stub implementation (PRD: "The AI interface
 * can be tested independently from the UI").
 */
class AiClient {
public:
    virtual ~AiClient() = default;

    // Send a request to the backing provider and return its reply. Never throws;
    // failures are reported via the returned response's `error` field. When the
    // client is not enabled (disabled provider or missing configuration) this
    // returns a failure response without contacting any provider.
    virtual AiResponse sendMessage(const AiRequest& request) = 0;

    // The on-disk provider string this client implements: one of the AiProvider
    // constants ("none", "claude", "openai", "ollama").
    virtual QString providerId() const = 0;

    // True when the client is configured well enough to attempt a send. False
    // for the disabled provider or when required configuration is missing.
    virtual bool isEnabled() const = 0;

    // Redact every occurrence of `secret` in `text` so a full API token can never
    // leak into a user-facing error message (PRD Section 5 security rule). This is
    // a defense-in-depth scrub that token-bearing clients apply to error strings
    // originating OUTSIDE the app (provider error bodies, Qt transport error
    // strings) before returning them. An empty or whitespace-only `secret` leaves
    // `text` unchanged; otherwise each occurrence of the trimmed token is replaced
    // with a fixed "***" marker (no part of the token is preserved). Static and
    // UI-free so it is unit-testable without a live provider.
    static QString maskToken(QString text, const QString& secret) {
        const QString trimmed = secret.trimmed();
        if (trimmed.isEmpty())
            return text;
        return text.replace(trimmed, QStringLiteral("***"));
    }
};

// Owning handle used by the factory and callers.
using AiClientPtr = std::unique_ptr<AiClient>;
