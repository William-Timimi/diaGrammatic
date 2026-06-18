#include "Settings.h"

#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonParseError>
#include <QStandardPaths>

bool AiSettings::isValidProvider() const {
    return enabledProvider == AiProvider::None
        || enabledProvider == AiProvider::Claude
        || enabledProvider == AiProvider::OpenAi
        || enabledProvider == AiProvider::Ollama;
}

bool PromptSettings::isValidMode() const {
    return mode == PromptMode::NaturalLanguage
        || mode == PromptMode::RawUml;
}

QByteArray Settings::toJson() const {
    QJsonObject claude;
    claude["apiToken"] = ai.claudeApiToken;

    QJsonObject openai;
    openai["apiToken"] = ai.openAiApiToken;

    QJsonObject ollama;
    ollama["baseUrl"] = ai.ollamaBaseUrl;
    ollama["model"] = ai.ollamaModel;

    QJsonObject aiObj;
    aiObj["enabledProvider"] = ai.enabledProvider;
    aiObj["claude"] = claude;
    aiObj["openai"] = openai;
    aiObj["ollama"] = ollama;

    QJsonObject promptObj;
    promptObj["mode"] = prompt.mode;

    QJsonObject root;
    root["ai"] = aiObj;
    root["prompt"] = promptObj;

    return QJsonDocument(root).toJson(QJsonDocument::Indented);
}

Settings Settings::fromJson(const QByteArray& json, QString* error) {
    Settings settings;  // starts at defaults
    if (error) error->clear();

    QJsonParseError parseError{};
    const QJsonDocument doc = QJsonDocument::fromJson(json, &parseError);
    if (parseError.error != QJsonParseError::NoError) {
        if (error) *error = QStringLiteral("Invalid settings JSON: %1").arg(parseError.errorString());
        return settings;
    }
    if (!doc.isObject()) {
        if (error) *error = QStringLiteral("Settings root is not a JSON object");
        return settings;
    }

    const QJsonObject root = doc.object();
    const QJsonObject aiObj = root.value("ai").toObject();

    if (aiObj.contains("enabledProvider")) {
        const QString provider = aiObj.value("enabledProvider").toString();
        settings.ai.enabledProvider = provider;
        if (!settings.ai.isValidProvider()) {
            settings.ai.enabledProvider = AiProvider::None;
        }
    }

    const QJsonObject claude = aiObj.value("claude").toObject();
    if (claude.contains("apiToken")) {
        settings.ai.claudeApiToken = claude.value("apiToken").toString();
    }

    const QJsonObject openai = aiObj.value("openai").toObject();
    if (openai.contains("apiToken")) {
        settings.ai.openAiApiToken = openai.value("apiToken").toString();
    }

    const QJsonObject ollama = aiObj.value("ollama").toObject();
    if (ollama.contains("baseUrl")) {
        settings.ai.ollamaBaseUrl = ollama.value("baseUrl").toString();
    }
    if (ollama.contains("model")) {
        settings.ai.ollamaModel = ollama.value("model").toString();
    }

    const QJsonObject promptObj = root.value("prompt").toObject();
    if (promptObj.contains("mode")) {
        const QString mode = promptObj.value("mode").toString();
        settings.prompt.mode = mode;
        if (!settings.prompt.isValidMode()) {
            settings.prompt.mode = PromptMode::NaturalLanguage;
        }
    }

    return settings;
}

QString Settings::directoryPath() {
    QString dir = QStandardPaths::writableLocation(QStandardPaths::AppConfigLocation);
    if (dir.isEmpty()) {
        // Extremely unlikely; keep behavior sane so callers don't crash.
        return QStringLiteral(".");
    }
    return QDir::fromNativeSeparators(dir);
}

QString Settings::filePath() {
    const QString dir = directoryPath();
    if (dir == QStringLiteral(".")) {
        return QStringLiteral("settings.json");
    }
    return dir + QStringLiteral("/settings.json");
}

Settings Settings::load(const QString& path, QString* error, bool* existed,
                        bool* corrupt) {
    if (error) error->clear();
    if (corrupt) *corrupt = false;

    const QString resolved = path.isEmpty() ? filePath() : path;

    QFileInfo info(resolved);
    if (!info.exists()) {
        if (existed) *existed = false;
        return Settings();  // defaults; absent file is not an error
    }
    if (existed) *existed = true;

    QFile file(resolved);
    if (!file.open(QIODevice::ReadOnly)) {
        if (error) {
            *error = QStringLiteral("Could not open settings file: %1")
                         .arg(file.errorString());
        }
        return Settings();  // defaults; let caller recover (not "corrupt")
    }

    const QByteArray bytes = file.readAll();
    file.close();

    QString parseError;
    Settings settings = fromJson(bytes, &parseError);
    // The file opened and read, so a parse failure means the CONTENT is corrupt.
    if (corrupt) *corrupt = !parseError.isEmpty();
    if (error) *error = parseError;
    return settings;
}

Settings Settings::loadOrCreateDefaults(const QString& path, QString* error) {
    if (error) error->clear();

    const QString resolved = path.isEmpty() ? filePath() : path;

    bool existed = false;
    bool corrupt = false;
    Settings settings = load(resolved, error, &existed, &corrupt);

    // Only write a fresh defaults file when none existed; never clobber an
    // existing (even partially-written) file here.
    if (!existed) {
        if (error) error->clear();  // absent file is not an error from load()
        settings.save(resolved, error);  // on failure, error is set; defaults returned
        return settings;
    }

    // Self-heal a corrupt file: preserve the bad bytes by renaming them aside,
    // then write a fresh defaults file so the next launch starts clean. We only
    // do this for genuine content corruption (load() distinguishes it from an
    // inaccessible file), so we never destroy a file we simply couldn't read.
    if (corrupt) {
        const QString backup = resolved + QStringLiteral(".corrupt");
        QFile::remove(backup);  // replace any previous backup; ignore result
        QString recoveryError;
        if (!QFile::rename(resolved, backup)) {
            if (error) {
                *error = QStringLiteral(
                             "Settings file was corrupt and could not be backed "
                             "up; leaving it in place and using defaults.");
            }
            return settings;  // defaults; do not overwrite the unreadable file
        }
        if (!settings.save(resolved, &recoveryError)) {
            if (error) {
                *error = QStringLiteral("Settings file was corrupt; backed up to "
                                        "settings.json.corrupt but could not write "
                                        "defaults: %1").arg(recoveryError);
            }
            return settings;
        }
        if (error) {
            *error = QStringLiteral("Settings file was corrupt; backed it up to "
                                    "settings.json.corrupt and reset to defaults.");
        }
    }

    return settings;
}

bool Settings::save(const QString& path, QString* error) const {
    if (error) error->clear();

    const QString resolved = path.isEmpty() ? filePath() : path;

    // Ensure the parent folder exists (first save on a fresh machine).
    const QString dir = QFileInfo(resolved).absolutePath();
    if (!dir.isEmpty() && !QDir().mkpath(dir)) {
        if (error) {
            *error = QStringLiteral("Could not create settings folder: %1").arg(dir);
        }
        return false;
    }

    QFile file(resolved);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
        if (error) {
            *error = QStringLiteral("Could not write settings file: %1")
                         .arg(file.errorString());
        }
        return false;
    }

    const QByteArray bytes = toJson();
    const qint64 written = file.write(bytes);
    file.close();

    if (written != bytes.size()) {
        if (error) {
            *error = QStringLiteral("Failed to write all settings data");
        }
        return false;
    }
    return true;
}
