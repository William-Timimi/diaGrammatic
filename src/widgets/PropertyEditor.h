#pragma once

#include <QWidget>
#include <QTextEdit>
#include <QPushButton>
#include <QLineEdit>
#include <QComboBox>
#include <QVBoxLayout>
#include <QScrollArea>
#include <QLabel>
#include <QCheckBox>
#include <QSpinBox>
#include <QColor>
#include <QList>

class QGraphicsScene;
class FontSelector;
class DiagramComponent;
class ClassComponent;
class GroupComponent;
class TextStyleComponent;
class ColorSwatchComponent;
typedef QList<DiagramComponent*> DiagramComponentList;

/**
 * FieldEditor
 *
 * One row of inputs editing a single ClassField: a visibility combo
 * (+ / - / # / ~), a name line edit, a type line edit, a comment line edit, and
 * a "×" delete button. Laid out as "[vis] name : type // comment [×]".
 * Used internally by PropertyEditor's class editor; one instance per field.
 * All four inputs (visibility/name/type/comment) are round-tripped to the model
 * by PropertyEditor (stored on ClassField::comment, persisted via toText()).
 */
class FieldEditor : public QWidget {
    Q_OBJECT
public:
    explicit FieldEditor(QWidget* parent = nullptr);

    QString visibility() const;                   // Current visibility symbol (+, -, #, ~)
    void setVisibility(const QString& vis);       // Selects the matching combo entry (no-op if not found)

    QString name() const;                         // Field name text
    void setName(const QString& name);

    QString type() const;                         // Field type text (may be empty)
    void setType(const QString& type);

    QString comment() const;                      // Free-form comment text (may be empty)
    void setComment(const QString& comment);

signals:
    void deleteRequested();   // Emitted when the "×" button is clicked
    void fieldChanged();      // Emitted on any edit of visibility/name/type/comment

private:
    QComboBox* m_visibilityCombo;  // + / - / # / ~ (data == display text)
    QLineEdit* m_nameEdit;
    QLineEdit* m_typeEdit;
    QLineEdit* m_commentEdit;
    QPushButton* m_deleteButton;
};

/**
 * MethodEditor
 *
 * One row of inputs editing a single ClassMethod: visibility combo, name,
 * parameters, return type, comment, and a "×" delete button. Laid out as
 * "[vis] name ( params ) : returnType // comment [×]". Used internally by
 * PropertyEditor's class editor; one instance per method.
 * All inputs (visibility/name/parameters/returnType/comment) are round-tripped
 * to the model by PropertyEditor (stored on ClassMethod::comment).
 */
class MethodEditor : public QWidget {
    Q_OBJECT
public:
    explicit MethodEditor(QWidget* parent = nullptr);

    QString visibility() const;                   // Current visibility symbol (+, -, #, ~)
    void setVisibility(const QString& vis);       // Selects the matching combo entry (no-op if not found)

    QString name() const;                         // Method name text
    void setName(const QString& name);

    QString parameters() const;                   // Parameter list text (may be empty)
    void setParameters(const QString& params);

    QString returnType() const;                   // Return type text (may be empty)
    void setReturnType(const QString& type);

    QString comment() const;                      // Free-form comment text (may be empty)
    void setComment(const QString& comment);

signals:
    void deleteRequested();   // Emitted when the "×" button is clicked
    void methodChanged();     // Emitted on any edit of visibility/name/params/returnType/comment

private:
    QComboBox* m_visibilityCombo;
    QLineEdit* m_nameEdit;
    QLineEdit* m_parametersEdit;
    QLineEdit* m_returnTypeEdit;
    QLineEdit* m_commentEdit;
    QPushButton* m_deleteButton;
};

