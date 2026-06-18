#include "PropertyEditor.h"
#include "../components/DiagramComponent.h"
#include "../components/ClassComponent.h"
#include "../components/GroupComponent.h"
#include "../components/TextStyleComponent.h"
#include "../components/ColorSwatchComponent.h"
#include "FontSelector.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QLabel>
#include <QGroupBox>
#include <QFrame>
#include <QColorDialog>
#include <QGraphicsScene>
#include <QStyledItemDelegate>
#include <QPainter>
#include <QPen>
#include <QFontDatabase>
#include <QSignalBlocker>

// ============================================================================
// SwatchSquareDelegate
//
// Item delegate for the colour combos: after the normal text/selection painting,
// it draws a small colour square -- with a thin white border -- on the RIGHT of
// each dropdown row. The square's colour comes from the item's Qt::UserRole data
// (a "#rrggbb" string, as stored by QComboBox::addItem(text, data)); rows whose
// data is empty/invalid (e.g. the "Pick from palette…" placeholder) get no square.
// ============================================================================
namespace {
class SwatchSquareDelegate : public QStyledItemDelegate {
public:
    using QStyledItemDelegate::QStyledItemDelegate;

    QSize sizeHint(const QStyleOptionViewItem& option, const QModelIndex& index) const override {
        QSize s = QStyledItemDelegate::sizeHint(option, index);
        s.setWidth(s.width() + 30);   // reserve room for the colour square on the right
        return s;
    }

    void paint(QPainter* painter, const QStyleOptionViewItem& option, const QModelIndex& index) const override {
        QStyledItemDelegate::paint(painter, option, index);

        const QString hex = index.data(Qt::UserRole).toString();
        if (hex.isEmpty()) {
            return;
        }
        QColor c(hex);
        if (!c.isValid()) {
            return;
        }
        const int sz = qMin(option.rect.height() - 6, 18);
        if (sz <= 0) {
            return;
        }
        QRect square(option.rect.right() - sz - 6,
                     option.rect.center().y() - sz / 2,
                     sz, sz);
        painter->save();
        painter->setRenderHint(QPainter::Antialiasing, false);
        painter->setBrush(c);
        painter->setPen(QPen(Qt::white, 1));   // small white border around the swatch
        painter->drawRect(square);
        painter->restore();
    }
};
} // namespace

// ============================================================================
// FieldEditor Implementation
// ============================================================================

FieldEditor::FieldEditor(QWidget* parent)
    : QWidget(parent)
    , m_visibilityCombo(new QComboBox(this))
    , m_nameEdit(new QLineEdit(this))
    , m_typeEdit(new QLineEdit(this))
    , m_commentEdit(new QLineEdit(this))
    , m_deleteButton(new QPushButton("×", this))
{
    QHBoxLayout* layout = new QHBoxLayout(this);
    layout->setContentsMargins(0, 2, 0, 2);

    // Visibility
    m_visibilityCombo->addItem("+", "+");
    m_visibilityCombo->addItem("-", "-");
    m_visibilityCombo->addItem("#", "#");
    m_visibilityCombo->addItem("~", "~");
    m_visibilityCombo->setFixedWidth(40);

    // Name
    m_nameEdit->setPlaceholderText("name");
    m_nameEdit->setMinimumWidth(80);

    // Type
    m_typeEdit->setPlaceholderText("type (optional)");
    m_typeEdit->setMinimumWidth(80);

    // Comment
    m_commentEdit->setPlaceholderText("comment (optional)");
    m_commentEdit->setMinimumWidth(100);

    // Delete button
    m_deleteButton->setFixedSize(20, 20);
    m_deleteButton->setToolTip("Delete field");

    layout->addWidget(m_visibilityCombo);
    layout->addWidget(m_nameEdit);
    layout->addWidget(new QLabel(":", this));
    layout->addWidget(m_typeEdit);
    layout->addWidget(new QLabel("//", this));
    layout->addWidget(m_commentEdit);
    layout->addWidget(m_deleteButton);

    connect(m_deleteButton, &QPushButton::clicked, this, &FieldEditor::deleteRequested);

    // Connect all inputs to emit fieldChanged signal
    connect(m_visibilityCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &FieldEditor::fieldChanged);
    connect(m_nameEdit, &QLineEdit::textChanged, this, &FieldEditor::fieldChanged);
    connect(m_typeEdit, &QLineEdit::textChanged, this, &FieldEditor::fieldChanged);
    connect(m_commentEdit, &QLineEdit::textChanged, this, &FieldEditor::fieldChanged);
}

QString FieldEditor::visibility() const { return m_visibilityCombo->currentData().toString(); }
void FieldEditor::setVisibility(const QString& vis) {
    int index = m_visibilityCombo->findData(vis);
    if (index >= 0) m_visibilityCombo->setCurrentIndex(index);
}

QString FieldEditor::name() const { return m_nameEdit->text(); }
void FieldEditor::setName(const QString& name) { m_nameEdit->setText(name); }

QString FieldEditor::type() const { return m_typeEdit->text(); }
void FieldEditor::setType(const QString& type) { m_typeEdit->setText(type); }

QString FieldEditor::comment() const { return m_commentEdit->text(); }
void FieldEditor::setComment(const QString& comment) { m_commentEdit->setText(comment); }

// ============================================================================
// MethodEditor Implementation
// ============================================================================

