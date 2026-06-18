#pragma once

#include <QString>
#include <QList>
#include <QPair>
#include "../DiagramType.h"

class DiagramCanvas;
class ClassComponent;
struct ClassField;
struct ClassMethod;

/**
 * PromptGenerator
 *
 * Stateless utility (single static entry point) that converts a DiagramCanvas
 * into a human/LLM-readable Markdown description of the diagram. The result is
 * the "prompt" text shown by PromptWindow and intended to be fed to an LLM so
 * it can reason about, or generate code from, the diagram.
 *
 * Role in architecture: read-only consumer of the model. It walks the canvas's
 * components() and connections() and renders them as Markdown. It pulls plain
 * text from components via DiagramComponent::name()/comment()/toText(), and for
 * ClassComponent specifically it also enumerates fields()/methods() using their
 * ClassField::toString()/ClassMethod::toString(). It owns nothing and modifies
 * nothing.
 *
 * The PromptPreset selects the document structure (see enum below). The
 * diagram type only affects the top-level "# <Type> Diagram" heading
 * (getDiagramTypeName); it does NOT change which fields are included.
 */

// Selects the layout of the generated Markdown prompt. (Comments describe the
// effective behavior implemented in the .cpp.)
enum class PromptPreset {
    OverviewFirst,    // Overview list + relationships, then detailed per-component specs.
    NamesFirst,       // Bare name list, then connections, then per-component code blocks.
    Grouped           // One section per component bundling its details + its relationships.
};

class PromptGenerator {
public:
    // Produce the full Markdown prompt for `canvas` using the given `preset`.
    // Pure function: no side effects, returns the prompt string. Dispatches to
    // the matching private generator (defaults to OverviewFirst).
    //
    // Common to all presets: the document opens with "# <Diagram Type Name>".
    // Component bodies: ClassComponent renders **Fields**/**Methods** bullet
    // lists (from field/method toString()); every other component type is
    // rendered as its toText() inside a fenced ``` code block. A component's
    // comment() (if non-empty) is shown as its description.
    //
    // Per-preset OUTPUT FORMAT:
    //
    //  OverviewFirst:
    //    ## Overview         - bulleted "- **name**: comment" for each component
    //    ## Relationships    - "- from -> to (label)" for each connection
    //    ## Detailed Specifications
    //                        - "### name" + Description + Fields/Methods (class)
    //                          or toText() code block (non-class).
    //
    //  NamesFirst:
    //    ## Components        - bare "- name" list
    //    ## Full Details      - "- from -> to" per connection (no labels), then
    //                           "### name" + toText() code block for every
    //                           component (no special class field/method list).
    //
    //  Grouped:
    //    For each component: "## name" + Description + Fields/Methods (class) or
    //    toText() code block, followed by **Outgoing relationships** and
    //    **Incoming relationships** bullet lists derived from connections whose
    //    from()/to() is this component (each rendered "from -> to").
    static QString generate(DiagramCanvas* canvas, PromptPreset preset);

    // Mode-aware dispatch (Section 9). Produces the prompt for `canvas` according
    // to the prompt-generation `mode` string (a Settings::prompt.mode value, i.e.
    // one of the PromptMode constants in Settings.h):
    //   - PromptMode::RawUml ("raw_uml")            -> rawUml(canvas, preset)
    //   - anything else (incl. PromptMode::          -> naturalLanguage(canvas)
    //     NaturalLanguage, an empty/unknown string)
    // The fallback is the natural-language description, matching the app default
    // (Settings::prompt.mode defaults to "natural_language"). This is the single
    // entry point the UI uses so callers don't branch on the mode themselves.
    // `preset` only affects raw UML output; natural language ignores it.
    static QString generateForMode(DiagramCanvas* canvas, PromptPreset preset,
                                   const QString& mode);