/**
 * PropertyEditor
 *
 * Side panel (hosted by MainWindow) that edits the currently selected
 * diagram component(s). Width is constrained to 300-400px. It does not keep its
 * own copy of the data: edits are written straight back into the live
 * DiagramComponent objects.
 *
 * The UI is built dynamically by setSelectedComponents() based on the selection:
 *   - Empty selection: a "Select a component..." placeholder.
 *   - Multiple selection: a "Multiple components selected (N)" message; no editing.
 *   - Single ClassComponent: the structured class editor (setupClassEditor) with
 *     class name, abstract checkbox, comment, and add/remove rows of FieldEditor
 *     and MethodEditor inside a scroll area. Fields/methods are populated from the
 *     component (populateFromClass) and written back via applyToClass() on every
 *     change. applyToClass skips empty-named field/method rows, defaults a blank
 *     field type to "unknown" and a blank return type to "void".
 *   - Single GroupComponent: a dedicated group editor (setupGroupEditor) with a
 *     name field, a multi-line description, a "Represents a system boundary"
 *     checkbox, and -- shown only while that checkbox is ticked -- a multi-line
 *     "system boundary description" field. Edits write straight into the group.
 *   - Single TextStyleComponent (Style Guide): the text-style editor
 *     (setupTextStyleEditor) with style name, sample content, a font-family picker
 *     (FontSelector -> a drop-down of every font on the machine with All / User-
 *     installed tabs and type-ahead), a font-STYLE combo (the variants available
 *     for the chosen family per QFontDatabase::styles() -- Bold/Light/Italic/...;
 *     just a single "Normal" entry when the family has only one style), a
 *     point-size spin,
 *     a colour section (a colour-picker button + a "#rrggbb" hex line edit + a
 *     "pick from palette" combo listing the swatches in the same scene), and an
 *     "Only use this colour for this text style" checkbox. The hex edit is the
 *     source of truth for the colour; the button and palette combo write into it.
 *   - Single ColorSwatchComponent (Style Guide): the swatch editor
 *     (setupSwatchEditor) with a colour-picker button, a "#rrggbb" hex edit, a
 *     swatch-name field, and a multi-line "where is this colour used?" description
 *     (stored as the component comment). Edits write straight into the swatch.
 *     Changing the swatch's colour ALSO recolours every TextStyleComponent in the
 *     same scene that was using the swatch's previous colour (so a style guide's
 *     text samples track the swatch they were picked from -- see
 *     applyToSwatch()/updateLinkedTextStyles()). The colour-picker buttons open a
 *     live QColorDialog: the colour is applied (and linked text styles recoloured)
 *     in real time as the user moves around the picker, and reverted if the dialog
 *     is cancelled.
 *
 * The text-style "pick from palette" combo and (implicitly) any colour combo use a
 * delegate that paints a small colour square -- with a thin white border -- on the
 * RIGHT of each dropdown row, previewing that entry's colour.
 *   - Single non-class component: a single QTextEdit (setupGenericEditor)
 *     pre-filled with comp->toText(); each edit calls comp->fromText() to push
 *     the raw text back into the component.
 *
 * Rebuild mechanics: setSelectedComponents() tears down the previous UI via
 * clearLayout() (recursive deleteLater of widgets/child layouts) and resets all
 * widget pointers to nullptr; m_isClassMode tracks which editor is active.
 * applyToClass() guards against widgets that may have been destroyed.
 *
 * Side effects: editing mutates the selected component(s) directly. This class
 * emits no signals of its own; redraw of the canvas is the component's concern.
 *
 * Ownership/lifetime: all child widgets are parented within this panel (or its
 * content widget) and recreated on each selection change. Created and owned by
 * MainWindow.
 */
class PropertyEditor : public QWidget {
    Q_OBJECT

public:
    explicit PropertyEditor(QWidget* parent = nullptr);

