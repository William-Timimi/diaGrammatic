#pragma once

#include "AiClient.h"

class Settings;
struct AiSettings;

/**
 * AiClientFactory
 * ---------------
 * Builds the right concrete AiClient for the AI provider configured in
 * settings (PRD Section 5: "Add AI client factory that reads settings" /
 * Section 10 Phase 4: "Connect AI provider to settings"). This is the single
 * place that maps the on-disk `enabledProvider` string to a provider
 * implementation, so the rest of the app only ever holds the AiClient
 * interface and never constructs ClaudeAiClient / OpenAiClient /
 * OllamaAiClient directly.
 *
 * Mapping (AiSettings.enabledProvider -> client):
 *   - "claude" -> ClaudeAiClient built with the Claude API token.
 *   - "openai" -> OpenAiClient built with the OpenAI API token.
 *   - "ollama" -> OllamaAiClient built with the Ollama base URL + model.
 *   - "none" (or any unknown/invalid value) -> a disabled client whose
 *     providerId() is AiProvider::None, isEnabled() is false, and
 *     sendMessage() returns a graceful AiResponse::failure(...) without
 *     contacting any provider (PRD: "If AI provider is `none`, attempts to
 *     send messages fail gracefully").
 *
 * The factory ALWAYS returns a non-null AiClientPtr, so callers never need a
 * null check before calling sendMessage()/isEnabled(); a misconfigured or
 * disabled provider yields a client that simply reports it is not enabled and
 * fails gracefully. Whether a returned non-"none" client is actually enabled
 * still depends on its required configuration (e.g. an empty Claude token
 * yields a ClaudeAiClient whose isEnabled() is false).
 *
 * No tokens are logged; the factory only passes them through to the client
 * constructors (which send them in request headers only).
 */
class AiClientFactory {
public:
    // Build the client for the provider configured in `settings.ai`.
    static AiClientPtr create(const Settings& settings);

    // Build the client for an AI settings section directly (used by callers
    // and tests that hold only the AiSettings). Never returns null.
    static AiClientPtr create(const AiSettings& ai);
};