MethodEditor::MethodEditor(QWidget* parent)
    : QWidget(parent)
    , m_visibilityCombo(new QComboBox(this))
    , m_nameEdit(new QLineEdit(this))
    , m_parametersEdit(new QLineEdit(this))
    , m_returnTypeEdit(new QLineEdit(this))
    , m_commentEdit(new QLineEdit(this))
    , m_deleteButton(new QPushButton("×", this))
{
    QHBoxLayout* layout = new QHBoxLayout(this);
    layout->setContentsMargins(0, 2, 0, 2);

    // Visibility
    m_visibilityCombo->addItem("+", "+");
    m_visibilityCombo->addItem("-", "-");
    m_visibilityCombo->addItem("#", "#");
    m_visibilityCombo->addItem("~", "~");
    m_visibilityCombo->setFixedWidth(40);

    // Name
    m_nameEdit->setPlaceholderText("name");
    m_nameEdit->setMinimumWidth(80);

    // Parameters
    m_parametersEdit->setPlaceholderText("params (optional)");
    m_parametersEdit->setMinimumWidth(80);

    // Return type
    m_returnTypeEdit->setPlaceholderText("return type (optional)");
    m_returnTypeEdit->setMinimumWidth(60);

    // Comment
    m_commentEdit->setPlaceholderText("comment (optional)");
    m_commentEdit->setMinimumWidth(100);

    // Delete button
    m_deleteButton->setFixedSize(20, 20);
    m_deleteButton->setToolTip("Delete method");

    layout->addWidget(m_visibilityCombo);
    layout->addWidget(m_nameEdit);
    layout->addWidget(new QLabel("(", this));
    layout->addWidget(m_parametersEdit);
    layout->addWidget(new QLabel("):", this));
    layout->addWidget(m_returnTypeEdit);
    layout->addWidget(new QLabel("//", this));
    layout->addWidget(m_commentEdit);
    layout->addWidget(m_deleteButton);

    connect(m_deleteButton, &QPushButton::clicked, this, &MethodEditor::deleteRequested);

    // Connect all inputs to emit methodChanged signal
    connect(m_visibilityCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &MethodEditor::methodChanged);
    connect(m_nameEdit, &QLineEdit::textChanged, this, &MethodEditor::methodChanged);
    connect(m_parametersEdit, &QLineEdit::textChanged, this, &MethodEditor::methodChanged);
    connect(m_returnTypeEdit, &QLineEdit::textChanged, this, &MethodEditor::methodChanged);
    connect(m_commentEdit, &QLineEdit::textChanged, this, &MethodEditor::methodChanged);
}

QString MethodEditor::visibility() const { return m_visibilityCombo->currentData().toString(); }
void MethodEditor::setVisibility(const QString& vis) {
    int index = m_visibilityCombo->findData(vis);
    if (index >= 0) m_visibilityCombo->setCurrentIndex(index);
}

QString MethodEditor::name() const { return m_nameEdit->text(); }
void MethodEditor::setName(const QString& name) { m_nameEdit->setText(name); }

QString MethodEditor::parameters() const { return m_parametersEdit->text(); }
void MethodEditor::setParameters(const QString& params) { m_parametersEdit->setText(params); }

QString MethodEditor::returnType() const { return m_returnTypeEdit->text(); }
void MethodEditor::setReturnType(const QString& type) { m_returnTypeEdit->setText(type); }

QString MethodEditor::comment() const { return m_commentEdit->text(); }
void MethodEditor::setComment(const QString& comment) { m_commentEdit->setText(comment); }

// ============================================================================
// PropertyEditor Implementation
// ============================================================================

PropertyEditor::PropertyEditor(QWidget* parent)
    : QWidget(parent)
    , m_scrollArea(nullptr)
    , m_contentWidget(nullptr)
    , m_mainLayout(nullptr)
    , m_classNameEdit(nullptr)
    , m_commentEdit(nullptr)
    , m_abstractCheckbox(nullptr)
    , m_fieldsContainer(nullptr)
    , m_fieldsLayout(nullptr)
    , m_addFieldButton(nullptr)
    , m_methodsContainer(nullptr)
    , m_methodsLayout(nullptr)
    , m_addMethodButton(nullptr)
    , m_genericTextEdit(nullptr)
    , m_groupNameEdit(nullptr)
    , m_groupDescriptionEdit(nullptr)
    , m_systemBoundaryCheckbox(nullptr)
    , m_boundaryDescContainer(nullptr)
    , m_boundaryDescEdit(nullptr)
    , m_textStyleNameEdit(nullptr)
    , m_textStyleContentEdit(nullptr)
    , m_textStyleFontCombo(nullptr)
    , m_textStyleStyleCombo(nullptr)
    , m_textStyleSizeSpin(nullptr)
    , m_textColorButton(nullptr)
    , m_textColorHexEdit(nullptr)
    , m_textColorSwatchCombo(nullptr)
    , m_textExclusiveCheckbox(nullptr)
    , m_swatchColorButton(nullptr)
    , m_swatchColorHexEdit(nullptr)
    , m_swatchNameEdit(nullptr)
    , m_swatchDescriptionEdit(nullptr)
    , m_isClassMode(false)
    , m_isGroupMode(false)
    , m_isTextStyleMode(false)
    , m_isSwatchMode(false)
    , m_updating(false)
{
    setMinimumWidth(300);
    setMaximumWidth(400);

    // We'll create the UI dynamically based on what's selected
    QVBoxLayout* baseLayout = new QVBoxLayout(this);
    baseLayout->setContentsMargins(5, 5, 5, 5);

    QLabel* titleLabel = new QLabel("Properties", this);
    QFont titleFont = titleLabel->font();
    titleFont.setBold(true);
    titleLabel->setFont(titleFont);
    baseLayout->addWidget(titleLabel);

    // Placeholder
    QLabel* placeholderLabel = new QLabel("Select a component to edit properties", this);
    placeholderLabel->setWordWrap(true);
    placeholderLabel->setAlignment(Qt::AlignCenter);
    baseLayout->addWidget(placeholderLabel);
    baseLayout->addStretch();
}