    // Raw UML output mode (Section 9 "raw_uml" prompt mode). Returns the existing
    // structured Markdown prompt produced by generate() above, UNCHANGED. This is
    // the output the app uses when the prompt-generation setting is
    // PromptMode::RawUml (Settings: prompt.mode == "raw_uml"), i.e. the app's
    // original prompt behavior preserved alongside the new natural-language
    // generators. Functionally equivalent to generate(canvas, preset); provided as
    // a named, mode-explicit entry point so callers can request raw UML output by
    // intent (and so the mode is preserved if generate()'s role ever changes).
    static QString rawUml(DiagramCanvas* canvas, PromptPreset preset);

    // Whole-document natural-language prompt (Section 9 / Phase 8 "Implement
    // natural language generation from UML"). This is the mode-explicit entry
    // point used when the prompt-generation setting is
    // PromptMode::NaturalLanguage (Settings: prompt.mode == "natural_language",
    // the default), the readable-English counterpart of rawUml(). It walks the
    // canvas and COMPOSES the per-element generators below into one deterministic
    // English description rather than PlantUML/Markdown specs.
    //
    // OUTPUT FORMAT:
    //   "# <Diagram Type Name>\n\n"
    //   then, for each component (one blank-line-separated paragraph each):
    //     - ClassComponent: classToNaturalLanguage(), followed by one sentence per
    //       field (fieldToNaturalLanguage) and, per method,
    //       methodToNaturalLanguage() + parametersToNaturalLanguage() +
    //       returnTypeToNaturalLanguage(); the sentences are joined with " ".
    //     - any other component: a single sentence
    //       "There is an element named <name>." (or "...an unnamed element.")
    //       plus " It is described as: <comment>." when it has a comment.
    //   then a final relationships paragraph (space-joined), one sentence per
    //   connection: inheritanceToNaturalLanguage() if it applies, else
    //   associationToNaturalLanguage(), else a generic
    //   "The <from> element is connected to the <to> element." (with the optional
    //   labeled-relationship sentence). Connections with a null endpoint are
    //   skipped.
    //
    // SPECIAL CASE: for DiagramType::TechStackDiagram (which has no UML structure
    // or relationships) the body is a single techStackToNaturalLanguage() summary
    // built from the placed technologies' names and labels.
    //
    // Returns an empty string when `canvas` is null.
    static QString naturalLanguage(DiagramCanvas* canvas);

    // Natural-language description of a single UML class (Section 9 "natural_language"
    // prompt mode). Renders the CLASS ITSELF as a readable English sentence rather
    // than as PlantUML/Markdown; fields, methods, parameters, return types and
    // relationships are described by later, separate generators.
    //
    // OUTPUT FORMAT (deterministic, one sentence):
    //   - non-abstract, named "Dog":  "There is a class named Dog."
    //   - abstract,     named "Dog":  "There is an abstract class named Dog."
    //   - empty name:                 "There is an unnamed class." (or "...unnamed abstract class.")
    // If the class has a non-empty comment(), one further sentence is appended:
    //   " It is described as: <comment>."
    // Returns an empty string when `cls` is null.
    static QString classToNaturalLanguage(ClassComponent* cls);

    // Natural-language description of a single class FIELD/attribute (Section 9
    // "natural_language" prompt mode). Renders one readable English sentence that
    // ties the field back to its owning class.
    //
    // `className` is the name of the class the field belongs to (used verbatim;
    // when empty, the class is referred to as "unnamed class"). `field` supplies
    // the attribute's visibility, name, type and optional comment.
    //
    // OUTPUT FORMAT (deterministic, one sentence; <vis> is the spelled-out
    // visibility word — "public" for "+", "private" for "-", "protected" for "#",
    // "package" for "~" — and is omitted, with the article adjusted, when the
    // field has no visibility marker):
    //   - typed, visible:   "The Dog class has a private field named age with type int."
    //   - typed, no vis:    "The Dog class has a field named name with type string."
    //   - untyped:          "The Dog class has a field named name."     (no " with type ...")
    //   - empty class name: "The unnamed class has a field named name with type string."
    // If the field has a non-empty comment, one further sentence is appended:
    //   " It is described as: <comment>."
    // Returns an empty string when the field has no name.
    static QString fieldToNaturalLanguage(const QString& className, const ClassField& field);

