#include "AiClientFactory.h"

#include "ClaudeAiClient.h"
#include "OpenAiClient.h"
#include "OllamaAiClient.h"
#include "../Settings.h"

namespace {

// A disabled client used for the "none" provider (or any unknown/invalid
// provider string). It never contacts a backend: isEnabled() is false and
// sendMessage() returns a graceful, token-free failure response.
class NoneAiClient : public AiClient {
public:
    AiResponse sendMessage(const AiRequest& /*request*/) override {
        return AiResponse::failure(
            QStringLiteral("No AI provider is enabled. "
                           "Select a provider in Settings."));
    }

    QString providerId() const override {
        return QString::fromLatin1(AiProvider::None);
    }

    bool isEnabled() const override { return false; }
};

} // namespace

AiClientPtr AiClientFactory::create(const Settings& settings) {
    return create(settings.ai);
}

AiClientPtr AiClientFactory::create(const AiSettings& ai) {
    const QString provider = ai.enabledProvider;

    if (provider == QLatin1String(AiProvider::Claude)) {
        return std::make_unique<ClaudeAiClient>(ai.claudeApiToken);
    }
    if (provider == QLatin1String(AiProvider::OpenAi)) {
        return std::make_unique<OpenAiClient>(ai.openAiApiToken);
    }
    if (provider == QLatin1String(AiProvider::Ollama)) {
        return std::make_unique<OllamaAiClient>(ai.ollamaBaseUrl, ai.ollamaModel);
    }

    // "none" or any unknown/invalid provider string -> disabled client.
    return std::make_unique<NoneAiClient>();
}