void PropertyEditor::setSelectedComponents(const DiagramComponentList& components) {
    m_selectedComponents = components;

    // Reset mode up-front: a stale `true` from a previously-selected class/group
    // would let applyToClass()/applyToGroup() run against the not-yet-populated
    // editors below.
    m_isClassMode = false;
    m_isGroupMode = false;
    m_isTextStyleMode = false;
    m_isSwatchMode = false;

    // Clear existing UI
    QLayout* layout = this->layout();
    clearLayout(layout);

    // Reset all widget pointers to nullptr after clearing
    m_scrollArea = nullptr;
    m_contentWidget = nullptr;
    m_mainLayout = nullptr;
    m_classNameEdit = nullptr;
    m_commentEdit = nullptr;
    m_abstractCheckbox = nullptr;
    m_fieldsContainer = nullptr;
    m_fieldsLayout = nullptr;
    m_fieldEditors.clear();
    m_addFieldButton = nullptr;
    m_methodsContainer = nullptr;
    m_methodsLayout = nullptr;
    m_methodEditors.clear();
    m_addMethodButton = nullptr;
    m_genericTextEdit = nullptr;
    m_groupNameEdit = nullptr;
    m_groupDescriptionEdit = nullptr;
    m_systemBoundaryCheckbox = nullptr;
    m_boundaryDescContainer = nullptr;
    m_boundaryDescEdit = nullptr;
    m_textStyleNameEdit = nullptr;
    m_textStyleContentEdit = nullptr;
    m_textStyleFontCombo = nullptr;
    m_textStyleStyleCombo = nullptr;
    m_textStyleSizeSpin = nullptr;
    m_textColorButton = nullptr;
    m_textColorHexEdit = nullptr;
    m_textColorSwatchCombo = nullptr;
    m_textExclusiveCheckbox = nullptr;
    m_swatchColorButton = nullptr;
    m_swatchColorHexEdit = nullptr;
    m_swatchNameEdit = nullptr;
    m_swatchDescriptionEdit = nullptr;

    QVBoxLayout* baseLayout = qobject_cast<QVBoxLayout*>(layout);

    // Title
    QLabel* titleLabel = new QLabel("Properties", this);
    QFont titleFont = titleLabel->font();
    titleFont.setBold(true);
    titleLabel->setFont(titleFont);
    baseLayout->addWidget(titleLabel);

    if (components.isEmpty()) {
        QLabel* placeholderLabel = new QLabel("Select a component to edit properties", this);
        placeholderLabel->setWordWrap(true);
        placeholderLabel->setAlignment(Qt::AlignCenter);
        baseLayout->addWidget(placeholderLabel);
        baseLayout->addStretch();
        return;
    }

    if (components.size() > 1) {
        QLabel* multiLabel = new QLabel(QString("Multiple components selected (%1)").arg(components.size()), this);
        multiLabel->setWordWrap(true);
        multiLabel->setAlignment(Qt::AlignCenter);
        baseLayout->addWidget(multiLabel);
        baseLayout->addStretch();
        return;
    }

    // Single component selected. Guard the whole build+populate: setting values on
    // the freshly-created editors emits their change signals, which must NOT be
    // written back to the component (the editor lists aren't populated yet).
    DiagramComponent* comp = components.first();
    ClassComponent* classComp = dynamic_cast<ClassComponent*>(comp);
    GroupComponent* groupComp = dynamic_cast<GroupComponent*>(comp);
    TextStyleComponent* tsComp = dynamic_cast<TextStyleComponent*>(comp);
    ColorSwatchComponent* swatchComp = dynamic_cast<ColorSwatchComponent*>(comp);

    m_updating = true;
    if (classComp) {
        setupClassEditor();
        populateFromClass(classComp);
        m_isClassMode = true;
    } else if (groupComp) {
        setupGroupEditor();
        populateFromGroup(groupComp);
        m_isGroupMode = true;
    } else if (tsComp) {
        setupTextStyleEditor();
        populateFromTextStyle(tsComp);
        m_isTextStyleMode = true;
    } else if (swatchComp) {
        setupSwatchEditor();
        populateFromSwatch(swatchComp);
        m_isSwatchMode = true;
    } else {
        setupGenericEditor();
        m_genericTextEdit->setPlainText(comp->toText());
        m_isClassMode = false;
    }
    m_updating = false;
}

void PropertyEditor::setupClassEditor() {
    QVBoxLayout* baseLayout = qobject_cast<QVBoxLayout*>(this->layout());

    m_scrollArea = new QScrollArea(this);
    m_scrollArea->setWidgetResizable(true);
    m_scrollArea->setFrameShape(QFrame::NoFrame);

    m_contentWidget = new QWidget();
    m_mainLayout = new QVBoxLayout(m_contentWidget);

    // Class Name Section
    QGroupBox* nameGroup = new QGroupBox("Class Name", m_contentWidget);
    QVBoxLayout* nameLayout = new QVBoxLayout(nameGroup);
    m_classNameEdit = new QLineEdit(nameGroup);
    m_classNameEdit->setPlaceholderText("Class name");
    nameLayout->addWidget(m_classNameEdit);

    m_abstractCheckbox = new QCheckBox("Abstract class", nameGroup);
    nameLayout->addWidget(m_abstractCheckbox);

    m_mainLayout->addWidget(nameGroup);

    // Comment Section
    QGroupBox* commentGroup = new QGroupBox("Comment (optional)", m_contentWidget);
    QVBoxLayout* commentLayout = new QVBoxLayout(commentGroup);
    m_commentEdit = new QTextEdit(commentGroup);
    m_commentEdit->setPlaceholderText("Enter class description...");
    m_commentEdit->setMaximumHeight(60);
    commentLayout->addWidget(m_commentEdit);
    m_mainLayout->addWidget(commentGroup);

    // Fields Section
    QGroupBox* fieldsGroup = new QGroupBox("Fields", m_contentWidget);
    QVBoxLayout* fieldsGroupLayout = new QVBoxLayout(fieldsGroup);

    m_fieldsContainer = new QWidget(fieldsGroup);
    m_fieldsLayout = new QVBoxLayout(m_fieldsContainer);
    m_fieldsLayout->setContentsMargins(0, 0, 0, 0);
    m_fieldsLayout->setSpacing(2);

    fieldsGroupLayout->addWidget(m_fieldsContainer);

    m_addFieldButton = new QPushButton("+ Add Field", fieldsGroup);
    connect(m_addFieldButton, &QPushButton::clicked, this, &PropertyEditor::addField);
    fieldsGroupLayout->addWidget(m_addFieldButton);

    m_mainLayout->addWidget(fieldsGroup);

    // Methods Section
    QGroupBox* methodsGroup = new QGroupBox("Methods", m_contentWidget);
    QVBoxLayout* methodsGroupLayout = new QVBoxLayout(methodsGroup);

    m_methodsContainer = new QWidget(methodsGroup);
    m_methodsLayout = new QVBoxLayout(m_methodsContainer);
    m_methodsLayout->setContentsMargins(0, 0, 0, 0);
    m_methodsLayout->setSpacing(2);

    methodsGroupLayout->addWidget(m_methodsContainer);

    m_addMethodButton = new QPushButton("+ Add Method", methodsGroup);
    connect(m_addMethodButton, &QPushButton::clicked, this, &PropertyEditor::addMethod);
    methodsGroupLayout->addWidget(m_addMethodButton);

    m_mainLayout->addWidget(methodsGroup);

    m_mainLayout->addStretch();

    m_scrollArea->setWidget(m_contentWidget);
    baseLayout->addWidget(m_scrollArea);

    // Connect class-level property changes
    connect(m_classNameEdit, &QLineEdit::textChanged, this, &PropertyEditor::onClassPropertyChanged);
    connect(m_commentEdit, &QTextEdit::textChanged, this, &PropertyEditor::onClassPropertyChanged);
    connect(m_abstractCheckbox, &QCheckBox::checkStateChanged, this, &PropertyEditor::onClassPropertyChanged);
}