    // Sets the current selection and rebuilds the whole panel to match it
    // (placeholder / multi-select message / class editor / generic text editor;
    // see class notes). Stores the list and pre-fills editors from the component.
    void setSelectedComponents(const DiagramComponentList& components);

private slots:
    // Appends a new FieldEditor row (pre-filled "+ newField : string") and applies
    // it to the class immediately. Class mode only.
    void addField();
    // Appends a new MethodEditor row (pre-filled "+ newMethod() : void") and applies
    // it to the class immediately. Class mode only.
    void addMethod();
    // Removes the FieldEditor that requested deletion and re-applies to the class.
    void onFieldDeleted();
    // Removes the MethodEditor that requested deletion and re-applies to the class.
    void onMethodDeleted();
    // Any field row edit -> applyToClass().
    void onFieldChanged();
    // Any method row edit -> applyToClass().
    void onMethodChanged();
    // Class name / comment / abstract change -> applyToClass().
    void onClassPropertyChanged();

    // Group name / description / system-boundary fields change -> applyToGroup().
    // onSystemBoundaryToggled() also shows/hides the boundary-description field.
    void onGroupPropertyChanged();
    void onSystemBoundaryToggled();

    // Any text-style field change -> refresh the colour button + applyToTextStyle().
    void onTextStylePropertyChanged();
    // The font FAMILY changed (FontSelector) -> repopulate the style combo for the
    // new family (keeping the current style if it still exists), then apply.
    void onTextStyleFontChanged();
    // Colour-picker button (text style): opens a LIVE QColorDialog and writes the
    // current colour's hex into the hex edit on every change (so the sample text
    // recolours in real time as the user moves around the picker); cancelling
    // reverts to the colour shown when the dialog opened.
    void onTextStyleColorButtonClicked();
    // Palette combo (text style): index>0 selects a scene swatch's colour and
    // writes its hex into the hex edit.
    void onTextStyleSwatchPicked(int index);

    // Any swatch field change -> refresh the colour button + applyToSwatch().
    void onSwatchPropertyChanged();
    // Colour-picker button (swatch): opens a LIVE QColorDialog. While the user
    // moves around the picker the chosen colour is written into the hex edit on
    // every change (driving applyToSwatch + recolouring linked text styles in real
    // time); cancelling the dialog reverts to the colour shown when it opened.
    void onSwatchColorButtonClicked();

private:
    void setupClassEditor();                      // Builds the structured class-editing UI
    void setupGroupEditor();                      // Builds the group-editing UI (name/description/boundary)
    void setupTextStyleEditor();                  // Builds the Style Guide text-style editor
    void setupSwatchEditor();                     // Builds the Style Guide colour-swatch editor
    void setupGenericEditor();                    // Builds the single-text-area UI for non-class components
    void clearLayout(QLayout* layout);            // Recursively deleteLater()s widgets/child layouts of a layout
    void populateFromClass(ClassComponent* classComp);  // Fills name/comment/abstract and rebuilds field/method rows
    void populateFromGroup(GroupComponent* groupComp);  // Fills the group editor from the component
    void populateFromTextStyle(TextStyleComponent* tsComp);   // Fills the text-style editor from the component
    // Fill the font-style combo with FontSelector::styleOptionsFor(displayBase) --
    // the variants of a (possibly grouped) font. When there is 0/1 option the combo
    // gets a single "Normal" entry. Selects the option matching (preferFamily,
    // preferStyle) if present, else Regular, else the first. Blocks its own signals
    // while repopulating. Each item's data is a QStringList {family, style} naming
    // the concrete font to store on the model.
    void populateStyleCombo(const QString& displayBase, const QString& preferFamily,
                            const QString& preferStyle);
    void populateFromSwatch(ColorSwatchComponent* swatchComp); // Fills the swatch editor from the component
    void applyToClass();                          // Writes current UI values back into the selected ClassComponent
    void applyToGroup();                          // Writes current UI values back into the selected GroupComponent
    void applyToTextStyle();                      // Writes current UI values back into the selected TextStyleComponent
    void applyToSwatch();                         // Writes current UI values back into the selected ColorSwatchComponent
    // Recolour every TextStyleComponent in `scene` whose text colour equals
    // `oldColor` to `newColor` (so editing a swatch updates the text styles that
    // were using its colour). No-op if scene is null, the colours are equal, or
    // oldColor is invalid.
    void updateLinkedTextStyles(QGraphicsScene* scene, const QColor& oldColor, const QColor& newColor);
    // Tint `button` to show colour `hex` (a "#rrggbb" string) as a small swatch.
    static void updateColorButton(QPushButton* button, const QString& hex);

