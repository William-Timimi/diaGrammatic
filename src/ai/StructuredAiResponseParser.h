#pragma once

#include "StructuredAiResponse.h"

#include <QString>

/**
 * StructuredAiResponseParser
 * --------------------------
 * Parses and validates the STRUCTURED JSON reply an AI provider returns (PRD
 * Section 7) into an in-memory StructuredAiResponse. This is the step that runs
 * between receiving the model's raw text (AiResponse::rawText) and applying any
 * operations: it guarantees the app never tries to act on malformed or
 * unsupported data, and that invalid JSON is surfaced as an error rather than
 * crashing the app.
 *
 * The structured-response system prompt (StructuredAiPrompt) asks the model to
 * emit JSON ONLY, with this shape:
 *
 *   {
 *     "message":    "A natural language response to show to the user.",
 *     "operations": [ { "type": ..., "path": ..., "content": ... }, ... ],
 *     "warnings":   [ "..." , ... ],
 *     "summary":    "A short summary of what you changed."
 *   }
 *
 * This module ONLY parses and validates; it does NOT apply operations or perform
 * any file/workspace I/O (those are separate, later Section 7 tasks).
 */
namespace StructuredAiResponseParser {

// Parses `raw` (the model's reply text) into `*out` and returns true on success.
//
// Robustness: models sometimes wrap JSON in a Markdown ```json … ``` fence even
// when told not to; a single leading/trailing fence is stripped before parsing
// so such replies still parse. Anything else outside the JSON is a parse error.
//
// Validation (returns false and sets `*error` to a human-readable reason, leaving
// `*out` in a default/partial state — never crashes):
//   - empty input, invalid JSON, or a non-object root;
//   - "operations" present but not an array, or an element that is not an object;
//   - an operation with an empty "type", or a "type" that is not one of the five
//     supported AiOperationKind values;
//   - an operation missing the "path" it requires, or the "content" it requires
//     (every kind needs a path; every kind except delete_file needs content).
//
// On success `*out` carries:
//   - message: the "message" string (empty if the model omitted it — valid);
//   - operations: each parsed AiOperation, in order;
//   - warnings: the "warnings" string array (non-string entries skipped);
//   - summary: the "summary" string (empty if omitted).
// `error` may be null if the caller does not want the failure reason. On success
// `*error` is cleared.
bool parse(const QString& raw, StructuredAiResponse* out, QString* error = nullptr);

}  // namespace StructuredAiResponseParser