void PropertyEditor::setupGroupEditor() {
    QVBoxLayout* baseLayout = qobject_cast<QVBoxLayout*>(this->layout());

    // Name.
    QGroupBox* nameGroup = new QGroupBox("Group Name", this);
    QVBoxLayout* nameLayout = new QVBoxLayout(nameGroup);
    m_groupNameEdit = new QLineEdit(nameGroup);
    m_groupNameEdit->setPlaceholderText("Group name");
    nameLayout->addWidget(m_groupNameEdit);
    baseLayout->addWidget(nameGroup);

    // Description.
    QGroupBox* descGroup = new QGroupBox("Description", this);
    QVBoxLayout* descLayout = new QVBoxLayout(descGroup);
    m_groupDescriptionEdit = new QTextEdit(descGroup);
    m_groupDescriptionEdit->setPlaceholderText("Describe what this group represents...");
    m_groupDescriptionEdit->setMaximumHeight(80);
    descLayout->addWidget(m_groupDescriptionEdit);
    baseLayout->addWidget(descGroup);

    // System boundary checkbox + conditional description.
    m_systemBoundaryCheckbox = new QCheckBox("Represents a system boundary", this);
    baseLayout->addWidget(m_systemBoundaryCheckbox);

    m_boundaryDescContainer = new QGroupBox("System Boundary Details", this);
    QVBoxLayout* boundaryLayout = new QVBoxLayout(m_boundaryDescContainer);
    m_boundaryDescEdit = new QTextEdit(m_boundaryDescContainer);
    m_boundaryDescEdit->setPlaceholderText("Describe the system boundary (what is inside vs outside)...");
    m_boundaryDescEdit->setMaximumHeight(80);
    boundaryLayout->addWidget(m_boundaryDescEdit);
    baseLayout->addWidget(m_boundaryDescContainer);
    m_boundaryDescContainer->setVisible(false);   // shown only when the checkbox is ticked

    baseLayout->addStretch();

    connect(m_groupNameEdit, &QLineEdit::textChanged, this, &PropertyEditor::onGroupPropertyChanged);
    connect(m_groupDescriptionEdit, &QTextEdit::textChanged, this, &PropertyEditor::onGroupPropertyChanged);
    connect(m_boundaryDescEdit, &QTextEdit::textChanged, this, &PropertyEditor::onGroupPropertyChanged);
    connect(m_systemBoundaryCheckbox, &QCheckBox::checkStateChanged, this, &PropertyEditor::onSystemBoundaryToggled);
}

void PropertyEditor::populateFromGroup(GroupComponent* groupComp) {
    m_groupNameEdit->setText(groupComp->name());
    m_groupDescriptionEdit->setPlainText(groupComp->comment());
    m_systemBoundaryCheckbox->setChecked(groupComp->isSystemBoundary());
    m_boundaryDescEdit->setPlainText(groupComp->systemBoundaryDescription());
    m_boundaryDescContainer->setVisible(groupComp->isSystemBoundary());
}

void PropertyEditor::applyToGroup() {
    if (m_updating) {
        return;
    }
    if (m_selectedComponents.size() != 1 || !m_isGroupMode) {
        return;
    }
    GroupComponent* groupComp = dynamic_cast<GroupComponent*>(m_selectedComponents.first());
    if (!groupComp) {
        return;
    }
    if (!m_groupNameEdit || !m_groupDescriptionEdit || !m_systemBoundaryCheckbox || !m_boundaryDescEdit) {
        return;
    }

    groupComp->setName(m_groupNameEdit->text());
    groupComp->setComment(m_groupDescriptionEdit->toPlainText());
    groupComp->setSystemBoundary(m_systemBoundaryCheckbox->isChecked());
    groupComp->setSystemBoundaryDescription(m_boundaryDescEdit->toPlainText());
}

void PropertyEditor::onGroupPropertyChanged() {
    applyToGroup();
}

void PropertyEditor::onSystemBoundaryToggled() {
    if (m_boundaryDescContainer && m_systemBoundaryCheckbox) {
        m_boundaryDescContainer->setVisible(m_systemBoundaryCheckbox->isChecked());
    }
    applyToGroup();
}

