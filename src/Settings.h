#pragma once

#include <QString>
#include <QByteArray>

/**
 * Settings
 * --------
 * In-memory model + JSON schema for the application's persistent settings. This
 * is ONLY the data model and its (de)serialization — the OS-specific file
 * location, load-on-startup, save-on-change, and corrupt-file handling are
 * separate tasks that build on this type.
 *
 * The settings are persisted as a single JSON document. The first version only
 * carries the AI section, but the shape is nested so future sections can be
 * added beside "ai" without breaking older files.
 *
 * ----------------------------------------------------------------------------
 * SETTINGS JSON FORMAT (UTF-8)
 * ----------------------------------------------------------------------------
 *   {
 *     "ai": {
 *       "enabledProvider": "none",          // one of: none | claude | openai | ollama
 *       "claude": {
 *         "apiToken": ""
 *       },
 *       "openai": {
 *         "apiToken": ""
 *       },
 *       "ollama": {
 *         "baseUrl": "http://localhost:11434",
 *         "model": ""
 *       }
 *     },
 *     "prompt": {
 *       "mode": "natural_language"          // one of: natural_language | raw_uml
 *     }
 *   }
 *
 * Field rules / parsing:
 *   - Parsing is LENIENT: any missing object/field falls back to its default
 *     (see the default member initializers below), and unknown fields are
 *     ignored. This means an empty document `{}` parses to the default settings,
 *     and partially-written files are upgraded in memory.
 *   - "enabledProvider" must be one of the four valid values; any other value
 *     (or a non-string) falls back to "none".
 *   - "prompt.mode" must be one of the two valid values; any other value (or a
 *     non-string) falls back to "natural_language" (the default).
 *   - A document whose root is not a JSON object is treated as a parse failure:
 *     fromJson() returns default settings and sets `error` (so callers can
 *     distinguish "corrupt" from "absent" and recover gracefully later).
 *
 * Security note: this model holds API tokens in plaintext. Callers must never
 * log full tokens (see Section 4 Security Requirements) and should mask them in
 * the UI. Secure-store integration can replace the plaintext token fields later
 * without changing this schema.
 */

// Valid values for AiSettings::enabledProvider, also used as the on-disk strings.
namespace AiProvider {
    inline constexpr const char* None   = "none";
    inline constexpr const char* Claude = "claude";
    inline constexpr const char* OpenAi = "openai";
    inline constexpr const char* Ollama = "ollama";
}

// Valid values for PromptSettings::mode, also used as the on-disk strings.
// Controls how UML diagrams are turned into LLM prompts (Section 9):
//   - NaturalLanguage: generate readable natural-language descriptions (default).
//   - RawUml: emit the raw UML/structured output (the current behavior).
namespace PromptMode {
    inline constexpr const char* NaturalLanguage = "natural_language";
    inline constexpr const char* RawUml          = "raw_uml";
}

// The "ai" settings section.
struct AiSettings {
    // Which backend is enabled. One of the AiProvider strings; "none" disables AI.
    QString enabledProvider = AiProvider::None;

    // Claude / Anthropic API token (plaintext; mask in UI, never log in full).
    QString claudeApiToken;

    // OpenAI / ChatGPT API token (plaintext; mask in UI, never log in full).
    QString openAiApiToken;

    // Local Ollama connection.
    QString ollamaBaseUrl = "http://localhost:11434";
    QString ollamaModel;

    // True if `enabledProvider` is one of the four valid provider strings.
    bool isValidProvider() const;
};

// The "prompt" settings section: how UML is turned into prompts (Section 9).
struct PromptSettings {
    // The prompt generation mode. One of the PromptMode strings; defaults to
    // "natural_language". When "raw_uml", the app emits the raw UML output.
    QString mode = PromptMode::NaturalLanguage;

    // True if `mode` is one of the valid PromptMode strings.
    bool isValidMode() const;
};

class Settings {
public:
    // The AI configuration section.
    AiSettings ai;

    // The prompt-generation configuration section.
    PromptSettings prompt;

    // Serialize to a pretty-printed JSON document matching the format above.
    QByteArray toJson() const;

    // Parse settings from raw JSON bytes (see the format above). Lenient about
    // missing/unknown fields (each falls back to its default). On a hard parse
    // error or a non-object root, returns DEFAULT settings and, if `error` is
    // non-null, sets it to a human-readable message (empty on success).
    static Settings fromJson(const QByteArray& json, QString* error = nullptr);

