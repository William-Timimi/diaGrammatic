#pragma once

#include <QString>

/**
 * StructuredAiPrompt
 * ------------------
 * The single source of truth for the system prompt that instructs the enabled AI
 * provider to reply with a STRUCTURED JSON response (PRD Section 7), rather than
 * free-form prose. The rest of the app obtains the prompt from here and puts it in
 * `AiRequest::systemPrompt`; it must never inline its own copy.
 *
 * This module ONLY provides the prompt text. Defining the structured response
 * types, parsing/validating the model's JSON reply, applying the operations, and
 * displaying the user-facing `message` are separate, later Section 7 tasks.
 *
 * The schema the prompt asks the model to emit is:
 *
 *   {
 *     "message":    "A natural language response to show to the user.",
 *     "operations": [ ... ],   // file/workspace changes only
 *     "warnings":   [ ... ],   // optional caveats
 *     "summary":    "A short summary of what you changed."
 *   }
 *
 * Supported operation `type` values (first version): replace_file, patch_file,
 * create_file, delete_file, update_workspace_document. `patch_file` payloads are
 * unified diffs.
 */
namespace StructuredAiPrompt {

// Returns the full structured-response system prompt described in PRD Section 7.
// The string instructs the model to:
//   - reply with VALID JSON ONLY (no Markdown fences, no commentary outside it),
//   - use the {message, operations, warnings, summary} schema,
//   - keep user-facing text in "message" and file/workspace changes in
//     "operations" (never mixing the two),
//   - use relative paths, make small focused changes, and avoid changes the user
//     did not ask for,
//   - emit valid unified diffs for patch operations, and
//   - generate natural language from UML for prompt requests unless the raw-UML
//     setting is enabled.
// The text is deterministic (same value every call) so it is unit-testable.
QString systemPrompt();

}  // namespace StructuredAiPrompt