// ============================================================================
// Text-style editor (Style Guide "Typography" column)
// ============================================================================

void PropertyEditor::updateColorButton(QPushButton* button, const QString& hex) {
    if (!button) {
        return;
    }
    QColor c(hex);
    if (!c.isValid()) {
        c = QColor(Qt::white);
    }
    // Choose a readable border/text against the fill.
    const QString fg = ColorSwatchComponent::contrastingTextColor(c).name();
    button->setStyleSheet(QString("background-color: %1; color: %2; border: 1px solid #888; padding: 4px;")
                              .arg(c.name(), fg));
    button->setText("Pick colour…");
}

void PropertyEditor::setupTextStyleEditor() {
    QVBoxLayout* baseLayout = qobject_cast<QVBoxLayout*>(this->layout());

    m_scrollArea = new QScrollArea(this);
    m_scrollArea->setWidgetResizable(true);
    m_scrollArea->setFrameShape(QFrame::NoFrame);
    m_contentWidget = new QWidget();
    m_mainLayout = new QVBoxLayout(m_contentWidget);

    // Name + content + font/size.
    QGroupBox* textGroup = new QGroupBox("Text Style", m_contentWidget);
    QFormLayout* form = new QFormLayout(textGroup);

    m_textStyleNameEdit = new QLineEdit(textGroup);
    m_textStyleNameEdit->setPlaceholderText("Style name (e.g. Heading 1)");
    form->addRow("Name", m_textStyleNameEdit);

    m_textStyleContentEdit = new QLineEdit(textGroup);
    m_textStyleContentEdit->setPlaceholderText("Sample text");
    form->addRow("Content", m_textStyleContentEdit);

    m_textStyleFontCombo = new FontSelector(textGroup);
    form->addRow("Font", m_textStyleFontCombo);

    m_textStyleStyleCombo = new QComboBox(textGroup);
    m_textStyleStyleCombo->setObjectName("textStyleStyleCombo");
    form->addRow("Style", m_textStyleStyleCombo);

    m_textStyleSizeSpin = new QSpinBox(textGroup);
    m_textStyleSizeSpin->setRange(1, 400);
    m_textStyleSizeSpin->setSuffix(" pt");
    form->addRow("Size", m_textStyleSizeSpin);

    m_mainLayout->addWidget(textGroup);

    // Colour section: picker button + hex + pick-from-palette.
    QGroupBox* colorGroup = new QGroupBox("Colour", m_contentWidget);
    QVBoxLayout* colorLayout = new QVBoxLayout(colorGroup);

    m_textColorButton = new QPushButton(colorGroup);
    colorLayout->addWidget(m_textColorButton);

    QHBoxLayout* hexRow = new QHBoxLayout();
    hexRow->addWidget(new QLabel("Hex", colorGroup));
    m_textColorHexEdit = new QLineEdit(colorGroup);
    m_textColorHexEdit->setObjectName("textColorHexEdit");
    m_textColorHexEdit->setPlaceholderText("#rrggbb");
    hexRow->addWidget(m_textColorHexEdit);
    colorLayout->addLayout(hexRow);

    m_textColorSwatchCombo = new QComboBox(colorGroup);
    m_textColorSwatchCombo->setObjectName("textColorSwatchCombo");
    // Preview each swatch's colour as a white-bordered square on the right of the row.
    m_textColorSwatchCombo->setItemDelegate(new SwatchSquareDelegate(m_textColorSwatchCombo));
    colorLayout->addWidget(m_textColorSwatchCombo);

    m_mainLayout->addWidget(colorGroup);

    // Exclusive-colour flag.
    m_textExclusiveCheckbox = new QCheckBox("Only use this colour for this text style", m_contentWidget);
    m_mainLayout->addWidget(m_textExclusiveCheckbox);

    m_mainLayout->addStretch();
    m_scrollArea->setWidget(m_contentWidget);
    baseLayout->addWidget(m_scrollArea);

    // Wire changes.
    connect(m_textStyleNameEdit, &QLineEdit::textChanged, this, &PropertyEditor::onTextStylePropertyChanged);
    connect(m_textStyleContentEdit, &QLineEdit::textChanged, this, &PropertyEditor::onTextStylePropertyChanged);
    connect(m_textStyleFontCombo, &FontSelector::currentFontChanged, this, &PropertyEditor::onTextStyleFontChanged);
    connect(m_textStyleStyleCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &PropertyEditor::onTextStylePropertyChanged);
    connect(m_textStyleSizeSpin, QOverload<int>::of(&QSpinBox::valueChanged), this, &PropertyEditor::onTextStylePropertyChanged);
    connect(m_textColorHexEdit, &QLineEdit::textChanged, this, &PropertyEditor::onTextStylePropertyChanged);
    connect(m_textExclusiveCheckbox, &QCheckBox::checkStateChanged, this, &PropertyEditor::onTextStylePropertyChanged);
    connect(m_textColorButton, &QPushButton::clicked, this, &PropertyEditor::onTextStyleColorButtonClicked);
    connect(m_textColorSwatchCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &PropertyEditor::onTextStyleSwatchPicked);
}

void PropertyEditor::populateStyleCombo(const QString& displayBase, const QString& preferFamily,
                                        const QString& preferStyle) {
    if (!m_textStyleStyleCombo) {
        return;
    }
    QSignalBlocker block(m_textStyleStyleCombo);   // don't apply while repopulating
    m_textStyleStyleCombo->clear();

    const QList<FontStyleOption> options = FontSelector::styleOptionsFor(displayBase);

    if (options.size() <= 1) {
        // Only one (or no) variant -> a single "Normal" entry. Keep the concrete
        // (family, style) as data so the rendered font still matches.
        const QString fam = options.isEmpty() ? displayBase : options.first().family;
        const QString st  = options.isEmpty() ? QString()   : options.first().style;
        m_textStyleStyleCombo->addItem("Normal", QVariant(QStringList{fam, st}));
        m_textStyleStyleCombo->setCurrentIndex(0);
        return;
    }

    int select = -1;
    for (int i = 0; i < options.size(); ++i) {
        const FontStyleOption& o = options.at(i);
        m_textStyleStyleCombo->addItem(o.label, QVariant(QStringList{o.family, o.style}));
        if (select < 0 && o.family.compare(preferFamily, Qt::CaseInsensitive) == 0
                       && o.style.compare(preferStyle, Qt::CaseInsensitive) == 0) {
            select = i;
        }
    }
    if (select < 0) select = m_textStyleStyleCombo->findText("Regular");
    if (select < 0) select = 0;
    m_textStyleStyleCombo->setCurrentIndex(select);
}