    // Natural-language description of a single class METHOD/operation (Section 9
    // "natural_language" prompt mode). Renders one readable English sentence that
    // ties the method back to its owning class. This generator describes the
    // method ITSELF (its name and visibility); its parameters and return type are
    // described by separate, later generators and are NOT included here.
    //
    // `className` is the name of the class the method belongs to (used verbatim;
    // when empty, the class is referred to as "unnamed class"). `method` supplies
    // the operation's visibility, name and optional comment.
    //
    // OUTPUT FORMAT (deterministic, one sentence; <vis> is the spelled-out
    // visibility word — "public" for "+", "private" for "-", "protected" for "#",
    // "package" for "~" — and is omitted, with the article adjusted, when the
    // method has no visibility marker):
    //   - visible:   "The Dog class has a public method named bark."
    //   - no vis:    "The Dog class has a method named bark."
    //   - empty class name: "The unnamed class has a method named bark."
    // If the method has a non-empty comment, one further sentence is appended:
    //   " It is described as: <comment>."
    // Returns an empty string when the method has no name.
    static QString methodToNaturalLanguage(const QString& className, const ClassMethod& method);

    // Natural-language description of a single method's PARAMETERS/arguments
    // (Section 9 "natural_language" prompt mode). Renders one readable English
    // sentence about what the method takes, keyed on the method's own name. This
    // generator describes ONLY the parameter list; the method's visibility and
    // return type are handled by separate generators.
    //
    // The raw `method.parameters` text is parsed as a comma-separated list; each
    // item is split on the first ':' into "<name>: <type>" (an item with no ':'
    // is treated as a bare name with no type). Empty/whitespace-only items are
    // ignored. The indefinite article ("a"/"an") for each argument is chosen from
    // the first letter of the word that follows it (the type, or "argument" when
    // untyped): a vowel selects "an", otherwise "a".
    //
    // OUTPUT FORMAT (deterministic, one sentence; subject is "The <name> method"):
    //   - no parameters:        "The bark method takes no arguments."
    //   - one typed arg:        "The bark method takes a SoundSpace argument named soundSpace."
    //   - one untyped arg:      "The bark method takes an argument named soundSpace."
    //   - two args:             "The area method takes an int argument named w and
    //                            an int argument named h."
    //   (three or more are joined with ", " and a final ", and ".)
    // Returns an empty string when the method has no name.
    static QString parametersToNaturalLanguage(const ClassMethod& method);

    // Natural-language description of a single method's RETURN TYPE (Section 9
    // "natural_language" prompt mode). Renders one readable English sentence about
    // what the method returns, keyed on the method's own name. This generator
    // describes ONLY the return type; the method's visibility and parameters are
    // handled by separate generators.
    //
    // The `method.returnType` text is used verbatim (trimmed). "void" is rendered
    // as-is (i.e. "returns void"), matching the PRD example.
    //
    // OUTPUT FORMAT (deterministic, one sentence; subject is "The <name> method"):
    //   - typed:        "The bark method returns void."
    //   - typed:        "The area method returns int."
    //   - no return type: "The bark method has no declared return type."
    // Returns an empty string when the method has no name.
    static QString returnTypeToNaturalLanguage(const ClassMethod& method);

