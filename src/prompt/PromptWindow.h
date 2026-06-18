#pragma once

#include <QWidget>
#include <QTextEdit>
#include "PromptGenerator.h"

class DiagramCanvas;

/**
 * PromptWindow
 *
 * A QWidget (used as a panel/tab in the editor UI) that displays the Markdown
 * prompt produced by PromptGenerator for the currently active diagram. It is a
 * thin, read-only view: a single read-only QTextEdit (monospaced Consolas /
 * Courier New fallback, 10pt) fills the widget and shows the generated text.
 *
 * Role in architecture: observes a DiagramCanvas and re-renders the prompt
 * whenever the diagram changes. It connects to DiagramCanvas::modifiedChanged
 * so any edit that flips the modified flag triggers regeneratePrompt(). It does
 * NOT own the canvas (just holds a non-owning pointer that may be null).
 *
 * Typical use: setCanvas() to point it at a diagram, setPreset() to choose the
 * PromptGenerator layout, setContext() to prepend user-supplied context. Each
 * of these setters regenerates the displayed prompt immediately.
 *
 * Output composition: the displayed text is
 * PromptGenerator::generateForMode(canvas, preset, mode), where `mode` is the
 * prompt-generation mode (Section 9; a Settings::prompt.mode value). In the
 * default "natural_language" mode this is the readable natural-language
 * description; in "raw_uml" mode it is the original structured Markdown prompt.
 * If a non-empty context was provided, it is prepended verbatim, followed by a
 * literal "\n\nhere is more info\n\n" separator, then the generated prompt. With
 * no canvas the view shows "No diagram selected.".
 */
class PromptWindow : public QWidget {
    Q_OBJECT

public:
    explicit PromptWindow(QWidget* parent = nullptr);

    // Switch the diagram being described. Disconnects signals from the previous
    // canvas, stores the new one (may be null), connects its modifiedChanged
    // signal, and regenerates the prompt. Non-owning: caller retains ownership.
    void setCanvas(DiagramCanvas* canvas);

    // Choose which PromptGenerator layout to use and regenerate immediately.
    void setPreset(PromptPreset preset);

    // Choose the prompt-generation mode (Section 9) and regenerate immediately.
    // `mode` is a Settings::prompt.mode value (one of the PromptMode constants):
    // "raw_uml" emits the structured UML prompt; any other value (including the
    // default "natural_language") emits the natural-language description.
    void setPromptMode(const QString& mode);

    // Set user-supplied context text prepended to the generated prompt (see
    // class header for exact composition) and regenerate immediately.
    void setContext(const QString& context);

    // Return the plain text currently shown in the text edit (the full prompt,
    // including any prepended context).
    QString promptText() const;

public slots:
    // Rebuild and display the prompt from the current canvas/preset/context.
    // Shows "No diagram selected." if no canvas is set. Invoked by the setters
    // above and automatically on the canvas's modifiedChanged signal.
    void regeneratePrompt();

private:
    // Connect/disconnect the current canvas's modifiedChanged signal to
    // regeneratePrompt(). Safe to call with a null m_canvas (no-op).
    void connectCanvasSignals();
    void disconnectCanvasSignals();

    DiagramCanvas* m_canvas;        // Observed diagram; not owned, may be null.
    QTextEdit* m_promptText;        // Read-only display widget (owned by Qt parent).
    PromptPreset m_currentPreset;   // Active layout; defaults to OverviewFirst.
    QString m_context;              // Optional user text prepended to the prompt.
    QString m_promptMode;           // Section 9 mode; defaults to natural_language.
};