void PropertyEditor::populateFromTextStyle(TextStyleComponent* tsComp) {
    m_textStyleNameEdit->setText(tsComp->name());
    m_textStyleContentEdit->setText(tsComp->content());
    // The drop-down shows the grouped base; the concrete family/style is selected
    // in the style combo below it.
    const QString base = FontSelector::displayBaseOf(tsComp->fontFamily());
    m_textStyleFontCombo->setCurrentFont(QFont(base));
    populateStyleCombo(base, tsComp->fontFamily(), tsComp->fontStyle());
    m_textStyleSizeSpin->setValue(tsComp->fontSize());
    m_textColorHexEdit->setText(tsComp->backgroundColor().name());
    m_textExclusiveCheckbox->setChecked(tsComp->exclusiveColor());
    updateColorButton(m_textColorButton, tsComp->backgroundColor().name());

    // Populate the "pick from palette" combo with the swatches in the same scene.
    m_textColorSwatchCombo->clear();
    m_textColorSwatchCombo->addItem("Pick from palette…", QString());
    if (tsComp->scene()) {
        const QList<QGraphicsItem*> items = tsComp->scene()->items();
        for (QGraphicsItem* item : items) {
            if (ColorSwatchComponent* sw = dynamic_cast<ColorSwatchComponent*>(item)) {
                m_textColorSwatchCombo->addItem(
                    QString("%1 (%2)").arg(sw->name(), sw->swatchColor().name()),
                    sw->swatchColor().name());
            }
        }
    }
}

void PropertyEditor::applyToTextStyle() {
    if (m_updating || m_selectedComponents.size() != 1 || !m_isTextStyleMode) {
        return;
    }
    TextStyleComponent* tsComp = dynamic_cast<TextStyleComponent*>(m_selectedComponents.first());
    if (!tsComp) {
        return;
    }
    if (!m_textStyleNameEdit || !m_textStyleContentEdit || !m_textStyleFontCombo ||
        !m_textStyleStyleCombo || !m_textStyleSizeSpin || !m_textColorHexEdit ||
        !m_textExclusiveCheckbox) {
        return;
    }

    tsComp->setName(m_textStyleNameEdit->text());
    tsComp->setContent(m_textStyleContentEdit->text());
    // The concrete family + style come from the chosen style option (data is a
    // {family, style} list). Fall back to the drop-down's base if absent.
    const QStringList styleData = m_textStyleStyleCombo->currentData().toStringList();
    QString family = styleData.value(0);
    const QString style = styleData.value(1);
    if (family.isEmpty()) {
        family = m_textStyleFontCombo->currentFont().family();
    }
    tsComp->setFontFamily(family);
    tsComp->setFontStyle(style);
    tsComp->setFontSize(m_textStyleSizeSpin->value());
    QColor c(m_textColorHexEdit->text());
    if (c.isValid()) {
        tsComp->setBackgroundColor(c);
    }
    tsComp->setExclusiveColor(m_textExclusiveCheckbox->isChecked());
}

void PropertyEditor::onTextStylePropertyChanged() {
    if (!m_updating && m_textColorHexEdit && m_textColorButton) {
        updateColorButton(m_textColorButton, m_textColorHexEdit->text());
    }
    applyToTextStyle();
}

void PropertyEditor::onTextStyleFontChanged() {
    if (m_textStyleStyleCombo && m_textStyleFontCombo) {
        // The base font changed -> rebuild the style list for it (defaulting to
        // Regular, since the previous family's variant rarely carries over).
        populateStyleCombo(m_textStyleFontCombo->currentFamily(), QString(), QString());
    }
    onTextStylePropertyChanged();
}

void PropertyEditor::onTextStyleColorButtonClicked() {
    if (!m_textColorHexEdit) {
        return;
    }
    const QString originalHex = m_textColorHexEdit->text();
    QColor initial(originalHex);
    QColorDialog dialog(initial.isValid() ? initial : QColor(Qt::black), this);
    dialog.setWindowTitle("Select Text Colour");
    // Live: every move of the picker writes into the hex edit, which drives apply +
    // button refresh, so the sample text recolours in real time.
    connect(&dialog, &QColorDialog::currentColorChanged, this, [this](const QColor& c) {
        if (c.isValid() && m_textColorHexEdit) {
            m_textColorHexEdit->setText(c.name());
        }
    });
    if (dialog.exec() != QDialog::Accepted && m_textColorHexEdit) {
        m_textColorHexEdit->setText(originalHex);   // cancel reverts the live changes
    }
}

void PropertyEditor::onTextStyleSwatchPicked(int index) {
    if (m_updating || index <= 0 || !m_textColorSwatchCombo || !m_textColorHexEdit) {
        return;
    }
    const QString hex = m_textColorSwatchCombo->itemData(index).toString();
    if (!hex.isEmpty()) {
        m_textColorHexEdit->setText(hex);
    }
}

// ============================================================================
// Colour-swatch editor (Style Guide "Colours" column)
// ============================================================================