    // Resolve the OS-specific path of the settings file (`settings.json`).
    //
    // Uses Qt's standard application-config location
    // (QStandardPaths::AppConfigLocation), which keys off the application and
    // organization names set in main() ("UML Prompt Generator" / "UML Tools").
    // This yields the platform-appropriate per-user config folder, e.g.:
    //   - Windows: %APPDATA%/UML Tools/UML Prompt Generator/settings.json
    //   - macOS:   ~/Library/Application Support/UML Tools/UML Prompt Generator/settings.json
    //   - Linux:   ~/.config/UML Tools/UML Prompt Generator/settings.json
    //
    // Returns the full path to `settings.json` (the parent folder is NOT
    // created here; load/save logic is responsible for ensuring it exists). The
    // returned path uses '/' separators. In the unlikely event Qt cannot
    // determine a config location, falls back to a bare "settings.json".
    static QString filePath();

    // The directory that contains the settings file (the parent of filePath()).
    // Convenience for load/save logic that needs to create the folder first.
    static QString directoryPath();

    // Load settings from a settings file and return the parsed model.
    //
    // `path` defaults to filePath() (the OS-specific settings file); pass an
    // explicit path for testing. This call has NO side effects — it never
    // creates the file or its folder (default-file creation is a separate task).
    //
    // Behavior:
    //   - If the file does NOT exist, returns DEFAULT settings with no error and
    //     sets `*existed` (if non-null) to false. Callers can use this to decide
    //     whether to write a fresh defaults file.
    //   - If the file exists but cannot be opened/read, returns DEFAULT settings
    //     and sets `*error` (if non-null); `*existed` is set to true.
    //   - If the file exists and is read, parsing is delegated to fromJson(),
    //     which is lenient (missing/unknown fields fall back to defaults) and
    //     reports corrupt/non-object content via `*error` while still returning
    //     usable default settings. `*existed` is set to true.
    //
    // `*corrupt` (if non-null) distinguishes invalid CONTENT from other states:
    // it is set to true only when the file was opened and read but its bytes
    // failed to parse as valid settings JSON (a parse error or non-object root).
    // It is false for a missing file, an unreadable file, or a successful parse.
    // This lets callers (see loadOrCreateDefaults()) recover from a corrupt file
    // specifically, without clobbering a file that is merely inaccessible.
    //
    // `error` is cleared on entry and left empty on success.
    static Settings load(const QString& path = QString(),
                         QString* error = nullptr,
                         bool* existed = nullptr,
                         bool* corrupt = nullptr);

    // Load settings, creating a defaults file on disk if none exists yet.
    //
    // This is the convenience entry point for app startup: it calls load() and,
    // when the file did NOT previously exist, writes a fresh defaults file to
    // `path` so subsequent runs (and the settings UI) have a concrete document to
    // read and edit. Behavior:
    //   - File absent  -> returns DEFAULT settings AND writes them to disk
    //     (creating the parent folder via save()). If that write fails, the
    //     defaults are still returned and `*error` is set; the app stays usable.
    //   - File present and VALID -> identical to load() (lenient parse). No file
    //     is (re)written, so a partially-written file is not clobbered.
    //   - File present but CORRUPT (invalid JSON / non-object root) -> the app
    //     self-heals: the bad file is preserved by renaming it to
    //     `<path>.corrupt` (any previous backup is replaced) and a fresh defaults
    //     file is written to `path`. DEFAULT settings are returned, and `*error`
    //     describes the corruption + recovery (it never contains file content or
    //     token values). If the backup or rewrite fails, defaults are still
    //     returned and `*error` reports the failure; the app stays usable.
    //
    // `path` defaults to filePath(); pass an explicit path for testing. `error`
    // is cleared on entry and left empty on success. The error message never
    // contains token values.
    static Settings loadOrCreateDefaults(const QString& path = QString(),
                                         QString* error = nullptr);

    // Persist these settings to a settings file.
    //
    // `path` defaults to filePath() (the OS-specific settings file); pass an
    // explicit path for testing. Unlike load(), this DOES have side effects:
    //   - It creates the parent directory if it does not already exist (so a
    //     first save on a fresh machine works without a separate setup step).
    //   - It writes toJson() to the file, atomically (Qt's default temp-then-
    //     rename), overwriting any existing content.
    //
    // Returns true on success. On failure (the directory can't be created or the
    // file can't be written) returns false and, if `error` is non-null, sets it
    // to a human-readable message. `error` is cleared on entry and left empty on
    // success. The error message never contains token values.
    bool save(const QString& path = QString(), QString* error = nullptr) const;
};