    // UI for class editing
    QScrollArea* m_scrollArea;     // Scrolls the class editor content
    QWidget* m_contentWidget;      // Holds the class editor groups
    QVBoxLayout* m_mainLayout;     // Vertical layout inside m_contentWidget

    QLineEdit* m_classNameEdit;    // Class name
    QTextEdit* m_commentEdit;      // Class comment/description
    QCheckBox* m_abstractCheckbox; // Whether the class is abstract

    QWidget* m_fieldsContainer;        // Parent of the FieldEditor rows
    QVBoxLayout* m_fieldsLayout;       // Layout the field rows are added to
    QList<FieldEditor*> m_fieldEditors;// Live field rows, in display order
    QPushButton* m_addFieldButton;     // "+ Add Field"

    QWidget* m_methodsContainer;          // Parent of the MethodEditor rows
    QVBoxLayout* m_methodsLayout;         // Layout the method rows are added to
    QList<MethodEditor*> m_methodEditors; // Live method rows, in display order
    QPushButton* m_addMethodButton;       // "+ Add Method"

    // Generic text editor for non-class components (uses component toText/fromText)
    QTextEdit* m_genericTextEdit;

    // Group editor widgets (valid only while m_isGroupMode).
    QLineEdit* m_groupNameEdit;            // Group title
    QTextEdit* m_groupDescriptionEdit;     // Group description (stored as the component comment)
    QCheckBox* m_systemBoundaryCheckbox;   // "Represents a system boundary"
    QWidget* m_boundaryDescContainer;      // Container shown only when the checkbox is ticked
    QTextEdit* m_boundaryDescEdit;         // Free text describing the system boundary

    // Text-style editor widgets (valid only while m_isTextStyleMode).
    QLineEdit* m_textStyleNameEdit;        // Style name
    QLineEdit* m_textStyleContentEdit;     // Sample content text
    FontSelector* m_textStyleFontCombo;    // Font family picker (All / User-installed tabs)
    QComboBox* m_textStyleStyleCombo;      // Font style/variant (Bold/Light/Italic/... or "Normal")
    QSpinBox* m_textStyleSizeSpin;         // Point size
    QPushButton* m_textColorButton;        // Opens a colour picker for the text colour
    QLineEdit* m_textColorHexEdit;         // "#rrggbb" hex (source of truth for the colour)
    QComboBox* m_textColorSwatchCombo;     // "pick from palette" (scene swatches)
    QCheckBox* m_textExclusiveCheckbox;    // "Only use this colour for this text style"

    // Swatch editor widgets (valid only while m_isSwatchMode).
    QPushButton* m_swatchColorButton;      // Opens a colour picker for the swatch colour
    QLineEdit* m_swatchColorHexEdit;       // "#rrggbb" hex (source of truth for the colour)
    QLineEdit* m_swatchNameEdit;           // Swatch name
    QTextEdit* m_swatchDescriptionEdit;    // Where the colour is used (component comment)
    // The swatch colour as of the last apply, used to find the text styles that
    // were using it when the colour next changes (applyToSwatch). Set in
    // populateFromSwatch and advanced on every applied change.
    QColor m_swatchColorBaseline;

    DiagramComponentList m_selectedComponents;  // Components currently being edited
    bool m_isClassMode;                          // True when the class editor is active (vs generic)
    bool m_isGroupMode;                          // True when the group editor is active
    bool m_isTextStyleMode;                      // True when the text-style editor is active
    bool m_isSwatchMode;                         // True when the swatch editor is active
    // Guard set while setSelectedComponents() builds/populates the editors. The
    // editors' valueChanged signals fire during population; without this guard
    // applyToClass()/the generic write-back would run against half-built editor
    // lists and wipe the component's data. applyToClass() and the generic editor
    // callback bail out early when this is true.
    bool m_updating;
};