void PropertyEditor::setupSwatchEditor() {
    QVBoxLayout* baseLayout = qobject_cast<QVBoxLayout*>(this->layout());

    QGroupBox* colorGroup = new QGroupBox("Swatch Colour", this);
    QVBoxLayout* colorLayout = new QVBoxLayout(colorGroup);

    m_swatchColorButton = new QPushButton(colorGroup);
    colorLayout->addWidget(m_swatchColorButton);

    QHBoxLayout* hexRow = new QHBoxLayout();
    hexRow->addWidget(new QLabel("Hex", colorGroup));
    m_swatchColorHexEdit = new QLineEdit(colorGroup);
    m_swatchColorHexEdit->setObjectName("swatchColorHexEdit");
    m_swatchColorHexEdit->setPlaceholderText("#rrggbb");
    hexRow->addWidget(m_swatchColorHexEdit);
    colorLayout->addLayout(hexRow);

    baseLayout->addWidget(colorGroup);

    QGroupBox* nameGroup = new QGroupBox("Colour Name", this);
    QVBoxLayout* nameLayout = new QVBoxLayout(nameGroup);
    m_swatchNameEdit = new QLineEdit(nameGroup);
    m_swatchNameEdit->setPlaceholderText("Colour name (e.g. Brand Blue)");
    nameLayout->addWidget(m_swatchNameEdit);
    baseLayout->addWidget(nameGroup);

    QGroupBox* descGroup = new QGroupBox("Usage", this);
    QVBoxLayout* descLayout = new QVBoxLayout(descGroup);
    m_swatchDescriptionEdit = new QTextEdit(descGroup);
    m_swatchDescriptionEdit->setPlaceholderText("Where should this colour be used?");
    m_swatchDescriptionEdit->setMaximumHeight(80);
    descLayout->addWidget(m_swatchDescriptionEdit);
    baseLayout->addWidget(descGroup);

    baseLayout->addStretch();

    connect(m_swatchColorHexEdit, &QLineEdit::textChanged, this, &PropertyEditor::onSwatchPropertyChanged);
    connect(m_swatchNameEdit, &QLineEdit::textChanged, this, &PropertyEditor::onSwatchPropertyChanged);
    connect(m_swatchDescriptionEdit, &QTextEdit::textChanged, this, &PropertyEditor::onSwatchPropertyChanged);
    connect(m_swatchColorButton, &QPushButton::clicked, this, &PropertyEditor::onSwatchColorButtonClicked);
}

void PropertyEditor::populateFromSwatch(ColorSwatchComponent* swatchComp) {
    m_swatchColorBaseline = swatchComp->swatchColor();   // baseline for linking text styles
    m_swatchColorHexEdit->setText(swatchComp->swatchColor().name());
    m_swatchNameEdit->setText(swatchComp->name());
    m_swatchDescriptionEdit->setPlainText(swatchComp->comment());
    updateColorButton(m_swatchColorButton, swatchComp->swatchColor().name());
}

void PropertyEditor::applyToSwatch() {
    if (m_updating || m_selectedComponents.size() != 1 || !m_isSwatchMode) {
        return;
    }
    ColorSwatchComponent* swatchComp = dynamic_cast<ColorSwatchComponent*>(m_selectedComponents.first());
    if (!swatchComp || !m_swatchColorHexEdit || !m_swatchNameEdit || !m_swatchDescriptionEdit) {
        return;
    }
    QColor c(m_swatchColorHexEdit->text());
    if (c.isValid()) {
        // Recolour the text styles that were using the swatch's previous colour,
        // then advance the baseline so a continuous drag keeps tracking them.
        if (c != m_swatchColorBaseline) {
            updateLinkedTextStyles(swatchComp->scene(), m_swatchColorBaseline, c);
            m_swatchColorBaseline = c;
        }
        swatchComp->setBackgroundColor(c);
    }
    swatchComp->setName(m_swatchNameEdit->text());
    swatchComp->setComment(m_swatchDescriptionEdit->toPlainText());
}

void PropertyEditor::updateLinkedTextStyles(QGraphicsScene* scene, const QColor& oldColor, const QColor& newColor) {
    if (!scene || !oldColor.isValid() || oldColor == newColor) {
        return;
    }
    const QList<QGraphicsItem*> items = scene->items();
    for (QGraphicsItem* item : items) {
        if (TextStyleComponent* ts = dynamic_cast<TextStyleComponent*>(item)) {
            if (ts->backgroundColor() == oldColor) {
                ts->setBackgroundColor(newColor);
            }
        }
    }
}

void PropertyEditor::onSwatchPropertyChanged() {
    if (!m_updating && m_swatchColorHexEdit && m_swatchColorButton) {
        updateColorButton(m_swatchColorButton, m_swatchColorHexEdit->text());
    }
    applyToSwatch();
}

void PropertyEditor::onSwatchColorButtonClicked() {
    if (!m_swatchColorHexEdit) {
        return;
    }
    const QString originalHex = m_swatchColorHexEdit->text();
    QColor initial(originalHex);
    QColorDialog dialog(initial.isValid() ? initial : QColor(Qt::white), this);
    dialog.setWindowTitle("Select Swatch Colour");
    // Live: every move of the picker writes into the hex edit, which drives apply +
    // recolours the linked text styles in real time.
    connect(&dialog, &QColorDialog::currentColorChanged, this, [this](const QColor& c) {
        if (c.isValid() && m_swatchColorHexEdit) {
            m_swatchColorHexEdit->setText(c.name());
        }
    });
    if (dialog.exec() != QDialog::Accepted && m_swatchColorHexEdit) {
        m_swatchColorHexEdit->setText(originalHex);   // cancel reverts the live changes
    }
}

void PropertyEditor::setupGenericEditor() {
    QVBoxLayout* baseLayout = qobject_cast<QVBoxLayout*>(this->layout());

    m_genericTextEdit = new QTextEdit(this);
    m_genericTextEdit->setPlaceholderText("Edit component properties...");
    baseLayout->addWidget(m_genericTextEdit);

    // Apply changes on text change for generic editor
    connect(m_genericTextEdit, &QTextEdit::textChanged, this, [this]() {
        if (m_updating) {
            return;
        }
        if (m_selectedComponents.size() == 1 && !m_isClassMode) {
            DiagramComponent* comp = m_selectedComponents.first();
            if (m_genericTextEdit) {
                comp->fromText(m_genericTextEdit->toPlainText());
            }
        }
    });
}