    // Natural-language description of a single INHERITANCE relationship (Section 9
    // "natural_language" prompt mode). Renders one readable English sentence for a
    // generalization (class inheritance) or realization (interface implementation)
    // edge, given the two endpoint names and the connection's type.
    //
    // `subclassName` is the deriving/implementing class (the connection's `from`
    // endpoint); `superclassName` is the base class or implemented interface (the
    // connection's `to` endpoint). Both are used verbatim (trimmed); when a name is
    // empty the endpoint is referred to as "unnamed class"/"unnamed interface".
    //
    // Only ConnectionType::Generalization and ConnectionType::Realization express an
    // inheritance relationship; every other ConnectionType (associations,
    // dependencies, etc.) is the concern of separate generators and yields an empty
    // string here.
    //
    // OUTPUT FORMAT (deterministic, one sentence):
    //   - Generalization:        "The Dog class inherits from the Animal class."
    //   - Realization:           "The Dog class implements the Drawable interface."
    //   - empty superclass name: "The Dog class inherits from an unnamed class."
    //   - empty subclass name:   "The unnamed class inherits from the Animal class."
    // Returns an empty string for any non-inheritance ConnectionType.
    static QString inheritanceToNaturalLanguage(const QString& subclassName,
                                                const QString& superclassName,
                                                ConnectionType type);

    // Natural-language description of a single ASSOCIATION-style relationship
    // (Section 9 "natural_language" prompt mode). Renders one readable English
    // sentence for the non-inheritance class relationships — plain association,
    // aggregation, composition and dependency — given the two endpoint names, an
    // optional connection label, and the connection's type.
    //
    // `fromName` is the source/owning endpoint (the connection's `from`); `toName`
    // is the target endpoint (the connection's `to`). Both are used verbatim
    // (trimmed); when a name is empty the endpoint is referred to as "unnamed
    // class". `label` is the connection's optional label text; when non-empty a
    // second sentence is appended: ` The relationship is labeled "<label>".`
    //
    // Only the association-style ConnectionTypes below produce a sentence; every
    // other ConnectionType (Generalization/Realization are the inheritance
    // generator's concern; messages, transitions, include/extend, etc.) yields an
    // empty string here.
    //
    // OUTPUT FORMAT (deterministic, one sentence, plus the optional label sentence):
    //   - Association:  "The Dog class is associated with the Owner class."
    //   - Aggregation:  "The Car class aggregates the Wheel class."
    //   - Composition:  "The House class is composed of the Room class."
    //   - Dependency:   "The Order class depends on the Product class."
    //   - empty target name:  "The Dog class is associated with an unnamed class."
    //   - empty source name:  "The unnamed class is associated with the Owner class."
    // Returns an empty string for any non-association ConnectionType.
    static QString associationToNaturalLanguage(const QString& fromName,
                                                const QString& toName,
                                                const QString& label,
                                                ConnectionType type);

    // Natural-language summary of a TECH STACK diagram (Section 9
    // "natural_language" prompt mode). Renders one readable English sentence
    // listing the technologies placed on a tech stack board. Unlike a UML graph,
    // a tech stack board has no relationships, so a single flat sentence captures
    // its meaning.
    //
    // `technologies` is the ordered list of placed technologies; each entry's
    // `.first` is the technology display name (e.g. "React") and `.second` is its
    // OPTIONAL user-supplied label (e.g. "v18", "primary DB"), empty when none.
    // Names are used verbatim (trimmed); entries with an empty name are skipped.
    // When an entry has a non-empty label it is rendered as
    // `<name> (labeled "<label>")`.
    //
    // OUTPUT FORMAT (deterministic, one sentence):
    //   - none:    "The tech stack diagram has no technologies selected."
    //   - one:     "The tech stack diagram includes React."
    //   - labeled: "The tech stack diagram includes PostgreSQL (labeled \"primary DB\")."
    //   - two:     "The tech stack diagram includes React and Vue."
    //   - three+:  "The tech stack diagram includes React, Vue, and Python."
    //   (three or more names are joined with ", " and a final ", and ".)
    static QString techStackToNaturalLanguage(
        const QList<QPair<QString, QString>>& technologies);

private:
    // Implementations of the three presets described above.
    static QString generateOverviewFirst(DiagramCanvas* canvas);
    static QString generateNamesFirst(DiagramCanvas* canvas);
    static QString generateGrouped(DiagramCanvas* canvas);

    // Map a DiagramType to its display name used in the top "# ..." heading
    // (e.g. "Class Diagram"); falls back to "UML Diagram".
    static QString getDiagramTypeName(DiagramType type);
};