void PropertyEditor::populateFromClass(ClassComponent* classComp) {
    m_classNameEdit->setText(classComp->name());
    m_commentEdit->setPlainText(classComp->comment());
    m_abstractCheckbox->setChecked(classComp->isAbstract());

    // Clear existing field editors
    qDeleteAll(m_fieldEditors);
    m_fieldEditors.clear();

    // Add field editors
    for (const ClassField& field : classComp->fields()) {
        FieldEditor* editor = new FieldEditor(m_fieldsContainer);
        editor->setVisibility(field.visibility);
        editor->setName(field.name);
        editor->setType(field.type);
        editor->setComment(field.comment);
        connect(editor, &FieldEditor::deleteRequested, this, &PropertyEditor::onFieldDeleted);
        connect(editor, &FieldEditor::fieldChanged, this, &PropertyEditor::onFieldChanged);
        m_fieldsLayout->addWidget(editor);
        m_fieldEditors.append(editor);
    }

    // Clear existing method editors
    qDeleteAll(m_methodEditors);
    m_methodEditors.clear();

    // Add method editors
    for (const ClassMethod& method : classComp->methods()) {
        MethodEditor* editor = new MethodEditor(m_methodsContainer);
        editor->setVisibility(method.visibility);
        editor->setName(method.name);
        editor->setParameters(method.parameters);
        editor->setReturnType(method.returnType);
        editor->setComment(method.comment);
        connect(editor, &MethodEditor::deleteRequested, this, &PropertyEditor::onMethodDeleted);
        connect(editor, &MethodEditor::methodChanged, this, &PropertyEditor::onMethodChanged);
        m_methodsLayout->addWidget(editor);
        m_methodEditors.append(editor);
    }
}

void PropertyEditor::applyToClass() {
    // Ignore signals emitted while the editors are being (re)populated.
    if (m_updating) {
        return;
    }
    if (m_selectedComponents.size() != 1 || !m_isClassMode) {
        return;
    }

    ClassComponent* classComp = dynamic_cast<ClassComponent*>(m_selectedComponents.first());
    if (!classComp) {
        return;
    }

    // Safety check: ensure widgets still exist (not deleted during component removal)
    if (!m_classNameEdit || !m_commentEdit || !m_abstractCheckbox) {
        return;
    }

    classComp->setName(m_classNameEdit->text());
    classComp->setComment(m_commentEdit->toPlainText());
    classComp->setAbstract(m_abstractCheckbox->isChecked());

    // Apply fields
    QList<ClassField> fields;
    for (FieldEditor* editor : m_fieldEditors) {
        if (!editor->name().isEmpty()) {
            ClassField field;
            field.visibility = editor->visibility();
            field.name = editor->name();
            field.type = editor->type().isEmpty() ? "unknown" : editor->type();
            field.comment = editor->comment();
            fields.append(field);
        }
    }
    classComp->setFields(fields);

    // Apply methods
    QList<ClassMethod> methods;
    for (MethodEditor* editor : m_methodEditors) {
        if (!editor->name().isEmpty()) {
            ClassMethod method;
            method.visibility = editor->visibility();
            method.name = editor->name();
            method.parameters = editor->parameters();
            method.returnType = editor->returnType().isEmpty() ? "void" : editor->returnType();
            method.comment = editor->comment();
            methods.append(method);
        }
    }
    classComp->setMethods(methods);
}

void PropertyEditor::addField() {
    FieldEditor* editor = new FieldEditor(m_fieldsContainer);
    editor->setVisibility("+");
    editor->setName("newField");
    editor->setType("string");
    connect(editor, &FieldEditor::deleteRequested, this, &PropertyEditor::onFieldDeleted);
    connect(editor, &FieldEditor::fieldChanged, this, &PropertyEditor::onFieldChanged);
    m_fieldsLayout->addWidget(editor);
    m_fieldEditors.append(editor);

    // Apply immediately when adding
    applyToClass();
}

void PropertyEditor::addMethod() {
    MethodEditor* editor = new MethodEditor(m_methodsContainer);
    editor->setVisibility("+");
    editor->setName("newMethod");
    editor->setReturnType("void");
    connect(editor, &MethodEditor::deleteRequested, this, &PropertyEditor::onMethodDeleted);
    connect(editor, &MethodEditor::methodChanged, this, &PropertyEditor::onMethodChanged);
    m_methodsLayout->addWidget(editor);
    m_methodEditors.append(editor);

    // Apply immediately when adding
    applyToClass();
}

void PropertyEditor::onFieldDeleted() {
    FieldEditor* editor = qobject_cast<FieldEditor*>(sender());
    if (editor) {
        m_fieldEditors.removeAll(editor);
        editor->deleteLater();

        // Apply immediately when deleting
        applyToClass();
    }
}

void PropertyEditor::onMethodDeleted() {
    MethodEditor* editor = qobject_cast<MethodEditor*>(sender());
    if (editor) {
        m_methodEditors.removeAll(editor);
        editor->deleteLater();

        // Apply immediately when deleting
        applyToClass();
    }
}

void PropertyEditor::onFieldChanged() {
    applyToClass();
}

void PropertyEditor::onMethodChanged() {
    applyToClass();
}

void PropertyEditor::onClassPropertyChanged() {
    applyToClass();
}

void PropertyEditor::clearLayout(QLayout* layout) {
    if (!layout) return;

    while (QLayoutItem* item = layout->takeAt(0)) {
        if (QWidget* widget = item->widget()) {
            widget->deleteLater();
        }
        if (QLayout* childLayout = item->layout()) {
            clearLayout(childLayout);
        }
        delete item;
    }
}
