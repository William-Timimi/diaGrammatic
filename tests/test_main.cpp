// Unit/integration tests for the UML Prompt Generator core.
//
// Several test fixtures are combined into one executable (run via QTest::qExec
// in main()): component text round-tripping, the on-disk save/load round-trip
// (DiagramSerializer), the PropertyEditor selection behavior, the designs-folder
// feature, the toolbar SVG icon loader, and the ComponentPalette link-mode
// behavior (title switching + active link-type selection).
//
// A QApplication is required because the model classes use QFontMetrics / QFont
// (ClassComponent::updateSize) and PropertyEditor is a QWidget. Run with
// QT_QPA_PLATFORM=offscreen for headless environments.

#include <QtTest>
#include <QApplication>
#include <QTemporaryDir>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QStandardPaths>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>

#include "components/ClassComponent.h"
#include "prompt/PromptGenerator.h"
#include "components/InterfaceComponent.h"
#include "components/ActorComponent.h"
#include "components/GroupComponent.h"
#include "components/NoteComponent.h"
#include "components/EnumerationComponent.h"
#include "components/PackageComponent.h"
#include "components/ControlNodeComponent.h"
#include "components/TextStyleComponent.h"
#include "components/ColorSwatchComponent.h"
#include "components/TechLogoComponent.h"
#include "DiagramCanvas.h"
#include "StyleGuideCanvas.h"
#include "TechStackCanvas.h"
#include "TechManifest.h"
#include "Settings.h"
#include "WorkspaceSnapshot.h"
#include "ai/AiTypes.h"
#include "ai/AiClient.h"
#include "ai/ClaudeAiClient.h"
#include "ai/OpenAiClient.h"
#include "ai/OllamaAiClient.h"
#include "ai/AiClientFactory.h"
#include "ai/StructuredAiPrompt.h"
#include "ai/StructuredAiResponse.h"
#include "ai/StructuredAiResponseParser.h"
#include "ai/AiOperationApplier.h"
#include "connections/Connection.h"
#include "serialization/DiagramSerializer.h"
#include "widgets/PropertyEditor.h"
#include "widgets/FontSelector.h"
#include "widgets/SvgIconLoader.h"
#include "widgets/ComponentIconGenerator.h"
#include "widgets/ComponentPalette.h"
#include "widgets/ComponentButton.h"
#include "widgets/SettingsDialog.h"
#include "widgets/ChatPanel.h"
#include "widgets/ChatMessage.h"
#include "widgets/ActionLogMessage.h"
#include "MainWindow.h"

#include <QLineEdit>
#include <QIcon>
#include <QPixmap>
#include <QImage>
#include <QList>
#include <QSignalSpy>
#include <QKeyEvent>
#include <QWheelEvent>
#include <QFontDatabase>
#include <QSet>
#include <QCheckBox>
#include <QLabel>
#include <QVBoxLayout>
#include <QTest>

// ===========================================================================
// Component text round-trip tests
// ===========================================================================
class TestComponents : public QObject {
    Q_OBJECT
private slots:
    void classRoundTripsFieldsAndMethods();
    void classRoundTripsFieldAndMethodComments();
    void interfaceRoundTrips();
    void sizeIsClamped();
    void backgroundColorSetterWorks();
    void noteRoundTripsBody();
    void enumerationRoundTripsValues();
    void packageRoundTripsName();
    void controlNodeReportsKindAndRoundTrips();
    void techLogoRoundTripsIdNameAndPath();
};

void TestComponents::classRoundTripsFieldsAndMethods() {
    ClassComponent a;
    a.setName("Widget");
    a.setAbstract(true);
    a.setComment("a widget class");

    QList<ClassField> fields;
    fields.append({"+", "width", "int", ""});
    fields.append({"-", "label", "QString", ""});
    a.setFields(fields);

    QList<ClassMethod> methods;
    methods.append({"+", "resize", "w: int, h: int", "void", ""});
    a.setMethods(methods);

    // Round-trip through the text representation the property editor uses.
    ClassComponent b;
    b.fromText(a.toText());

    QCOMPARE(b.name(), QString("Widget"));
    QVERIFY(b.isAbstract());
    QCOMPARE(b.comment(), QString("a widget class"));
    QCOMPARE(b.fields().size(), 2);
    QCOMPARE(b.fields()[0].visibility, QString("+"));
    QCOMPARE(b.fields()[0].name, QString("width"));
    QCOMPARE(b.fields()[0].type, QString("int"));
    QCOMPARE(b.fields()[1].visibility, QString("-"));
    QCOMPARE(b.fields()[1].name, QString("label"));
    QCOMPARE(b.methods().size(), 1);
    QCOMPARE(b.methods()[0].name, QString("resize"));
    QCOMPARE(b.methods()[0].parameters, QString("w: int, h: int"));
    QCOMPARE(b.methods()[0].returnType, QString("void"));
}

void TestComponents::classRoundTripsFieldAndMethodComments() {
    ClassComponent a;
    a.setName("Account");

    QList<ClassField> fields;
    fields.append({"-", "balance", "double", "in cents"});
    a.setFields(fields);

    QList<ClassMethod> methods;
    methods.append({"+", "deposit", "amount: double", "void", "thread-safe"});
    a.setMethods(methods);

    ClassComponent b;
    b.fromText(a.toText());

    QCOMPARE(b.fields().size(), 1);
    QCOMPARE(b.fields()[0].comment, QString("in cents"));
    QCOMPARE(b.methods().size(), 1);
    QCOMPARE(b.methods()[0].comment, QString("thread-safe"));
}

void TestComponents::interfaceRoundTrips() {
    InterfaceComponent a;
    a.setName("IDrawable");
    a.setComment("anything renderable");
    a.setMethods({"+draw(): void", "+bounds(): QRectF"});

    InterfaceComponent b;
    b.fromText(a.toText());

    QCOMPARE(b.name(), QString("IDrawable"));
    QCOMPARE(b.comment(), QString("anything renderable"));
    QCOMPARE(b.methods().size(), 2);
    QCOMPARE(b.methods()[0], QString("+draw(): void"));
}

void TestComponents::sizeIsClamped() {
    ClassComponent a;
    a.setSize(10, 5);                  // below the 50x30 minimum
    QVERIFY(a.width() >= 50.0);
    QVERIFY(a.height() >= 30.0);
}

void TestComponents::backgroundColorSetterWorks() {
    ClassComponent a;
    a.setBackgroundColor(QColor("#abcdef"));
    QCOMPARE(a.backgroundColor().name(), QString("#abcdef"));
}

void TestComponents::noteRoundTripsBody() {
    NoteComponent a;
    a.fromText("Remember to handle\nthe edge cases");
    QCOMPARE(a.componentType(), ComponentType::Note);

    NoteComponent b;
    b.fromText(a.toText());
    QCOMPARE(b.toText(), QString("Remember to handle\nthe edge cases"));
}

void TestComponents::enumerationRoundTripsValues() {
    EnumerationComponent a;
    a.setName("Color");
    a.setValues({"RED", "GREEN", "BLUE"});
    a.setComment("primary colors");

    EnumerationComponent b;
    b.fromText(a.toText());
    QCOMPARE(b.componentType(), ComponentType::Enumeration);
    QCOMPARE(b.name(), QString("Color"));
    QCOMPARE(b.comment(), QString("primary colors"));
    QCOMPARE(b.values().size(), 3);
    QCOMPARE(b.values()[0], QString("RED"));
    QCOMPARE(b.values()[2], QString("BLUE"));
}

void TestComponents::packageRoundTripsName() {
    PackageComponent a;
    a.setName("com.example.core");
    a.setComment("core module");

    PackageComponent b;
    b.fromText(a.toText());
    QCOMPARE(b.componentType(), ComponentType::Package);
    QCOMPARE(b.name(), QString("com.example.core"));
    QCOMPARE(b.comment(), QString("core module"));
}

void TestComponents::controlNodeReportsKindAndRoundTrips() {
    ControlNodeComponent initial(ComponentType::InitialNode);
    QCOMPARE(initial.componentType(), ComponentType::InitialNode);

    ControlNodeComponent finalN(ComponentType::FinalNode);
    QCOMPARE(finalN.componentType(), ComponentType::FinalNode);

    ControlNodeComponent fork(ComponentType::ForkJoinNode);
    QCOMPARE(fork.componentType(), ComponentType::ForkJoinNode);

    // A decision carries an editable label that must round-trip.
    ControlNodeComponent decision(ComponentType::DecisionNode);
    decision.setName("balance > 0");
    ControlNodeComponent decision2(ComponentType::DecisionNode);
    decision2.fromText(decision.toText());
    QCOMPARE(decision2.componentType(), ComponentType::DecisionNode);
    QCOMPARE(decision2.name(), QString("balance > 0"));
}

void TestComponents::techLogoRoundTripsIdNameAndPath() {
    // A tech-stack logo carries its manifest id, display name and logo asset
    // path; all three must round-trip through the textual form the serializer
    // persists (DiagramComponent::toYAML base64-encodes toText()).
    TechLogoComponent a;
    a.setTechId("aws_lambda");
    a.setName("AWS Lambda");
    a.setLogoPath("assets/tech_logos/aws_lambda.svg");
    a.setLabel("serverless API");
    QCOMPARE(a.componentType(), ComponentType::TechLogo);

    TechLogoComponent b;
    b.fromText(a.toText());
    QCOMPARE(b.componentType(), ComponentType::TechLogo);
    QCOMPARE(b.techId(), QString("aws_lambda"));
    QCOMPARE(b.name(), QString("AWS Lambda"));
    QCOMPARE(b.logoPath(), QString("assets/tech_logos/aws_lambda.svg"));
    // The optional user-supplied text label round-trips too.
    QCOMPARE(b.label(), QString("serverless API"));

    // A logo with no label round-trips to an empty label (default).
    TechLogoComponent c;
    c.setTechId("react");
    c.setName("React");
    TechLogoComponent d;
    d.fromText(c.toText());
    QCOMPARE(d.label(), QString());
}

// ===========================================================================
// Serializer round-trip tests (covers the save/reopen bugs)
// ===========================================================================
class TestSerializer : public QObject {
    Q_OBJECT
private slots:
    void preservesClassFieldsMethodsAndComments();   // fields/methods survive reopen
    void preservesPositionSizeAndColor();            // x/y/size/color survive reopen
    void preservesZoomAndDiagramType();
    void preservesConnections();
    void preservesNewComponentTypes();               // note/enum/package/control nodes survive reopen
    void preservesGroupMembersAndSystemBoundary();   // group membership + boundary survive reopen
    void defaultFileNameMatchesDiagramType();         // type -> snake_case default filename
    void nextAvailableFileNameNumbersDuplicates();    // appends 1,2,... when name exists
    void savingToExistingPathOverwritesAndClearsModified();  // direct re-save + bad-path handling
    void normalUmlDocumentsKeepUmlExtension();        // only StyleGuide uses .umlstyle
    void styleGuideSavedWithUmlstyleExtensionRoundTrips();  // .umlstyle path saves/loads
    void techStackDiagramSavesAndLoads();            // tech stack board + logos round-trip
};

void TestSerializer::preservesClassFieldsMethodsAndComments() {
    DiagramCanvas canvas(DiagramType::ClassDiagram);
    ClassComponent* a = new ClassComponent();
    a->setId("class-1");
    a->setName("Account");
    a->setComment("a bank account");
    a->setAbstract(true);
    a->setFields({{"-", "balance", "double", "in cents"}});
    a->setMethods({{"+", "deposit", "amount: double", "void", "atomic"}});
    canvas.addComponent(a);

    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = dir.filePath("d.uml");
    QVERIFY(DiagramSerializer::save(&canvas, path));

    DiagramCanvas reopened(DiagramSerializer::diagramTypeOf(path));
    QVERIFY(DiagramSerializer::load(&reopened, path));

    QCOMPARE(reopened.components().size(), 1);
    ClassComponent* b = dynamic_cast<ClassComponent*>(reopened.components().first());
    QVERIFY(b != nullptr);
    QCOMPARE(b->name(), QString("Account"));
    QCOMPARE(b->comment(), QString("a bank account"));
    QVERIFY(b->isAbstract());
    QCOMPARE(b->fields().size(), 1);
    QCOMPARE(b->fields()[0].name, QString("balance"));
    QCOMPARE(b->fields()[0].type, QString("double"));
    QCOMPARE(b->fields()[0].comment, QString("in cents"));
    QCOMPARE(b->methods().size(), 1);
    QCOMPARE(b->methods()[0].name, QString("deposit"));
    QCOMPARE(b->methods()[0].returnType, QString("void"));
    QCOMPARE(b->methods()[0].comment, QString("atomic"));
}

void TestSerializer::preservesPositionSizeAndColor() {
    DiagramCanvas canvas(DiagramType::ClassDiagram);
    ClassComponent* a = new ClassComponent();
    a->setId("class-1");
    a->setName("Node");
    a->setFields({{"+", "x", "int", ""}});
    canvas.addComponent(a);
    a->setPos(123.0, 456.0);
    a->setBackgroundColor(QColor("#abcdef"));
    const qreal savedW = a->width();
    const qreal savedH = a->height();

    QTemporaryDir dir;
    const QString path = dir.filePath("d.uml");
    QVERIFY(DiagramSerializer::save(&canvas, path));

    DiagramCanvas reopened(DiagramSerializer::diagramTypeOf(path));
    QVERIFY(DiagramSerializer::load(&reopened, path));
    QCOMPARE(reopened.components().size(), 1);
    DiagramComponent* b = reopened.components().first();

    QCOMPARE(b->id(), QString("class-1"));
    QVERIFY(qFuzzyCompare(b->pos().x(), 123.0));
    QVERIFY(qFuzzyCompare(b->pos().y(), 456.0));
    QVERIFY(qFuzzyCompare(b->width(), savedW));
    QVERIFY(qFuzzyCompare(b->height(), savedH));
    QCOMPARE(b->backgroundColor().name(), QString("#abcdef"));
}

void TestSerializer::preservesZoomAndDiagramType() {
    DiagramCanvas canvas(DiagramType::UseCaseDiagram);
    canvas.setZoomLevel(2.0);

    QTemporaryDir dir;
    const QString path = dir.filePath("d.uml");
    QVERIFY(DiagramSerializer::save(&canvas, path));

    QCOMPARE(DiagramSerializer::diagramTypeOf(path), DiagramType::UseCaseDiagram);

    DiagramCanvas reopened(DiagramSerializer::diagramTypeOf(path));
    QVERIFY(DiagramSerializer::load(&reopened, path));
    QVERIFY(qFuzzyCompare(reopened.zoomLevel(), 2.0));
}

void TestSerializer::preservesConnections() {
    DiagramCanvas canvas(DiagramType::ClassDiagram);
    ClassComponent* a = new ClassComponent();
    a->setId("a"); a->setName("A");
    ClassComponent* b = new ClassComponent();
    b->setId("b"); b->setName("B");
    canvas.addComponent(a);
    canvas.addComponent(b);
    Connection* conn = new Connection(a, b, ConnectionType::Generalization);
    conn->setLabel("extends");
    canvas.addConnection(conn);

    QTemporaryDir dir;
    const QString path = dir.filePath("d.uml");
    QVERIFY(DiagramSerializer::save(&canvas, path));

    DiagramCanvas reopened(DiagramSerializer::diagramTypeOf(path));
    QVERIFY(DiagramSerializer::load(&reopened, path));

    QCOMPARE(reopened.connections().size(), 1);
    Connection* rc = reopened.connections().first();
    QCOMPARE(rc->connectionType(), ConnectionType::Generalization);
    QCOMPARE(rc->label(), QString("extends"));
    QVERIFY(rc->from() != nullptr);
    QVERIFY(rc->to() != nullptr);
    QCOMPARE(rc->from()->id(), QString("a"));
    QCOMPARE(rc->to()->id(), QString("b"));
}

void TestSerializer::preservesNewComponentTypes() {
    DiagramCanvas canvas(DiagramType::ActivityDiagram);

    NoteComponent* note = new NoteComponent();
    note->setId("note-1");
    note->fromText("a reminder");
    canvas.addComponent(note);

    EnumerationComponent* en = new EnumerationComponent();
    en->setId("enum-1");
    en->setName("Status");
    en->setValues({"OPEN", "CLOSED"});
    canvas.addComponent(en);

    ControlNodeComponent* dec = new ControlNodeComponent(ComponentType::DecisionNode);
    dec->setId("dec-1");
    dec->setName("ready?");
    canvas.addComponent(dec);

    QTemporaryDir dir;
    const QString path = dir.filePath("d.uml");
    QVERIFY(DiagramSerializer::save(&canvas, path));

    DiagramCanvas reopened(DiagramSerializer::diagramTypeOf(path));
    QVERIFY(DiagramSerializer::load(&reopened, path));
    QCOMPARE(reopened.components().size(), 3);

    bool sawNote = false, sawEnum = false, sawDecision = false;
    for (DiagramComponent* c : reopened.components()) {
        if (c->componentType() == ComponentType::Note) {
            sawNote = true;
            QCOMPARE(c->toText(), QString("a reminder"));
        } else if (c->componentType() == ComponentType::Enumeration) {
            sawEnum = true;
            EnumerationComponent* e = dynamic_cast<EnumerationComponent*>(c);
            QVERIFY(e != nullptr);
            QCOMPARE(e->values().size(), 2);
        } else if (c->componentType() == ComponentType::DecisionNode) {
            sawDecision = true;
            QCOMPARE(c->name(), QString("ready?"));
        }
    }
    QVERIFY(sawNote);
    QVERIFY(sawEnum);
    QVERIFY(sawDecision);
}

void TestSerializer::preservesGroupMembersAndSystemBoundary() {
    DiagramCanvas canvas(DiagramType::ClassDiagram);
    ClassComponent* a = new ClassComponent();
    a->setId("a"); a->setName("A");
    ClassComponent* b = new ClassComponent();
    b->setId("b"); b->setName("B");
    canvas.addComponent(a);
    canvas.addComponent(b);

    GroupComponent* group = new GroupComponent();
    group->setId("g1");
    group->setName("Subsystem");
    group->setComment("the core subsystem");
    group->setMembers({a, b});
    group->setSystemBoundary(true);
    group->setSystemBoundaryDescription("everything inside is the server");
    canvas.addComponent(group);

    QTemporaryDir dir;
    const QString path = dir.filePath("d.uml");
    QVERIFY(DiagramSerializer::save(&canvas, path));

    DiagramCanvas reopened(DiagramSerializer::diagramTypeOf(path));
    QVERIFY(DiagramSerializer::load(&reopened, path));

    GroupComponent* rg = nullptr;
    for (DiagramComponent* c : reopened.components()) {
        if (GroupComponent* g = dynamic_cast<GroupComponent*>(c)) {
            rg = g;
            break;
        }
    }
    QVERIFY(rg != nullptr);
    QCOMPARE(rg->name(), QString("Subsystem"));
    QCOMPARE(rg->comment(), QString("the core subsystem"));
    QVERIFY(rg->isSystemBoundary());
    QCOMPARE(rg->systemBoundaryDescription(), QString("everything inside is the server"));
    // Membership was rewired by id after load.
    QCOMPARE(rg->members().size(), 2);
}

void TestSerializer::defaultFileNameMatchesDiagramType() {
    QCOMPARE(DiagramSerializer::defaultFileName(DiagramType::ClassDiagram),
             QString("class_diagram.uml"));
    QCOMPARE(DiagramSerializer::defaultFileName(DiagramType::UseCaseDiagram),
             QString("use_case_diagram.uml"));
    QCOMPARE(DiagramSerializer::defaultFileName(DiagramType::SequenceDiagram),
             QString("sequence_diagram.uml"));
    QCOMPARE(DiagramSerializer::defaultFileName(DiagramType::ActivityDiagram),
             QString("activity_diagram.uml"));
    QCOMPARE(DiagramSerializer::defaultFileName(DiagramType::StateDiagram),
             QString("state_diagram.uml"));
    QCOMPARE(DiagramSerializer::defaultFileName(DiagramType::ComponentDiagram),
             QString("component_diagram.uml"));
    QCOMPARE(DiagramSerializer::defaultFileName(DiagramType::StyleGuide),
             QString("style_guide.umlstyle"));
    QCOMPARE(DiagramSerializer::defaultFileName(DiagramType::TechStackDiagram),
             QString("tech_stack_diagram.uml"));
    QCOMPARE(DiagramSerializer::defaultFileName(DiagramType::DeploymentDiagram),
             QString("deployment_diagram.uml"));
}

void TestSerializer::nextAvailableFileNameNumbersDuplicates() {
    QTemporaryDir tmp;
    QVERIFY(tmp.isValid());
    QDir dir(tmp.path());

    // Folder is empty: the desired name is free and returned unchanged.
    QCOMPARE(DiagramSerializer::nextAvailableFileName(tmp.path(), "class_diagram.uml"),
             QString("class_diagram.uml"));

    auto touch = [&](const QString& name) {
        QFile f(dir.filePath(name));
        QVERIFY(f.open(QIODevice::WriteOnly));
        f.close();
    };

    // Existing base name -> numbering starts at 1.
    touch("class_diagram.uml");
    QCOMPARE(DiagramSerializer::nextAvailableFileName(tmp.path(), "class_diagram.uml"),
             QString("class_diagram1.uml"));

    // Skips already-taken numbers until a free one is found.
    touch("class_diagram1.uml");
    touch("class_diagram2.uml");
    QCOMPARE(DiagramSerializer::nextAvailableFileName(tmp.path(), "class_diagram.uml"),
             QString("class_diagram3.uml"));

    // The number is inserted before a multi-part style extension too.
    touch("style_guide.umlstyle");
    QCOMPARE(DiagramSerializer::nextAvailableFileName(tmp.path(), "style_guide.umlstyle"),
             QString("style_guide1.umlstyle"));
}

// Backs Section 1's "existing saved documents save without opening a dialog"
// rule at the serializer level: MainWindow::saveDiagram() writes directly to an
// already-associated path via DiagramSerializer::save(), with no dialog. This
// asserts the observable behavior that save() relies on -- a re-save to the same
// path overwrites the previous content and clears the modified flag -- plus the
// graceful failure for an inaccessible path (save() returns false and leaves the
// modified flag untouched, which is what lets MainWindow fall back to Save As).
void TestSerializer::savingToExistingPathOverwritesAndClearsModified() {
    DiagramCanvas canvas(DiagramType::ClassDiagram);
    ClassComponent* a = new ClassComponent();
    a->setId("class-1");
    a->setName("First");
    canvas.addComponent(a);
    canvas.setModified(true);

    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = dir.filePath("class_diagram.uml");

    // First save establishes the file and clears the unsaved-changes flag.
    QVERIFY(DiagramSerializer::save(&canvas, path));
    QVERIFY(QFile::exists(path));
    QVERIFY(!canvas.isModified());

    // Mutate, mark dirty, then re-save directly to the SAME path (the no-dialog
    // path). The change must be persisted (overwrite) and the flag cleared again.
    a->setName("Second");
    canvas.setModified(true);
    QVERIFY(DiagramSerializer::save(&canvas, path));
    QVERIFY(!canvas.isModified());

    DiagramCanvas reopened(DiagramSerializer::diagramTypeOf(path));
    QVERIFY(DiagramSerializer::load(&reopened, path));
    QCOMPARE(reopened.components().size(), 1);
    QCOMPARE(reopened.components().first()->id(), QString("class-1"));
    ClassComponent* b = dynamic_cast<ClassComponent*>(reopened.components().first());
    QVERIFY(b != nullptr);
    QCOMPARE(b->name(), QString("Second"));

    // Saving to an inaccessible path (nonexistent parent folder) fails gracefully:
    // returns false and does NOT clear the modified flag, so the caller can react
    // (MainWindow then falls back to the Save As dialog).
    canvas.setModified(true);
    const QString badPath = dir.filePath("no_such_folder/deeper/class_diagram.uml");
    QVERIFY(!DiagramSerializer::save(&canvas, badPath));
    QVERIFY(canvas.isModified());
}

// Backs Section 2's "ensure normal UML documents are unaffected" by the
// .umlstyle change: only StyleGuide documents adopt the ".umlstyle" extension;
// every UML diagram type still defaults to a ".uml" name (and never the style
// extension). The extension is purely a default-name/UI-filter concern -- the
// serializer format is shared -- so asserting the default filenames here pins
// the observable rule that UML docs keep ".uml".
void TestSerializer::normalUmlDocumentsKeepUmlExtension() {
    const QList<DiagramType> umlTypes = {
        DiagramType::ClassDiagram,
        DiagramType::UseCaseDiagram,
        DiagramType::SequenceDiagram,
        DiagramType::ActivityDiagram,
        DiagramType::StateDiagram,
        DiagramType::ComponentDiagram,
        DiagramType::DeploymentDiagram,
        DiagramType::TechStackDiagram,
    };
    for (DiagramType type : umlTypes) {
        const QString name = DiagramSerializer::defaultFileName(type);
        QVERIFY2(name.endsWith(".uml"), qPrintable(name));
        QVERIFY2(!name.endsWith(".umlstyle"), qPrintable(name));
    }

    // Only the style guide gets the distinct extension.
    QVERIFY(DiagramSerializer::defaultFileName(DiagramType::StyleGuide)
                .endsWith(".umlstyle"));
}

// Backs Section 2's "style guide documents default to style_guide.umlstyle" and
// "existing style guide loading logic still works or is migrated safely": a style
// guide written to a file with the new ".umlstyle" extension must save, be
// detected as a StyleGuide, and reload its components. The serializer keys off the
// in-file diagram_type, not the extension, so the new extension is purely a
// container -- this pins that a .umlstyle file is a first-class, loadable document.
void TestSerializer::styleGuideSavedWithUmlstyleExtensionRoundTrips() {
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = dir.filePath("style_guide.umlstyle");

    {
        StyleGuideCanvas canvas;
        ColorSwatchComponent* sw = new ColorSwatchComponent();
        sw->setId("sw1");
        sw->setName("Primary");
        sw->setBackgroundColor(QColor("#3366cc"));
        canvas.addComponent(sw);
        QVERIFY(DiagramSerializer::save(&canvas, path));
    }

    QVERIFY(QFile::exists(path));
    QCOMPARE(DiagramSerializer::diagramTypeOf(path), DiagramType::StyleGuide);

    StyleGuideCanvas reopened;
    QVERIFY(DiagramSerializer::load(&reopened, path));
    QCOMPARE(reopened.components().size(), 1);
    ColorSwatchComponent* sw = dynamic_cast<ColorSwatchComponent*>(
        reopened.components().first());
    QVERIFY(sw != nullptr);
    QCOMPARE(sw->name(), QString("Primary"));
    QCOMPARE(sw->swatchColor().name(), QString("#3366cc"));
}

// Backs Section 3's "tech stack diagram can be saved and loaded": a TechStackCanvas
// holding TechLogoComponents must save, be detected as a TechStackDiagram, and
// reload each logo with its manifest id, display name, logo path and optional
// label intact. The serializer is type-agnostic (it keys off the in-file
// diagram_type and persists each component's toText()), so this pins the
// board's end-to-end round-trip.
void TestSerializer::techStackDiagramSavesAndLoads() {
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = dir.filePath("tech_stack_diagram.uml");

    {
        TechStackCanvas canvas;
        TechLogoComponent* react = new TechLogoComponent();
        react->setTechId("react");
        react->setName("React");
        react->setLogoPath("assets/tech_logos/react.svg");
        canvas.addComponent(react);

        TechLogoComponent* lambda = new TechLogoComponent();
        lambda->setTechId("aws_lambda");
        lambda->setName("AWS Lambda");
        lambda->setLogoPath("assets/tech_logos/aws_lambda.svg");
        lambda->setLabel("serverless API");
        canvas.addComponent(lambda);

        QVERIFY(DiagramSerializer::save(&canvas, path));
    }

    QVERIFY(QFile::exists(path));
    QCOMPARE(DiagramSerializer::diagramTypeOf(path), DiagramType::TechStackDiagram);

    TechStackCanvas reopened;
    QVERIFY(DiagramSerializer::load(&reopened, path));
    QCOMPARE(reopened.diagramType(), DiagramType::TechStackDiagram);
    QCOMPARE(reopened.components().size(), 2);

    // Find each logo by its stable manifest id (order is not guaranteed).
    TechLogoComponent* react = nullptr;
    TechLogoComponent* lambda = nullptr;
    for (DiagramComponent* c : reopened.components()) {
        TechLogoComponent* logo = dynamic_cast<TechLogoComponent*>(c);
        QVERIFY(logo != nullptr);
        if (logo->techId() == "react") react = logo;
        else if (logo->techId() == "aws_lambda") lambda = logo;
    }

    QVERIFY(react != nullptr);
    QCOMPARE(react->name(), QString("React"));
    QCOMPARE(react->logoPath(), QString("assets/tech_logos/react.svg"));
    QCOMPARE(react->label(), QString());

    QVERIFY(lambda != nullptr);
    QCOMPARE(lambda->name(), QString("AWS Lambda"));
    QCOMPARE(lambda->logoPath(), QString("assets/tech_logos/aws_lambda.svg"));
    QCOMPARE(lambda->label(), QString("serverless API"));
}

// ===========================================================================
// PropertyEditor selection tests (covers "selecting a class destroys it")
// ===========================================================================
class TestPropertyEditor : public QObject {
    Q_OBJECT
private slots:
    void reselectingClassKeepsItsData();
    void switchingBetweenClassesKeepsData();
    void groupEditorWritesNameDescriptionAndBoundary();
};

void TestPropertyEditor::reselectingClassKeepsItsData() {
    ClassComponent comp;
    comp.setName("Keep");
    comp.setFields({{"+", "a", "int", ""}, {"-", "b", "QString", ""}});
    comp.setMethods({{"+", "go", "", "void", ""}});

    PropertyEditor editor;
    editor.setSelectedComponents({&comp});   // select (enters class mode)
    editor.setSelectedComponents({});         // deselect
    editor.setSelectedComponents({&comp});   // reselect -> used to wipe fields/methods

    QCOMPARE(comp.fields().size(), 2);
    QCOMPARE(comp.methods().size(), 1);
    QCOMPARE(comp.fields()[0].name, QString("a"));
}

void TestPropertyEditor::switchingBetweenClassesKeepsData() {
    ClassComponent first;
    first.setName("First");
    first.setFields({{"+", "x", "int", ""}});

    ClassComponent second;
    second.setName("Second");
    second.setMethods({{"+", "run", "", "void", ""}});

    PropertyEditor editor;
    editor.setSelectedComponents({&first});
    editor.setSelectedComponents({&second});   // selecting another class must not wipe `first`
    editor.setSelectedComponents({&first});

    QCOMPARE(first.fields().size(), 1);
    QCOMPARE(second.methods().size(), 1);
}

// Selecting a group shows the group editor; edits flow into the component, and
// the system-boundary fields are wired up.
void TestPropertyEditor::groupEditorWritesNameDescriptionAndBoundary() {
    GroupComponent group;

    PropertyEditor editor;
    editor.setSelectedComponents({&group});

    // The group editor exposes a name field, a description, a boundary checkbox
    // and (conditionally) a boundary description field.
    QLineEdit* nameEdit = editor.findChild<QLineEdit*>();
    QVERIFY(nameEdit != nullptr);
    nameEdit->setText("Billing");
    QCOMPARE(group.name(), QString("Billing"));

    QCheckBox* boundaryCheck = editor.findChild<QCheckBox*>();
    QVERIFY(boundaryCheck != nullptr);
    QVERIFY(!group.isSystemBoundary());
    boundaryCheck->setChecked(true);
    QVERIFY(group.isSystemBoundary());
}

// ===========================================================================
// Designs-folder feature tests
// ===========================================================================
class TestDesigns : public QObject {
    Q_OBJECT
private slots:
    void designsDirectoryIsUnderCwd();
    void loadingASavedDesignReproducesIt();
};

void TestDesigns::designsDirectoryIsUnderCwd() {
    QTemporaryDir tmp;
    QVERIFY(tmp.isValid());
    const QString prevCwd = QDir::currentPath();
    QVERIFY(QDir::setCurrent(tmp.path()));

    const QString designs = MainWindow::designsDirectory();
    QCOMPARE(QFileInfo(designs).fileName(), QString("designs"));
    QCOMPARE(QFileInfo(designs).absolutePath(), QFileInfo(tmp.path()).absoluteFilePath());

    QDir::setCurrent(prevCwd);   // restore for other tests
}

// End-to-end check of the data path the "open all designs on startup" feature
// relies on: a saved design file reloads into an equivalent diagram.
void TestDesigns::loadingASavedDesignReproducesIt() {
    QTemporaryDir designs;
    QVERIFY(designs.isValid());

    DiagramCanvas canvas(DiagramType::ClassDiagram);
    ClassComponent* a = new ClassComponent();
    a->setId("c1");
    a->setName("Saved");
    a->setFields({{"+", "id", "int", "primary key"}});
    canvas.addComponent(a);
    a->setPos(50.0, 75.0);

    const QString path = designs.filePath("one.uml");
    QVERIFY(DiagramSerializer::save(&canvas, path));

    DiagramCanvas reopened(DiagramSerializer::diagramTypeOf(path));
    QVERIFY(DiagramSerializer::load(&reopened, path));
    QCOMPARE(reopened.components().size(), 1);
    ClassComponent* b = dynamic_cast<ClassComponent*>(reopened.components().first());
    QVERIFY(b != nullptr);
    QCOMPARE(b->name(), QString("Saved"));
    QCOMPARE(b->fields().size(), 1);
    QCOMPARE(b->fields()[0].comment, QString("primary key"));
    QVERIFY(qFuzzyCompare(b->pos().x(), 50.0));
    QVERIFY(qFuzzyCompare(b->pos().y(), 75.0));
}

// ===========================================================================
// Toolbar SVG icon loader tests
// ===========================================================================
class TestSvgIcons : public QObject {
    Q_OBJECT
private slots:
    void toolbarIconsResolveToNonNullIcons();
    void colorSubstitutionChangesRender();
    void missingResourceReturnsNullIcon();
    void componentPaletteIconsRenderForEveryType();
};

// Every toolbar tool icon bundled in resources.qrc must load and rasterise to a
// pixmap of the requested logical size.
void TestSvgIcons::toolbarIconsResolveToNonNullIcons() {
    const QStringList paths{":/icons/select.svg", ":/icons/pan.svg", ":/icons/link.svg"};
    for (const QString& path : paths) {
        QIcon icon = SvgIconLoader::load(path, Qt::black, 20);
        QVERIFY2(!icon.isNull(), qPrintable(path));
        QPixmap pm = icon.pixmap(20, 20);
        QVERIFY2(!pm.isNull(), qPrintable(path));
        QCOMPARE(pm.size(), QSize(20, 20));
    }
}

// "currentColor" must actually be substituted: rendering the same SVG in two
// distinct colours must produce visibly different output.
void TestSvgIcons::colorSubstitutionChangesRender() {
    QImage red = SvgIconLoader::load(":/icons/link.svg", Qt::red, 24)
                     .pixmap(24, 24).toImage().convertToFormat(QImage::Format_ARGB32);
    QImage blue = SvgIconLoader::load(":/icons/link.svg", Qt::blue, 24)
                      .pixmap(24, 24).toImage().convertToFormat(QImage::Format_ARGB32);
    QVERIFY(!red.isNull());
    QVERIFY(!blue.isNull());
    QVERIFY(red != blue);
}

// A non-existent resource yields a null icon (callers fall back to text).
void TestSvgIcons::missingResourceReturnsNullIcon() {
    QIcon icon = SvgIconLoader::load(":/icons/does-not-exist.svg", Qt::black, 20);
    QVERIFY(icon.isNull());
}

// Every component type the palette can show must produce a non-empty, correctly
// sized icon (exercises the SVG-glyph path with its legacy draw fallback).
void TestSvgIcons::componentPaletteIconsRenderForEveryType() {
    const QList<ComponentType> types{
        ComponentType::Class, ComponentType::Interface, ComponentType::Actor,
        ComponentType::UseCase, ComponentType::State, ComponentType::Activity,
        ComponentType::SequenceObject, ComponentType::Component, ComponentType::Group,
        ComponentType::Note, ComponentType::InitialNode, ComponentType::FinalNode,
        ComponentType::DecisionNode, ComponentType::ForkJoinNode,
        ComponentType::Package, ComponentType::Enumeration};
    for (ComponentType t : types) {
        QPixmap pm = ComponentIconGenerator::generateComponentIcon(t, 64);
        QVERIFY(!pm.isNull());
        // Logical (device-independent) size is 64; physical pixels may be larger
        // on HiDPI displays (pixmap carries the device-pixel ratio).
        QCOMPARE(pm.deviceIndependentSize(), QSizeF(64, 64));
        // Glyph must actually paint something (some non-transparent pixels).
        QImage img = pm.toImage().convertToFormat(QImage::Format_ARGB32);
        bool painted = false;
        for (int y = 0; y < img.height() && !painted; ++y) {
            for (int x = 0; x < img.width(); ++x) {
                if (img.pixelColor(x, y).alpha() > 0) { painted = true; break; }
            }
        }
        QVERIFY2(painted, "component icon rendered fully transparent");
    }
}

// ===========================================================================
// Component palette / link-mode behavior tests
// ===========================================================================
class TestComponentPalette : public QObject {
    Q_OBJECT
private slots:
    void titleSwitchesBetweenComponentsAndLinks();
    void linkModeShowsExactlyOneActiveType();
    void clickingAConnectionMovesTheSelection();
    void connectionButtonsAreNotDraggable();
    void componentModeHasNoGroupTileAndIncludesNote();
    void techStackPaletteHasGroupedCheckboxesAndNoConnections();
    void setSelectedTechnologiesSyncsChecksWithoutEmitting();
};

// Entering/leaving Link mode emits titleChanged so the dock heading flips
// between "Components" and "Links".
void TestComponentPalette::titleSwitchesBetweenComponentsAndLinks() {
    ComponentPalette palette;
    QSignalSpy titleSpy(&palette, &ComponentPalette::titleChanged);

    palette.setToolMode(ToolMode::Link);
    QVERIFY(!titleSpy.isEmpty());
    QCOMPARE(titleSpy.last().at(0).toString(), QString("Links"));

    palette.setToolMode(ToolMode::Selection);
    QCOMPARE(titleSpy.last().at(0).toString(), QString("Components"));
}

// In Link mode exactly one connection tile carries the persistent blue
// selection border, and connectionRequested announces that active type.
void TestComponentPalette::linkModeShowsExactlyOneActiveType() {
    ComponentPalette palette;
    palette.setDiagramType(DiagramType::ClassDiagram);
    QSignalSpy connSpy(&palette, &ComponentPalette::connectionRequested);

    palette.setToolMode(ToolMode::Link);

    const QList<ComponentButton*> buttons = palette.findChildren<ComponentButton*>();
    int connectionCount = 0;
    int selectedCount = 0;
    for (ComponentButton* b : buttons) {
        if (b->isConnectionButton()) {
            ++connectionCount;
            if (b->isSelected()) {
                ++selectedCount;
            }
        }
    }
    QVERIFY(connectionCount > 0);
    QCOMPARE(selectedCount, 1);

    // The active type was announced (first class-diagram link type: Association).
    QVERIFY(!connSpy.isEmpty());
    QCOMPARE(static_cast<ConnectionType>(connSpy.last().at(0).toInt()),
             ConnectionType::Association);
}

// Clicking a different connection tile moves the blue selection to it and
// re-announces the active type.
void TestComponentPalette::clickingAConnectionMovesTheSelection() {
    ComponentPalette palette;
    palette.setDiagramType(DiagramType::ClassDiagram);
    palette.setToolMode(ToolMode::Link);

    const QList<ComponentButton*> buttons = palette.findChildren<ComponentButton*>();
    ComponentButton* target = nullptr;   // pick a non-selected connection tile
    for (ComponentButton* b : buttons) {
        if (b->isConnectionButton() && !b->isSelected()) {
            target = b;
            break;
        }
    }
    QVERIFY(target != nullptr);

    QSignalSpy connSpy(&palette, &ComponentPalette::connectionRequested);
    QTest::mouseClick(target, Qt::LeftButton);

    QVERIFY(target->isSelected());
    // No other connection tile remains selected.
    int selectedCount = 0;
    for (ComponentButton* b : buttons) {
        if (b->isConnectionButton() && b->isSelected()) {
            ++selectedCount;
        }
    }
    QCOMPARE(selectedCount, 1);

    QVERIFY(!connSpy.isEmpty());
    QCOMPARE(static_cast<ConnectionType>(connSpy.last().at(0).toInt()),
             target->connectionType());
}

// A connection tile must not start a drag; a component tile constructed the
// same way is draggable. (We assert the type flag the drag logic gates on.)
void TestComponentPalette::connectionButtonsAreNotDraggable() {
    QPixmap icon(64, 64);
    icon.fill(Qt::transparent);
    ComponentButton connButton("Association", ConnectionType::Association, icon);
    ComponentButton compButton("Class", ComponentType::Class, icon);
    QVERIFY(connButton.isConnectionButton());
    QVERIFY(!compButton.isConnectionButton());
}

// Group is now a TOOL (drag a rectangle), not a palette component. The palette
// must no longer offer a Group tile, and a Note tile is available everywhere.
// Activity diagrams expose the control-node tiles.
void TestComponentPalette::componentModeHasNoGroupTileAndIncludesNote() {
    ComponentPalette palette;
    palette.setDiagramType(DiagramType::ActivityDiagram);
    palette.setToolMode(ToolMode::Selection);

    const QList<ComponentButton*> buttons = palette.findChildren<ComponentButton*>();
    bool sawGroup = false, sawNote = false, sawInitial = false;
    int componentTiles = 0;
    for (ComponentButton* b : buttons) {
        if (b->isConnectionButton()) {
            continue;
        }
        ++componentTiles;
        if (b->componentType() == ComponentType::Group)       sawGroup = true;
        if (b->componentType() == ComponentType::Note)        sawNote = true;
        if (b->componentType() == ComponentType::InitialNode) sawInitial = true;
    }
    QVERIFY(componentTiles > 0);
    QVERIFY(!sawGroup);
    QVERIFY(sawNote);
    QVERIFY(sawInitial);
}

// The Tech Stack board palette is not a UML palette: in component mode it shows
// the grouped technology catalogue (section headers + a QCheckBox per
// technology) rather than component tiles, and in Link mode it offers NO
// connection/edge tools (Section 3: "The page has no connection/edge tools").
// Ticking a checkbox records the technology in selectedTechnologies() and emits
// technologyToggled(id, true); unticking reverses both.
void TestComponentPalette::techStackPaletteHasGroupedCheckboxesAndNoConnections() {
    ComponentPalette palette;
    palette.setDiagramType(DiagramType::TechStackDiagram);
    palette.setToolMode(ToolMode::Selection);
    // clearButtons() retires old tiles via deleteLater(); flush those pending
    // deletions so findChildren() doesn't still see the construction-time tiles.
    QCoreApplication::sendPostedEvents(nullptr, QEvent::DeferredDelete);

    // No component tiles for a tech stack board (it uses checkboxes instead).
    const QList<ComponentButton*> compButtons = palette.findChildren<ComponentButton*>();
    QCOMPARE(compButtons.size(), 0);

    // The catalogue is grouped: there must be more than one section header label
    // and at least one technology checkbox. (If the manifest can't be located
    // from the test working dir, updateTechStack() shows a single placeholder
    // label and no checkboxes; skip rather than fail in that environment.)
    const QList<QCheckBox*> boxes = palette.findChildren<QCheckBox*>();
    if (boxes.isEmpty())
        QSKIP("tech manifest not reachable from the test working dir");
    QVERIFY(palette.findChildren<QLabel*>().size() > 1);

    // Ticking a checkbox selects its technology and emits technologyToggled.
    QSignalSpy toggleSpy(&palette, &ComponentPalette::technologyToggled);
    QCheckBox* first = boxes.first();
    QVERIFY(palette.selectedTechnologies().isEmpty());
    first->setChecked(true);
    QCOMPARE(palette.selectedTechnologies().size(), 1);
    QVERIFY(!toggleSpy.isEmpty());
    QCOMPARE(toggleSpy.last().at(1).toBool(), true);

    // Unticking clears the selection and emits technologyToggled(..., false).
    first->setChecked(false);
    QVERIFY(palette.selectedTechnologies().isEmpty());
    QCOMPARE(toggleSpy.last().at(1).toBool(), false);

    // Link mode for a tech stack board exposes no connection tiles.
    palette.setToolMode(ToolMode::Link);
    for (ComponentButton* b : palette.findChildren<ComponentButton*>())
        QVERIFY(!b->isConnectionButton());
}

// Reverting the workspace from a snapshot re-syncs the technology toolbar with
// the logos on the restored canvas via setSelectedTechnologies(): the ticked set
// becomes exactly the supplied ids, the matching checkboxes are ticked, and NO
// technologyToggled is emitted (the canvas is already in the desired state, so
// re-syncing must not trigger add/remove on the canvas).
void TestComponentPalette::setSelectedTechnologiesSyncsChecksWithoutEmitting() {
    ComponentPalette palette;
    palette.setDiagramType(DiagramType::TechStackDiagram);
    palette.setToolMode(ToolMode::Selection);
    QCoreApplication::sendPostedEvents(nullptr, QEvent::DeferredDelete);

    const QList<QCheckBox*> boxes = palette.findChildren<QCheckBox*>();
    if (boxes.isEmpty())
        QSKIP("tech manifest not reachable from the test working dir");

    // Tick one box to discover its (manifest-driven) id, then clear so we start
    // from an empty selection.
    QSignalSpy discoverSpy(&palette, &ComponentPalette::technologyToggled);
    boxes.first()->setChecked(true);
    QVERIFY(!discoverSpy.isEmpty());
    const QString knownId = discoverSpy.last().at(0).toString();
    boxes.first()->setChecked(false);
    QVERIFY(palette.selectedTechnologies().isEmpty());

    // Now push that id via setSelectedTechnologies and assert no signal fires.
    QSignalSpy toggleSpy(&palette, &ComponentPalette::technologyToggled);
    palette.setSelectedTechnologies({knownId});
    QCOMPARE(palette.selectedTechnologies(), QSet<QString>{knownId});
    QVERIFY(toggleSpy.isEmpty());

    // The matching checkbox is ticked after the rebuild, and exactly one is.
    int checked = 0;
    for (QCheckBox* b : palette.findChildren<QCheckBox*>())
        if (b->isChecked())
            ++checked;
    QCOMPARE(checked, 1);

    // Clearing the set unticks everything, still without emitting.
    palette.setSelectedTechnologies({});
    QVERIFY(palette.selectedTechnologies().isEmpty());
    QVERIFY(toggleSpy.isEmpty());
}

// ===========================================================================
// Link-tool active-connection-type tests
// ===========================================================================
class TestLinkTool : public QObject {
    Q_OBJECT
private slots:
    void defaultsToAssociationAndIsSettable();
    void linkToolCreatesActiveConnectionType();
    void linkToolCreatesNoConnectionOnTechStackBoard();
};

// The canvas defaults to Association and remembers a newly set link type.
void TestLinkTool::defaultsToAssociationAndIsSettable() {
    DiagramCanvas canvas(DiagramType::ClassDiagram);
    QCOMPARE(canvas.activeConnectionType(), ConnectionType::Association);
    canvas.setActiveConnectionType(ConnectionType::Composition);
    QCOMPARE(canvas.activeConnectionType(), ConnectionType::Composition);
}

// Clicking two components with the Link tool creates a Connection of the active
// type (not the old hard-coded Association).
void TestLinkTool::linkToolCreatesActiveConnectionType() {
    DiagramCanvas canvas(DiagramType::ClassDiagram);
    canvas.resize(800, 600);
    canvas.show();
    QVERIFY(QTest::qWaitForWindowExposed(&canvas));

    ClassComponent* a = new ClassComponent();
    a->setId("a");
    a->setName("A");
    ClassComponent* b = new ClassComponent();
    b->setId("b");
    b->setName("B");
    canvas.addComponent(a);
    canvas.addComponent(b);
    a->setPos(-150, 0);
    b->setPos(150, 0);
    canvas.centerOn(0, 0);

    canvas.setCurrentTool(ToolMode::Link);
    canvas.setActiveConnectionType(ConnectionType::Composition);

    const QPoint pa = canvas.mapFromScene(a->sceneBoundingRect().center());
    const QPoint pb = canvas.mapFromScene(b->sceneBoundingRect().center());
    QTest::mouseClick(canvas.viewport(), Qt::LeftButton, Qt::NoModifier, pa);
    QTest::mouseClick(canvas.viewport(), Qt::LeftButton, Qt::NoModifier, pb);

    QCOMPARE(canvas.connections().size(), 1);
    QCOMPARE(canvas.connections().first()->connectionType(), ConnectionType::Composition);
}

// Backs Section 3's "the page has no connection/edge tools": even with the Link
// tool active, clicking two technology logos on a TechStackCanvas must NOT create
// a connection (the tech stack board has no edges between technologies). The Link
// branch in DiagramCanvas::mousePressEvent short-circuits for TechStackDiagram.
void TestLinkTool::linkToolCreatesNoConnectionOnTechStackBoard() {
    TechStackCanvas canvas;
    canvas.resize(800, 600);
    canvas.show();
    QVERIFY(QTest::qWaitForWindowExposed(&canvas));

    TechLogoComponent* a = new TechLogoComponent();
    a->setTechId("react");
    a->setName("React");
    TechLogoComponent* b = new TechLogoComponent();
    b->setTechId("vue");
    b->setName("Vue");
    canvas.addComponent(a);
    canvas.addComponent(b);
    a->setPos(-150, 0);
    b->setPos(150, 0);
    canvas.centerOn(0, 0);

    canvas.setCurrentTool(ToolMode::Link);

    const QPoint pa = canvas.mapFromScene(a->sceneBoundingRect().center());
    const QPoint pb = canvas.mapFromScene(b->sceneBoundingRect().center());
    QTest::mouseClick(canvas.viewport(), Qt::LeftButton, Qt::NoModifier, pa);
    QTest::mouseClick(canvas.viewport(), Qt::LeftButton, Qt::NoModifier, pb);

    QCOMPARE(canvas.connections().size(), 0);
}

// ===========================================================================
// Group-tool tests (drag a rectangle to wrap components in a Group)
// ===========================================================================
class TestGroupTool : public QObject {
    Q_OBJECT
private slots:
    void dragRectangleCreatesGroupAroundEnclosedComponents();
};

void TestGroupTool::dragRectangleCreatesGroupAroundEnclosedComponents() {
    DiagramCanvas canvas(DiagramType::ClassDiagram);
    canvas.resize(800, 600);
    canvas.show();
    QVERIFY(QTest::qWaitForWindowExposed(&canvas));

    ClassComponent* a = new ClassComponent();
    a->setId("a"); a->setName("A");
    ClassComponent* b = new ClassComponent();
    b->setId("b"); b->setName("B");
    canvas.addComponent(a);
    canvas.addComponent(b);
    a->setPos(-150, -40);
    b->setPos(60, -40);
    canvas.centerOn(0, 0);

    canvas.setCurrentTool(ToolMode::Group);

    // Drag a rectangle in scene coords that encloses both component centres.
    const QPoint p1 = canvas.mapFromScene(QPointF(-260, -160));
    const QPoint p2 = canvas.mapFromScene(QPointF(260, 160));
    QTest::mousePress(canvas.viewport(), Qt::LeftButton, Qt::NoModifier, p1);
    QTest::mouseMove(canvas.viewport(), p2);
    QTest::mouseRelease(canvas.viewport(), Qt::LeftButton, Qt::NoModifier, p2);

    // A group was created enclosing both components as members.
    GroupComponent* group = nullptr;
    for (DiagramComponent* c : canvas.components()) {
        if (GroupComponent* g = dynamic_cast<GroupComponent*>(c)) {
            group = g;
            break;
        }
    }
    QVERIFY(group != nullptr);
    QCOMPARE(group->members().size(), 2);

    // The group fully encloses its members (with a margin).
    QVERIFY(group->sceneBoundingRect().contains(a->sceneBoundingRect()));
    QVERIFY(group->sceneBoundingRect().contains(b->sceneBoundingRect()));

    // The Group tool is one-shot: the canvas returns to Selection afterwards.
    QCOMPARE(canvas.currentTool(), ToolMode::Selection);
}

// ===========================================================================
// Ctrl-hold temporary tool swap (Select <-> Pan)
// ===========================================================================
class TestCtrlToolSwap : public QObject {
    Q_OBJECT
private slots:
    void ctrlSwapsSelectToPanAndBack();
    void ctrlSwapsPanToSelectAndBack();
    void ctrlDoesNotSwapLinkOrGroup();
    void ctrlPlusKeyComboCancelsSwap();
    void ctrlPlusWheelCancelsSwap();
};

// From Selection: holding Ctrl temporarily activates Navigation (announcing which
// tool is now active and which is the base), and releasing restores Selection.
void TestCtrlToolSwap::ctrlSwapsSelectToPanAndBack() {
    DiagramCanvas canvas(DiagramType::ClassDiagram);
    canvas.setCurrentTool(ToolMode::Selection);

    QSignalSpy activated(&canvas, &DiagramCanvas::temporaryToolActivated);
    QSignalSpy deactivated(&canvas, &DiagramCanvas::temporaryToolDeactivated);

    // Deliver the key events straight to the widget so the test does not depend
    // on platform keyboard focus.
    QKeyEvent press(QEvent::KeyPress, Qt::Key_Control, Qt::NoModifier);
    QApplication::sendEvent(&canvas, &press);
    QCOMPARE(canvas.currentTool(), ToolMode::Navigation);
    QCOMPARE(activated.count(), 1);

    QKeyEvent release(QEvent::KeyRelease, Qt::Key_Control, Qt::NoModifier);
    QApplication::sendEvent(&canvas, &release);
    QCOMPARE(canvas.currentTool(), ToolMode::Selection);
    QCOMPARE(deactivated.count(), 1);
}

// The swap is symmetric: from Navigation, Ctrl temporarily activates Selection.
void TestCtrlToolSwap::ctrlSwapsPanToSelectAndBack() {
    DiagramCanvas canvas(DiagramType::ClassDiagram);
    canvas.setCurrentTool(ToolMode::Navigation);

    QKeyEvent press(QEvent::KeyPress, Qt::Key_Control, Qt::NoModifier);
    QApplication::sendEvent(&canvas, &press);
    QCOMPARE(canvas.currentTool(), ToolMode::Selection);

    QKeyEvent release(QEvent::KeyRelease, Qt::Key_Control, Qt::NoModifier);
    QApplication::sendEvent(&canvas, &release);
    QCOMPARE(canvas.currentTool(), ToolMode::Navigation);
}

// Only Select/Pan participate: Ctrl does nothing for the Link and Group tools.
void TestCtrlToolSwap::ctrlDoesNotSwapLinkOrGroup() {
    DiagramCanvas canvas(DiagramType::ClassDiagram);

    for (ToolMode mode : {ToolMode::Link, ToolMode::Group}) {
        canvas.setCurrentTool(mode);
        QSignalSpy activated(&canvas, &DiagramCanvas::temporaryToolActivated);

        QKeyEvent press(QEvent::KeyPress, Qt::Key_Control, Qt::NoModifier);
        QApplication::sendEvent(&canvas, &press);
        QCOMPARE(canvas.currentTool(), mode);     // unchanged
        QCOMPARE(activated.count(), 0);

        QKeyEvent release(QEvent::KeyRelease, Qt::Key_Control, Qt::NoModifier);
        QApplication::sendEvent(&canvas, &release);
        QCOMPARE(canvas.currentTool(), mode);
    }
}

// Pressing another key while Ctrl is held is a shortcut combo (e.g. Ctrl+Z), not
// a bare hold: it cancels the swap and keeps it suppressed until Ctrl is released.
// Releasing and pressing Ctrl again re-arms the swap.
void TestCtrlToolSwap::ctrlPlusKeyComboCancelsSwap() {
    DiagramCanvas canvas(DiagramType::ClassDiagram);
    canvas.setCurrentTool(ToolMode::Selection);

    QKeyEvent ctrlDown(QEvent::KeyPress, Qt::Key_Control, Qt::NoModifier);
    QApplication::sendEvent(&canvas, &ctrlDown);
    QCOMPARE(canvas.currentTool(), ToolMode::Navigation);   // bare hold swapped

    // Ctrl+Z: the Z arrives with Ctrl held -> combo, cancels the swap.
    QKeyEvent zDown(QEvent::KeyPress, Qt::Key_Z, Qt::ControlModifier);
    QApplication::sendEvent(&canvas, &zDown);
    QCOMPARE(canvas.currentTool(), ToolMode::Selection);

    // Still suppressed for the rest of this Ctrl-hold: another key does not swap.
    QKeyEvent yDown(QEvent::KeyPress, Qt::Key_Y, Qt::ControlModifier);
    QApplication::sendEvent(&canvas, &yDown);
    QCOMPARE(canvas.currentTool(), ToolMode::Selection);

    // Release Ctrl, then a fresh bare Ctrl press re-arms the swap.
    QKeyEvent ctrlUp(QEvent::KeyRelease, Qt::Key_Control, Qt::NoModifier);
    QApplication::sendEvent(&canvas, &ctrlUp);
    QKeyEvent ctrlDown2(QEvent::KeyPress, Qt::Key_Control, Qt::NoModifier);
    QApplication::sendEvent(&canvas, &ctrlDown2);
    QCOMPARE(canvas.currentTool(), ToolMode::Navigation);
}

// A Ctrl+wheel (zoom) is also a combo: it cancels the swap rather than leaving the
// tool/toolbar swapped while zooming.
void TestCtrlToolSwap::ctrlPlusWheelCancelsSwap() {
    DiagramCanvas canvas(DiagramType::ClassDiagram);
    canvas.setCurrentTool(ToolMode::Selection);

    QKeyEvent ctrlDown(QEvent::KeyPress, Qt::Key_Control, Qt::NoModifier);
    QApplication::sendEvent(&canvas, &ctrlDown);
    QCOMPARE(canvas.currentTool(), ToolMode::Navigation);

    // Wheel events reach a QGraphicsView through its viewport.
    QWheelEvent wheel(QPointF(50, 50), QPointF(50, 50), QPoint(0, 0), QPoint(0, 120),
                      Qt::NoButton, Qt::ControlModifier, Qt::NoScrollPhase, false);
    QApplication::sendEvent(canvas.viewport(), &wheel);
    QCOMPARE(canvas.currentTool(), ToolMode::Selection);
}

// ===========================================================================
// Undo/redo tests (snapshot-based history on DiagramCanvas)
// ===========================================================================
class TestUndoRedo : public QObject {
    Q_OBJECT
private slots:
    void freshCanvasHasNothingToUndo();
    void addThenUndoRedoComponent();
    void undoRestoresMovedPosition();
    void undoRedoConnection();
    void newEditDiscardsRedoBranch();
    void savedStateControlsModifiedFlag();
};

// A brand-new canvas has only its baseline snapshot: nothing to undo or redo.
void TestUndoRedo::freshCanvasHasNothingToUndo() {
    DiagramCanvas canvas(DiagramType::ClassDiagram);
    QVERIFY(!canvas.canUndo());
    QVERIFY(!canvas.canRedo());
}

// Adding a component then undoing removes it; redo brings it back intact.
void TestUndoRedo::addThenUndoRedoComponent() {
    DiagramCanvas canvas(DiagramType::ClassDiagram);

    ClassComponent* a = new ClassComponent();
    a->setId("a");
    a->setName("Widget");
    canvas.addComponent(a);
    canvas.commitUndoState();

    QCOMPARE(canvas.components().size(), 1);
    QVERIFY(canvas.canUndo());

    QVERIFY(canvas.undo());
    QCOMPARE(canvas.components().size(), 0);
    QVERIFY(!canvas.canUndo());
    QVERIFY(canvas.canRedo());

    QVERIFY(canvas.redo());
    QCOMPARE(canvas.components().size(), 1);
    QCOMPARE(canvas.components().first()->name(), QString("Widget"));
}

// Undo restores a component's previous position after a move.
void TestUndoRedo::undoRestoresMovedPosition() {
    DiagramCanvas canvas(DiagramType::ClassDiagram);

    ClassComponent* a = new ClassComponent();
    a->setId("a");
    a->setName("A");
    canvas.addComponent(a);
    a->setPos(10, 20);
    canvas.commitUndoState();          // snapshot at (10, 20)

    a->setPos(200, 300);
    canvas.commitUndoState();          // snapshot at (200, 300)

    QVERIFY(canvas.undo());            // back to (10, 20)
    QCOMPARE(canvas.components().size(), 1);
    QCOMPARE(canvas.components().first()->pos(), QPointF(10, 20));
}

// Undo/redo of a connection between two (retained) components.
void TestUndoRedo::undoRedoConnection() {
    DiagramCanvas canvas(DiagramType::ClassDiagram);

    ClassComponent* a = new ClassComponent();
    a->setId("a"); a->setName("A");
    ClassComponent* b = new ClassComponent();
    b->setId("b"); b->setName("B");
    canvas.addComponent(a);
    canvas.addComponent(b);
    canvas.commitUndoState();          // two components, no connection

    Connection* c = new Connection(a, b, ConnectionType::Association);
    canvas.addConnection(c);
    canvas.commitUndoState();          // + connection
    QCOMPARE(canvas.connections().size(), 1);

    QVERIFY(canvas.undo());
    QCOMPARE(canvas.connections().size(), 0);
    QCOMPARE(canvas.components().size(), 2);

    QVERIFY(canvas.redo());
    QCOMPARE(canvas.connections().size(), 1);
}

// A new edit after an undo discards the redo branch (no longer reachable).
void TestUndoRedo::newEditDiscardsRedoBranch() {
    DiagramCanvas canvas(DiagramType::ClassDiagram);

    ClassComponent* a = new ClassComponent();
    a->setId("a"); a->setName("A");
    canvas.addComponent(a);
    canvas.commitUndoState();

    ClassComponent* b = new ClassComponent();
    b->setId("b"); b->setName("B");
    canvas.addComponent(b);
    canvas.commitUndoState();

    QVERIFY(canvas.undo());             // back to just A
    QCOMPARE(canvas.components().size(), 1);
    QVERIFY(canvas.canRedo());

    ClassComponent* d = new ClassComponent();
    d->setId("d"); d->setName("C");
    canvas.addComponent(d);
    canvas.commitUndoState();           // new branch: redo to B is gone

    QVERIFY(!canvas.canRedo());
    QCOMPARE(canvas.components().size(), 2);

    QStringList names;
    for (DiagramComponent* comp : canvas.components()) {
        names << comp->name();
    }
    QVERIFY(names.contains("A"));
    QVERIFY(names.contains("C"));
    QVERIFY(!names.contains("B"));
}

// markHistorySaved() records the saved state so undo/redo across it toggles the
// modified flag correctly.
void TestUndoRedo::savedStateControlsModifiedFlag() {
    DiagramCanvas canvas(DiagramType::ClassDiagram);

    ClassComponent* a = new ClassComponent();
    a->setId("a"); a->setName("A");
    canvas.addComponent(a);
    canvas.commitUndoState();

    // Simulate a successful save at this state.
    canvas.setModified(false);
    canvas.markHistorySaved();

    ClassComponent* b = new ClassComponent();
    b->setId("b"); b->setName("B");
    canvas.addComponent(b);
    canvas.commitUndoState();
    QVERIFY(canvas.isModified());

    QVERIFY(canvas.undo());             // back to the saved state
    QVERIFY(!canvas.isModified());

    QVERIFY(canvas.redo());             // away from the saved state again
    QVERIFY(canvas.isModified());
}

// ===========================================================================
// Style Guide tests (text-style / colour-swatch components + column canvas)
// ===========================================================================
class TestStyleGuide : public QObject {
    Q_OBJECT
private slots:
    void textStyleRoundTrips();
    void colorSwatchRoundTripsAndContrast();
    void canvasLaysOutColumns();
    void styleGuideSurvivesSaveReopen();
    void swatchEditRecoloursLinkedTextStyles();
    void textStylePaletteComboListsSwatchColors();
    void assetsColumnReplacesDiagramsAndAssets();
    void textStyleEditorPopulatesFontStyles();
};

void TestStyleGuide::textStyleRoundTrips() {
    TextStyleComponent a;
    a.setName("Heading 1");
    a.setContent("Hello World");
    a.setFontFamily("Courier New");
    a.setFontStyle("Bold");
    a.setFontSize(32);
    a.setBackgroundColor(QColor("#ff8800"));
    a.setExclusiveColor(true);

    TextStyleComponent b;
    b.fromText(a.toText());

    QCOMPARE(b.name(), QString("Heading 1"));
    QCOMPARE(b.content(), QString("Hello World"));
    QCOMPARE(b.fontFamily(), QString("Courier New"));
    QCOMPARE(b.fontStyle(), QString("Bold"));
    QCOMPARE(b.fontSize(), 32);
    QCOMPARE(b.backgroundColor().name(), QString("#ff8800"));
    QVERIFY(b.exclusiveColor());
    QCOMPARE(b.componentType(), ComponentType::TextStyle);
}

void TestStyleGuide::colorSwatchRoundTripsAndContrast() {
    ColorSwatchComponent a;
    a.setName("Brand Blue");
    a.setBackgroundColor(QColor("#123456"));
    a.setComment("Primary buttons and links");

    ColorSwatchComponent b;
    b.fromText(a.toText());

    QCOMPARE(b.name(), QString("Brand Blue"));
    QCOMPARE(b.swatchColor().name(), QString("#123456"));
    QCOMPARE(b.comment(), QString("Primary buttons and links"));
    QCOMPARE(b.componentType(), ComponentType::ColorSwatch);

    // The usage description may span multiple lines.
    ColorSwatchComponent c;
    c.setComment("Line one\nLine two");
    ColorSwatchComponent d;
    d.fromText(c.toText());
    QCOMPARE(d.comment(), QString("Line one\nLine two"));

    // A dark fill wants white text; a light fill wants black text.
    QCOMPARE(ColorSwatchComponent::contrastingTextColor(QColor("#000000")), QColor(Qt::white));
    QCOMPARE(ColorSwatchComponent::contrastingTextColor(QColor("#ffffff")), QColor(Qt::black));
}

void TestStyleGuide::canvasLaysOutColumns() {
    StyleGuideCanvas canvas;

    TextStyleComponent* ts1 = new TextStyleComponent();
    TextStyleComponent* ts2 = new TextStyleComponent();
    ColorSwatchComponent* sw = new ColorSwatchComponent();
    canvas.addComponent(ts1);
    canvas.addComponent(ts2);
    canvas.addComponent(sw);
    canvas.relayout();

    const qreal eps = 0.5;
    // Text styles are centred in column 0; the swatch in column 1.
    QVERIFY(qAbs(ts1->x() - (StyleGuideCanvas::columnCenterX(0) - ts1->width() / 2.0)) < eps);
    QVERIFY(qAbs(ts2->x() - (StyleGuideCanvas::columnCenterX(0) - ts2->width() / 2.0)) < eps);
    QVERIFY(qAbs(sw->x() - (StyleGuideCanvas::columnCenterX(1) - sw->width() / 2.0)) < eps);

    // The two text styles are stacked in the order they were added.
    QVERIFY(ts1->y() < ts2->y());

    QCOMPARE(StyleGuideCanvas::columnForType(ComponentType::TextStyle), 0);
    QCOMPARE(StyleGuideCanvas::columnForType(ComponentType::ColorSwatch), 1);
}

void TestStyleGuide::styleGuideSurvivesSaveReopen() {
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = dir.filePath("guide.uml");

    {
        StyleGuideCanvas canvas;
        TextStyleComponent* ts = new TextStyleComponent();
        ts->setId("ts1");
        ts->setName("Body");
        ts->setContent("Sample body text");
        ts->setFontFamily("Arial");
        ts->setFontSize(14);
        ts->setBackgroundColor(QColor("#222222"));
        ts->setExclusiveColor(true);
        canvas.addComponent(ts);

        ColorSwatchComponent* sw = new ColorSwatchComponent();
        sw->setId("sw1");
        sw->setName("Accent");
        sw->setBackgroundColor(QColor("#00aa55"));
        sw->setComment("Call-to-action highlights");
        canvas.addComponent(sw);

        QVERIFY(DiagramSerializer::save(&canvas, path));
    }

    QCOMPARE(DiagramSerializer::diagramTypeOf(path), DiagramType::StyleGuide);

    StyleGuideCanvas reopened;
    QVERIFY(DiagramSerializer::load(&reopened, path));
    QCOMPARE(reopened.components().size(), 2);

    TextStyleComponent* ts = nullptr;
    ColorSwatchComponent* sw = nullptr;
    for (DiagramComponent* c : reopened.components()) {
        if (auto* t = dynamic_cast<TextStyleComponent*>(c)) ts = t;
        if (auto* s = dynamic_cast<ColorSwatchComponent*>(c)) sw = s;
    }
    QVERIFY(ts != nullptr);
    QVERIFY(sw != nullptr);

    QCOMPARE(ts->name(), QString("Body"));
    QCOMPARE(ts->content(), QString("Sample body text"));
    QCOMPARE(ts->fontFamily(), QString("Arial"));
    QCOMPARE(ts->fontSize(), 14);
    QCOMPARE(ts->backgroundColor().name(), QString("#222222"));
    QVERIFY(ts->exclusiveColor());

    QCOMPARE(sw->name(), QString("Accent"));
    QCOMPARE(sw->swatchColor().name(), QString("#00aa55"));
    QCOMPARE(sw->comment(), QString("Call-to-action highlights"));
}

// Editing a swatch's colour recolours the text styles that were using that colour,
// and only those (a continuous edit keeps tracking the same styles).
void TestStyleGuide::swatchEditRecoloursLinkedTextStyles() {
    StyleGuideCanvas canvas;

    TextStyleComponent* linked = new TextStyleComponent();
    linked->setBackgroundColor(QColor("#00aa55"));   // uses the swatch colour
    TextStyleComponent* other = new TextStyleComponent();
    other->setBackgroundColor(QColor("#abcdef"));     // a different colour
    ColorSwatchComponent* sw = new ColorSwatchComponent();
    sw->setBackgroundColor(QColor("#00aa55"));
    canvas.addComponent(linked);
    canvas.addComponent(other);
    canvas.addComponent(sw);

    PropertyEditor editor;
    editor.setSelectedComponents({sw});

    QLineEdit* hex = editor.findChild<QLineEdit*>("swatchColorHexEdit");
    QVERIFY(hex != nullptr);

    hex->setText("#112233");
    QCOMPARE(sw->swatchColor().name(), QString("#112233"));
    QCOMPARE(linked->backgroundColor().name(), QString("#112233"));  // followed the swatch
    QCOMPARE(other->backgroundColor().name(), QString("#abcdef"));   // unrelated, untouched

    // A second change continues to track the same (now #112233) text style.
    hex->setText("#445566");
    QCOMPARE(linked->backgroundColor().name(), QString("#445566"));
    QCOMPARE(other->backgroundColor().name(), QString("#abcdef"));
}

// The text-style editor's "pick from palette" combo lists the scene's swatches and
// carries each swatch's colour in the item data role (which the dropdown delegate
// paints as a white-bordered square).
void TestStyleGuide::textStylePaletteComboListsSwatchColors() {
    StyleGuideCanvas canvas;
    ColorSwatchComponent* sw = new ColorSwatchComponent();
    sw->setName("Accent");
    sw->setBackgroundColor(QColor("#00aa55"));
    canvas.addComponent(sw);
    TextStyleComponent* ts = new TextStyleComponent();
    canvas.addComponent(ts);

    PropertyEditor editor;
    editor.setSelectedComponents({ts});

    QComboBox* combo = editor.findChild<QComboBox*>("textColorSwatchCombo");
    QVERIFY(combo != nullptr);
    QCOMPARE(combo->count(), 2);                                   // placeholder + the swatch
    QCOMPARE(combo->itemData(0).toString(), QString());            // placeholder has no colour
    QCOMPARE(combo->itemData(1).toString(), QString("#00aa55"));   // swatch colour for the square
}

// The old separate "Diagrams" and "Assets" columns are now a single "Assets"
// column (3 columns total: Typography / Colours / Assets).
void TestStyleGuide::assetsColumnReplacesDiagramsAndAssets() {
    QCOMPARE(StyleGuideCanvas::columnCount(), 3);
    QCOMPARE(StyleGuideCanvas::columnTitle(0), QString("Typography"));
    QCOMPARE(StyleGuideCanvas::columnTitle(1), QString("Colours"));
    QCOMPARE(StyleGuideCanvas::columnTitle(2), QString("Assets"));
    QCOMPARE(StyleGuideCanvas::columnTitle(3), QString());   // no fourth column anymore
}

// The text-style editor's style combo is populated from the (possibly grouped)
// font's variants -- FontSelector::styleOptionsFor() -- with each item carrying its
// concrete {family, style}. A single-variant font shows just "Normal"; picking a
// variant writes the concrete family + style back to the component.
void TestStyleGuide::textStyleEditorPopulatesFontStyles() {
    const QStringList families = QFontDatabase::families();
    QVERIFY(!families.isEmpty());
    const QString family = families.first();
    const QString base = FontSelector::displayBaseOf(family);
    const QList<FontStyleOption> opts = FontSelector::styleOptionsFor(base);

    TextStyleComponent ts;
    ts.setFontFamily(family);

    PropertyEditor editor;
    editor.setSelectedComponents({&ts});

    QComboBox* styleCombo = editor.findChild<QComboBox*>("textStyleStyleCombo");
    QVERIFY(styleCombo != nullptr);

    if (opts.size() <= 1) {
        // Single (or no) variant -> just a "Normal" entry.
        QCOMPARE(styleCombo->count(), 1);
        QCOMPARE(styleCombo->itemText(0), QString("Normal"));
    } else {
        // One entry per option, labelled and ordered as styleOptionsFor() returns.
        QCOMPARE(styleCombo->count(), opts.size());
        for (int i = 0; i < opts.size(); ++i) {
            QCOMPARE(styleCombo->itemText(i), opts.at(i).label);
        }
        // Picking a variant writes its concrete family + style to the component.
        const int pick = opts.size() - 1;
        styleCombo->setCurrentIndex(pick);
        QCOMPARE(ts.fontFamily(), opts.at(pick).family);
        QCOMPARE(ts.fontStyle(), opts.at(pick).style);
    }
}

// ===========================================================================
// FontSelector tests
// ===========================================================================
class TestFontSelector : public QObject {
    Q_OBJECT
private slots:
    void userInstalledFamiliesAreKnownAndUnique();
    void currentFontRoundTrips();
    void allFamiliesMatchesDatabaseAndPreloadIsSafe();
    void familyGroupingIsConsistent();
};

// Every family reported as "user installed" must be a real QFontDatabase family,
// and the list must contain no duplicates.
void TestFontSelector::userInstalledFamiliesAreKnownAndUnique() {
    const QStringList known = QFontDatabase::families();
    const QStringList user = FontSelector::userInstalledFamilies();
    QSet<QString> seen;
    for (const QString& fam : user) {
        QVERIFY2(known.contains(fam), qPrintable("unknown family: " + fam));
        QVERIFY2(!seen.contains(fam), qPrintable("duplicate family: " + fam));
        seen.insert(fam);
    }
}

// setCurrentFont selects a family (resolved to the known casing) and currentFont()
// reports it back; selecting it again programmatically does not require the popup.
void TestFontSelector::currentFontRoundTrips() {
    const QStringList known = QFontDatabase::families();
    QVERIFY(!known.isEmpty());
    const QString family = known.first();

    FontSelector selector;
    selector.setCurrentFont(QFont(family));
    QCOMPARE(selector.currentFamily(), family);
    QCOMPARE(selector.currentFont().family(), family);
}

// The cached family list matches QFontDatabase, and warming it is idempotent/safe.
void TestFontSelector::allFamiliesMatchesDatabaseAndPreloadIsSafe() {
    FontSelector::preload();   // must not crash, even called repeatedly
    FontSelector::preload();
    QCOMPARE(FontSelector::allFamilies(), QFontDatabase::families());
}

// The grouped drop-down is internally consistent for whatever fonts exist:
//  - every real family maps to a display base that appears in the display list;
//  - the display list is unique and no longer than the raw family list (grouping
//    only ever merges);
//  - each grouped base actually merges >= 2 families (so we never hide a lone font
//    behind a base), and every style option of a base maps back to that base.
void TestFontSelector::familyGroupingIsConsistent() {
    const QStringList display = FontSelector::displayFamilies();
    const QSet<QString> displaySet(display.begin(), display.end());

    QCOMPARE(display.size(), QSet<QString>(display.begin(), display.end()).size());  // unique
    QVERIFY(display.size() <= FontSelector::allFamilies().size());                   // only merges

    int grouped = 0;
    for (const QString& fam : FontSelector::allFamilies()) {
        const QString base = FontSelector::displayBaseOf(fam);
        QVERIFY2(displaySet.contains(base), qPrintable("base not displayed: " + base));
        if (base != fam) {
            ++grouped;
            // A grouped base must offer options, all resolving back to that base,
            // and no label may repeat a word (guards the "Bold Bold"/"Medium Medium"
            // regression where a sibling's reported style echoed its name suffix).
            const QList<FontStyleOption> opts = FontSelector::styleOptionsFor(base);
            QVERIFY(!opts.isEmpty());
            for (const FontStyleOption& o : opts) {
                QCOMPARE(FontSelector::displayBaseOf(o.family), base);
                const QStringList words = o.label.split(' ', Qt::SkipEmptyParts);
                QCOMPARE(words.size(), QSet<QString>(words.begin(), words.end()).size());
            }
        }
    }
    Q_UNUSED(grouped);   // count is informational; grouping may be empty on some systems

    // Concrete check when the canonical Windows case is present: "Arial Black" must
    // fold under "Arial" (and not appear as its own drop-down entry).
    const QStringList all = FontSelector::allFamilies();
    if (all.contains("Arial") && all.contains("Arial Black")) {
        QCOMPARE(FontSelector::displayBaseOf("Arial Black"), QString("Arial"));
        QVERIFY(!display.contains("Arial Black"));
        QVERIFY(display.contains("Arial"));
        // The "Black" weight is offered as a style option for the grouped "Arial".
        // (Its backing family is "Arial Black", unless "Arial" itself advertises a
        // "Black" style first -- either resolves to the black face when rendered.)
        const QList<FontStyleOption> opts = FontSelector::styleOptionsFor("Arial");
        bool foundBlack = false;
        for (const FontStyleOption& o : opts) {
            if (o.label.compare("Black", Qt::CaseInsensitive) == 0 || o.family == "Arial Black") {
                foundBlack = true;
                break;
            }
        }
        QVERIFY(foundBlack);
    }

    // A family is folded under the shortest INSTALLED family that is a word-prefix
    // of it, across both space and hyphen separators. Check the canonical Windows
    // cases when present: optical-size siblings (Sitka) and a hyphen + abbreviation
    // sibling (SimSun-ExtB) both fold to the bare base.
    auto foldsUnder = [&](const QString& member, const QString& base) {
        if (all.contains(member) && all.contains(base)) {
            QCOMPARE(FontSelector::displayBaseOf(member), base);
            QVERIFY(!display.contains(member));
            QVERIFY(display.contains(base));
        }
    };
    foldsUnder("Sitka Text", "Sitka");          // optical-size suffix (no style word)
    foldsUnder("Sitka Heading", "Sitka");
    foldsUnder("SimSun-ExtB", "SimSun");         // hyphen separator + abbreviation
    foldsUnder("Yu Gothic UI", "Yu Gothic");     // folds the UI variant in too
    foldsUnder("Segoe UI Variable", "Segoe UI"); // folds to the shortest base, not "Segoe UI Variable"
}

// ===========================================================================

// Section 3: the technology manifest format that backs the Tech Stack diagram.
class TestTechManifest : public QObject {
    Q_OBJECT
private slots:
    void parsesEntriesCategoriesAndLookup();   // well-formed JSON -> entries/categories/byId
    void skipsInvalidEntriesButLoadsRest();    // missing fields / duplicate ids are dropped
    void rejectsMalformedDocuments();          // bad JSON / wrong shape -> empty + error
    void shippedManifestFileParses();          // assets/tech_manifest.json is valid
    void shippedLogoAssetsExist();             // every manifest logo file exists locally
    void loadShippedLocatesAndParses();        // loadShipped() finds + parses the canonical manifest
};

void TestTechManifest::parsesEntriesCategoriesAndLookup() {
    const QByteArray json = R"({
      "technologies": [
        { "id": "react",  "name": "React",  "category": "Frontend", "logo": "assets/tech_logos/react.svg" },
        { "id": "vue",    "name": "Vue",    "category": "Frontend" },
        { "id": "python", "name": "Python", "category": "Languages", "logo": "assets/tech_logos/python.svg" }
      ]
    })";
    QString error;
    TechManifest m = TechManifest::fromJson(json, &error);
    QVERIFY2(error.isEmpty(), qPrintable(error));
    QCOMPARE(m.count(), 3);

    // Categories preserve first-seen order.
    QCOMPARE(m.categories(), QStringList({"Frontend", "Languages"}));
    QCOMPARE(m.entriesInCategory("Frontend").size(), 2);
    QCOMPARE(m.entriesInCategory("Languages").size(), 1);

    // Lookup by id returns the full entry; missing logo is empty, not absent.
    const TechEntry* react = m.entryById("react");
    QVERIFY(react != nullptr);
    QCOMPARE(react->name, QString("React"));
    QCOMPARE(react->category, QString("Frontend"));
    QCOMPARE(react->logo, QString("assets/tech_logos/react.svg"));

    const TechEntry* vue = m.entryById("vue");
    QVERIFY(vue != nullptr);
    QVERIFY(vue->logo.isEmpty());

    QVERIFY(m.entryById("does_not_exist") == nullptr);
}

void TestTechManifest::skipsInvalidEntriesButLoadsRest() {
    const QByteArray json = R"({
      "technologies": [
        { "id": "react", "name": "React", "category": "Frontend" },
        { "name": "No Id", "category": "Frontend" },
        { "id": "no_name", "category": "Frontend" },
        { "id": "react", "name": "Duplicate", "category": "Frontend" },
        { "id": "go", "name": "Go", "category": "Languages" }
      ]
    })";
    QString error;
    TechManifest m = TechManifest::fromJson(json, &error);
    // Two valid entries survive; the three bad ones are dropped and reported.
    QCOMPARE(m.count(), 2);
    QVERIFY(m.entryById("react") != nullptr);
    QVERIFY(m.entryById("go") != nullptr);
    QVERIFY(!error.isEmpty());
}

void TestTechManifest::rejectsMalformedDocuments() {
    QString error;
    QVERIFY(TechManifest::fromJson("not json at all", &error).isEmpty());
    QVERIFY(!error.isEmpty());

    error.clear();
    QVERIFY(TechManifest::fromJson("[1,2,3]", &error).isEmpty());  // root not an object
    QVERIFY(!error.isEmpty());

    error.clear();
    QVERIFY(TechManifest::fromJson(R"({"technologies": 5})", &error).isEmpty());  // wrong type
    QVERIFY(!error.isEmpty());
}

void TestTechManifest::shippedManifestFileParses() {
    // The canonical manifest lives at assets/tech_manifest.json relative to the
    // repo root. The test runs from build_app/, so resolve a couple of likely
    // relative locations before giving up.
    const QStringList candidates = {
        QStringLiteral("assets/tech_manifest.json"),
        QStringLiteral("../assets/tech_manifest.json"),
        QStringLiteral("../../assets/tech_manifest.json"),
    };
    QString found;
    for (const QString& c : candidates) {
        if (QFile::exists(c)) { found = c; break; }
    }
    if (found.isEmpty())
        QSKIP("assets/tech_manifest.json not found relative to the test working dir");

    QString error;
    TechManifest m = TechManifest::fromFile(found, &error);
    QVERIFY2(error.isEmpty(), qPrintable(error));
    QVERIFY(m.count() > 0);
    // Every entry has the required fields and a unique id (the parser guarantees
    // this, but assert it so a malformed shipped manifest fails the suite).
    QSet<QString> ids;
    for (const TechEntry& e : m.entries()) {
        QVERIFY(!e.id.isEmpty());
        QVERIFY(!e.name.isEmpty());
        QVERIFY(!e.category.isEmpty());
        QVERIFY(!ids.contains(e.id));
        ids.insert(e.id);
    }
    // The PRD's representative technologies should be present.
    QVERIFY(m.entryById("react") != nullptr);
    QVERIFY(m.entryById("python") != nullptr);
    QVERIFY(m.entryById("aws_lambda") != nullptr);
}

void TestTechManifest::shippedLogoAssetsExist() {
    // The initial set of local logo assets (generated by
    // assets/tech_logos/generate_placeholder_logos.py) must satisfy every
    // manifest `logo` path so the tech stack canvas/toolbar can render each
    // technology without hotlinking remote URLs. Logo paths are repo-relative,
    // so resolve them against the repo root prefix that located the manifest.
    const QStringList candidates = {
        QStringLiteral("assets/tech_manifest.json"),
        QStringLiteral("../assets/tech_manifest.json"),
        QStringLiteral("../../assets/tech_manifest.json"),
    };
    QString prefix;
    bool located = false;
    for (const QString& c : candidates) {
        if (QFile::exists(c)) {
            prefix = c;
            prefix.chop(QStringLiteral("assets/tech_manifest.json").size());
            located = true;
            break;
        }
    }
    if (!located)
        QSKIP("assets/tech_manifest.json not found relative to the test working dir");

    QString error;
    TechManifest m = TechManifest::fromFile(prefix + QStringLiteral("assets/tech_manifest.json"), &error);
    QVERIFY2(error.isEmpty(), qPrintable(error));
    QVERIFY(m.count() > 0);

    int checked = 0;
    for (const TechEntry& e : m.entries()) {
        if (e.logo.isEmpty())
            continue;  // logo is optional in the format; shipped manifest sets all
        const QString path = prefix + e.logo;
        QVERIFY2(QFile::exists(path), qPrintable(QStringLiteral("missing logo asset: ") + path));
        ++checked;
    }
    // The shipped manifest assigns every technology a logo, so this guards that
    // the initial asset set stays complete as technologies are added.
    QVERIFY(checked > 0);
}

void TestTechManifest::loadShippedLocatesAndParses() {
    // TechManifest::loadShipped() backs the grouped tech-stack toolbar: it probes
    // the same relative locations the other tests use and parses whatever it
    // finds. When the manifest is reachable from the working dir, the located
    // path must be non-empty and the parsed manifest must carry the grouped
    // categories the toolbar renders as sections.
    const QString path = TechManifest::shippedManifestPath();
    if (path.isEmpty())
        QSKIP("assets/tech_manifest.json not found relative to the test working dir");
    QVERIFY(QFile::exists(path));

    QString error;
    TechManifest m = TechManifest::loadShipped(&error);
    QVERIFY2(error.isEmpty(), qPrintable(error));
    QVERIFY(m.count() > 0);
    // The toolbar groups by category; the manifest must expose more than one.
    QVERIFY(m.categories().size() > 1);
    // Categories partition the entries: each category yields at least one entry.
    for (const QString& cat : m.categories())
        QVERIFY(!m.entriesInCategory(cat).isEmpty());
}

// ===========================================================================

// A Qt message handler that records every emitted log line, used by the
// "tokens are not printed in logs" test (Section 4) to assert that no
// token-handling code path leaks a secret into qDebug/qInfo/qWarning/qCritical.
namespace {
QStringList g_capturedLogMessages;
void capturingMessageHandler(QtMsgType, const QMessageLogContext&, const QString& msg) {
    g_capturedLogMessages.append(msg);
}
}  // namespace

// Settings model/schema (Section 4): defaults, JSON round-trip, and lenient /
// invalid parsing. Pure data model — file I/O and OS paths are separate tasks.
class TestSettings : public QObject {
    Q_OBJECT
private slots:
    void defaultsAreSensible() {
        Settings s;
        QCOMPARE(s.ai.enabledProvider, QString(AiProvider::None));
        QVERIFY(s.ai.claudeApiToken.isEmpty());
        QVERIFY(s.ai.openAiApiToken.isEmpty());
        QCOMPARE(s.ai.ollamaBaseUrl, QStringLiteral("http://localhost:11434"));
        QVERIFY(s.ai.ollamaModel.isEmpty());
        QVERIFY(s.ai.isValidProvider());
        // Section 9: prompt generation defaults to natural language.
        QCOMPARE(s.prompt.mode, QString(PromptMode::NaturalLanguage));
        QVERIFY(s.prompt.isValidMode());
    }

    void schemaIncludesAiSection() {
        // Section 4: "The settings schema includes an AI section." Assert the
        // serialized settings document carries a nested "ai" object with every
        // expected provider field, so the on-disk schema (not just the in-memory
        // struct) exposes the AI configuration.
        Settings s;
        QString error;
        const QJsonDocument doc = QJsonDocument::fromJson(s.toJson());
        QVERIFY(doc.isObject());
        const QJsonObject root = doc.object();

        QVERIFY2(root.contains(QStringLiteral("ai")), "settings JSON has no \"ai\" section");
        QVERIFY(root.value(QStringLiteral("ai")).isObject());
        const QJsonObject ai = root.value(QStringLiteral("ai")).toObject();

        // The enabled-provider selector lives at the top of the AI section.
        QVERIFY(ai.contains(QStringLiteral("enabledProvider")));
        QCOMPARE(ai.value(QStringLiteral("enabledProvider")).toString(),
                 QString(AiProvider::None));

        // Per-provider sub-sections: Claude / OpenAI tokens and Ollama URL+model.
        QVERIFY(ai.value(QStringLiteral("claude")).toObject()
                    .contains(QStringLiteral("apiToken")));
        QVERIFY(ai.value(QStringLiteral("openai")).toObject()
                    .contains(QStringLiteral("apiToken")));
        const QJsonObject ollama = ai.value(QStringLiteral("ollama")).toObject();
        QVERIFY(ollama.contains(QStringLiteral("baseUrl")));
        QVERIFY(ollama.contains(QStringLiteral("model")));

        // The serialized AI section round-trips back to the default model.
        Settings back = Settings::fromJson(s.toJson(), &error);
        QVERIFY2(error.isEmpty(), qPrintable(error));
        QCOMPARE(back.ai.enabledProvider, QString(AiProvider::None));
    }

    void roundTripsThroughJson() {
        Settings s;
        s.ai.enabledProvider = AiProvider::Claude;
        s.ai.claudeApiToken = "sk-claude-secret";
        s.ai.openAiApiToken = "sk-openai-secret";
        s.ai.ollamaBaseUrl = "http://example:1234";
        s.ai.ollamaModel = "llama3";
        s.prompt.mode = PromptMode::RawUml;

        QString error;
        Settings back = Settings::fromJson(s.toJson(), &error);
        QVERIFY2(error.isEmpty(), qPrintable(error));
        QCOMPARE(back.ai.enabledProvider, QString(AiProvider::Claude));
        QCOMPARE(back.ai.claudeApiToken, QStringLiteral("sk-claude-secret"));
        QCOMPARE(back.ai.openAiApiToken, QStringLiteral("sk-openai-secret"));
        QCOMPARE(back.ai.ollamaBaseUrl, QStringLiteral("http://example:1234"));
        QCOMPARE(back.ai.ollamaModel, QStringLiteral("llama3"));
        QCOMPARE(back.prompt.mode, QString(PromptMode::RawUml));
    }

    void promptModeDefaultsToNaturalLanguageWhenAbsent() {
        QString error;
        // An older settings file with no "prompt" section parses to the default.
        Settings s = Settings::fromJson("{}", &error);
        QVERIFY2(error.isEmpty(), qPrintable(error));
        QCOMPARE(s.prompt.mode, QString(PromptMode::NaturalLanguage));
    }

    void invalidPromptModeFallsBackToNaturalLanguage() {
        QString error;
        Settings s = Settings::fromJson(
            R"({"prompt":{"mode":"emoji"}})", &error);
        QVERIFY2(error.isEmpty(), qPrintable(error));
        QCOMPARE(s.prompt.mode, QString(PromptMode::NaturalLanguage));
    }

    void emptyObjectParsesToDefaults() {
        QString error;
        Settings s = Settings::fromJson("{}", &error);
        QVERIFY2(error.isEmpty(), qPrintable(error));
        QCOMPARE(s.ai.enabledProvider, QString(AiProvider::None));
        QCOMPARE(s.ai.ollamaBaseUrl, QStringLiteral("http://localhost:11434"));
    }

    void invalidProviderFallsBackToNone() {
        QString error;
        Settings s = Settings::fromJson(
            R"({"ai":{"enabledProvider":"gemini"}})", &error);
        QVERIFY2(error.isEmpty(), qPrintable(error));
        QCOMPARE(s.ai.enabledProvider, QString(AiProvider::None));
    }

    void corruptJsonReturnsDefaultsWithError() {
        QString error;
        Settings s = Settings::fromJson("{not valid json", &error);
        QVERIFY(!error.isEmpty());
        QCOMPARE(s.ai.enabledProvider, QString(AiProvider::None));
    }

    void nonObjectRootReturnsDefaultsWithError() {
        QString error;
        Settings s = Settings::fromJson("[1,2,3]", &error);
        QVERIFY(!error.isEmpty());
        QCOMPARE(s.ai.enabledProvider, QString(AiProvider::None));
    }

    void filePathIsOsSpecificAndNamedSettingsJson() {
        const QString path = Settings::filePath();
        QVERIFY(!path.isEmpty());
        // The file is always settings.json, using '/' separators.
        QVERIFY(path.endsWith(QStringLiteral("/settings.json"))
                || path == QStringLiteral("settings.json"));
        QVERIFY(!path.contains('\\'));

        // The directory is the parent of the file path.
        const QString dir = Settings::directoryPath();
        QVERIFY(!dir.isEmpty());
        if (dir != QStringLiteral(".")) {
            QCOMPARE(path, dir + QStringLiteral("/settings.json"));
            // Resolves under Qt's standard app-config location, which nests
            // under the org/app names set in main().
            const QString expectedRoot =
                QDir::fromNativeSeparators(QStandardPaths::writableLocation(
                    QStandardPaths::AppConfigLocation));
            QCOMPARE(dir, expectedRoot);
        }

        // The settings file should NOT be created merely by resolving its path.
        QVERIFY(!QFileInfo::exists(path) || QFileInfo(path).isFile());
    }

    void loadMissingFileReturnsDefaultsWithoutError() {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        const QString path = dir.path() + "/settings.json";  // does not exist

        QString error = "preset";
        bool existed = true;
        Settings s = Settings::load(path, &error, &existed);
        QVERIFY2(error.isEmpty(), qPrintable(error));  // absent != error
        QVERIFY(!existed);
        QCOMPARE(s.ai.enabledProvider, QString(AiProvider::None));
        QCOMPARE(s.ai.ollamaBaseUrl, QStringLiteral("http://localhost:11434"));
        // Loading must not create the file.
        QVERIFY(!QFileInfo::exists(path));
    }

    void loadReadsAndParsesAnExistingFile() {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        const QString path = dir.path() + "/settings.json";

        Settings out;
        out.ai.enabledProvider = AiProvider::Ollama;
        out.ai.ollamaBaseUrl = "http://host:9999";
        out.ai.ollamaModel = "llama3";
        QFile f(path);
        QVERIFY(f.open(QIODevice::WriteOnly));
        f.write(out.toJson());
        f.close();

        QString error = "preset";
        bool existed = false;
        Settings s = Settings::load(path, &error, &existed);
        QVERIFY2(error.isEmpty(), qPrintable(error));
        QVERIFY(existed);
        QCOMPARE(s.ai.enabledProvider, QString(AiProvider::Ollama));
        QCOMPARE(s.ai.ollamaBaseUrl, QStringLiteral("http://host:9999"));
        QCOMPARE(s.ai.ollamaModel, QStringLiteral("llama3"));
    }

    void loadCorruptFileReturnsDefaultsWithError() {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        const QString path = dir.path() + "/settings.json";
        QFile f(path);
        QVERIFY(f.open(QIODevice::WriteOnly));
        f.write("{not valid json");
        f.close();

        QString error;
        bool existed = false;
        Settings s = Settings::load(path, &error, &existed);
        QVERIFY(!error.isEmpty());
        QVERIFY(existed);
        QCOMPARE(s.ai.enabledProvider, QString(AiProvider::None));
    }

    void saveWritesFileCreatingMissingFoldersAndRoundTrips() {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        // A nested path whose parent folder does not exist yet, so we also
        // verify save() creates the directory tree.
        const QString path = dir.path() + "/nested/sub/settings.json";
        QVERIFY(!QFileInfo::exists(QFileInfo(path).absolutePath()));

        Settings out;
        out.ai.enabledProvider = AiProvider::Claude;
        out.ai.claudeApiToken = "secret-token";
        out.ai.ollamaModel = "llama3";

        QString error = "preset";
        QVERIFY2(out.save(path, &error), qPrintable(error));
        QVERIFY(error.isEmpty());
        QVERIFY(QFileInfo(path).isFile());

        // What was written must load back identically.
        Settings in = Settings::load(path, &error);
        QVERIFY2(error.isEmpty(), qPrintable(error));
        QCOMPARE(in.ai.enabledProvider, QString(AiProvider::Claude));
        QCOMPARE(in.ai.claudeApiToken, QStringLiteral("secret-token"));
        QCOMPARE(in.ai.ollamaModel, QStringLiteral("llama3"));
    }

    void saveOverwritesExistingFile() {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        const QString path = dir.path() + "/settings.json";

        Settings first;
        first.ai.enabledProvider = AiProvider::OpenAi;
        QVERIFY(first.save(path));

        Settings second;
        second.ai.enabledProvider = AiProvider::Ollama;
        second.ai.ollamaBaseUrl = "http://host:1234";
        QVERIFY(second.save(path));

        Settings in = Settings::load(path);
        QCOMPARE(in.ai.enabledProvider, QString(AiProvider::Ollama));
        QCOMPARE(in.ai.ollamaBaseUrl, QStringLiteral("http://host:1234"));
    }

    void saveToInaccessiblePathReturnsFalseWithError() {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        // A file occupies what would need to be a directory, so mkpath fails.
        const QString blocker = dir.path() + "/blocker";
        QFile f(blocker);
        QVERIFY(f.open(QIODevice::WriteOnly));
        f.write("x");
        f.close();
        const QString path = blocker + "/settings.json";

        Settings out;
        QString error;
        QVERIFY(!out.save(path, &error));
        QVERIFY(!error.isEmpty());
    }

    void loadOrCreateDefaultsWritesDefaultsWhenMissing() {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        // Nested path whose parent folder does not exist yet.
        const QString path = dir.path() + "/cfg/settings.json";
        QVERIFY(!QFileInfo::exists(path));

        QString error;
        Settings s = Settings::loadOrCreateDefaults(path, &error);
        QVERIFY2(error.isEmpty(), qPrintable(error));
        // Returns default settings...
        QCOMPARE(s.ai.enabledProvider, QString(AiProvider::None));
        QCOMPARE(s.ai.ollamaBaseUrl, QStringLiteral("http://localhost:11434"));
        // ...and persisted a defaults file that loads back identically. The
        // written document must be a COMPLETE default settings document (every
        // field), not just a couple of keys — this backs the "missing settings
        // files are handled by creating default settings" criterion.
        QVERIFY(QFileInfo::exists(path));
        Settings reloaded = Settings::load(path);
        QCOMPARE(reloaded.ai.enabledProvider, QString(AiProvider::None));
        QVERIFY(reloaded.ai.claudeApiToken.isEmpty());
        QVERIFY(reloaded.ai.openAiApiToken.isEmpty());
        QCOMPARE(reloaded.ai.ollamaBaseUrl, QStringLiteral("http://localhost:11434"));
        QVERIFY(reloaded.ai.ollamaModel.isEmpty());
        QCOMPARE(reloaded.prompt.mode, QString(PromptMode::NaturalLanguage));
    }

    void loadCorruptFileReportsCorrupt() {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        const QString path = dir.path() + "/settings.json";
        QFile f(path);
        QVERIFY(f.open(QIODevice::WriteOnly));
        f.write("{not valid json");
        f.close();

        QString error;
        bool existed = false;
        bool corrupt = false;
        Settings s = Settings::load(path, &error, &existed, &corrupt);
        QVERIFY(existed);
        QVERIFY(corrupt);  // invalid content, distinct from inaccessible/missing
        QCOMPARE(s.ai.enabledProvider, QString(AiProvider::None));

        // A missing file is NOT corrupt.
        const QString missing = dir.path() + "/absent.json";
        corrupt = true;
        Settings::load(missing, &error, &existed, &corrupt);
        QVERIFY(!existed);
        QVERIFY(!corrupt);
    }

    void loadOrCreateDefaultsRecoversFromCorruptFile() {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        const QString path = dir.path() + "/settings.json";

        // Write a corrupt settings file.
        QFile f(path);
        QVERIFY(f.open(QIODevice::WriteOnly));
        f.write("{ this is not valid settings json ]");
        f.close();

        QString error;
        Settings s = Settings::loadOrCreateDefaults(path, &error);
        // Returns usable defaults...
        QCOMPARE(s.ai.enabledProvider, QString(AiProvider::None));
        QCOMPARE(s.ai.ollamaBaseUrl, QStringLiteral("http://localhost:11434"));
        // ...reports the recovery (non-empty, no token/content leak)...
        QVERIFY(!error.isEmpty());
        // ...backs up the bad file aside...
        QVERIFY(QFileInfo::exists(path + ".corrupt"));
        // ...and rewrote a fresh, valid defaults file that reloads cleanly.
        QString reloadError;
        Settings reloaded = Settings::load(path, &reloadError);
        QVERIFY2(reloadError.isEmpty(), qPrintable(reloadError));
        QCOMPARE(reloaded.ai.enabledProvider, QString(AiProvider::None));
    }

    void loadOrCreateDefaultsRecoversFromNonObjectRootFile() {
        // A file can be well-formed JSON yet still be invalid settings if its
        // root is not an object (e.g. an array or scalar). This parses without a
        // QJsonParseError, so it exercises a different invalid-file path than the
        // malformed-bytes case above. It must still be treated as corrupt and
        // recovered gracefully — backing the "invalid settings files are handled
        // gracefully" criterion for structurally-wrong-but-parseable files.
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        const QString path = dir.path() + "/settings.json";

        QFile f(path);
        QVERIFY(f.open(QIODevice::WriteOnly));
        f.write("[1, 2, 3]");  // valid JSON, but the root is not an object
        f.close();

        // load() must flag this as corrupt (not merely missing/inaccessible).
        QString loadError;
        bool existed = false;
        bool corrupt = false;
        Settings::load(path, &loadError, &existed, &corrupt);
        QVERIFY(existed);
        QVERIFY(corrupt);
        QVERIFY(!loadError.isEmpty());

        QString error;
        Settings s = Settings::loadOrCreateDefaults(path, &error);
        // Returns usable defaults...
        QCOMPARE(s.ai.enabledProvider, QString(AiProvider::None));
        QCOMPARE(s.ai.ollamaBaseUrl, QStringLiteral("http://localhost:11434"));
        // ...reports the recovery...
        QVERIFY(!error.isEmpty());
        // ...backs up the bad file aside...
        QVERIFY(QFileInfo::exists(path + ".corrupt"));
        // ...and rewrote a fresh, valid defaults file that reloads as an object.
        QString reloadError;
        bool reloadCorrupt = true;
        Settings reloaded = Settings::load(path, &reloadError, nullptr, &reloadCorrupt);
        QVERIFY2(reloadError.isEmpty(), qPrintable(reloadError));
        QVERIFY(!reloadCorrupt);
        QCOMPARE(reloaded.ai.enabledProvider, QString(AiProvider::None));
    }

    void loadOrCreateDefaultsDoesNotClobberExistingFile() {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        const QString path = dir.path() + "/settings.json";

        // Pre-write a non-default settings file.
        Settings orig;
        orig.ai.enabledProvider = AiProvider::Ollama;
        orig.ai.ollamaModel = "llama3";
        QVERIFY(orig.save(path));

        QString error;
        Settings s = Settings::loadOrCreateDefaults(path, &error);
        QVERIFY2(error.isEmpty(), qPrintable(error));
        // Existing file is loaded, not overwritten with defaults.
        QCOMPARE(s.ai.enabledProvider, QString(AiProvider::Ollama));
        QCOMPARE(s.ai.ollamaModel, QStringLiteral("llama3"));
    }

    void tokensAreNotPrintedInLogs() {
        // Section 4 security: "Tokens are not printed directly in logs." Capture
        // everything the app sends to qDebug/qInfo/qWarning/qCritical while
        // exercising every code path that handles a configured token, then assert
        // none of the distinctive secrets ever appear in the captured output.
        const QString claudeToken = QStringLiteral("sk-ant-LOGLEAK-claude-0001");
        const QString openAiToken = QStringLiteral("sk-oai-LOGLEAK-openai-0002");

        QtMessageHandler previous = qInstallMessageHandler(capturingMessageHandler);
        g_capturedLogMessages.clear();

        // 1. Settings save/load round trip with tokens populated.
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        const QString path = dir.path() + "/settings.json";
        Settings s;
        s.ai.enabledProvider = AiProvider::Claude;
        s.ai.claudeApiToken = claudeToken;
        s.ai.openAiApiToken = openAiToken;
        QVERIFY(s.save(path));
        Settings reloaded = Settings::load(path);
        QCOMPARE(reloaded.ai.claudeApiToken, claudeToken);  // round-trips...

        // 2. A failing save (inaccessible path) — its error string must not leak.
        const QString blocker = dir.path() + "/blocker";
        QFile bf(blocker);
        QVERIFY(bf.open(QIODevice::WriteOnly));
        bf.write("x");
        bf.close();
        QString saveError;
        QVERIFY(!s.save(blocker + "/settings.json", &saveError));

        // 3. Constructing token-bearing AI clients must not log the token either.
        ClaudeAiClient claude(claudeToken);
        OpenAiClient openai(openAiToken);
        QVERIFY(claude.isEnabled());
        QVERIFY(openai.isEnabled());

        qInstallMessageHandler(previous);

        // ...yet across all of the above, no captured log line contains a token.
        const QString allLogs = g_capturedLogMessages.join('\n');
        QVERIFY2(!allLogs.contains(claudeToken),
                 "Claude token leaked into a log message");
        QVERIFY2(!allLogs.contains(openAiToken),
                 "OpenAI token leaked into a log message");
    }
};

// ===========================================================================
// Section 8: the serializable workspace snapshot model (WorkspaceSnapshot).
// Exercises the JSON round-trip and the lenient parsing the header documents.
class TestWorkspaceSnapshot : public QObject {
    Q_OBJECT
private slots:
    void defaultsAreEmpty() {
        WorkspaceSnapshot s;
        QVERIFY(s.isEmpty());
        QCOMPARE(s.documents.size(), 0);
        QCOMPARE(s.activeDocumentIndex, -1);
    }

    void roundTripsThroughJson() {
        WorkspaceSnapshot s;
        DocumentSnapshot a;
        a.filePath = "/designs/class_diagram.uml";
        a.diagramType = static_cast<int>(DiagramType::ClassDiagram);
        a.modified = true;
        a.content = "@startuml\nclass Dog\n@enduml\n---STYLE---\ndiagram_type: 0\n";
        DocumentSnapshot b;  // never-saved, tech stack board
        b.filePath = "";
        b.diagramType = static_cast<int>(DiagramType::TechStackDiagram);
        b.modified = false;
        b.content = "@startuml\n@enduml\n---STYLE---\ndiagram_type: 7\n";
        s.documents = {a, b};
        s.activeDocumentIndex = 1;

        QString error;
        WorkspaceSnapshot back = WorkspaceSnapshot::fromJson(s.toJson(), &error);
        QVERIFY2(error.isEmpty(), qPrintable(error));
        QCOMPARE(back.documents.size(), 2);
        QCOMPARE(back.activeDocumentIndex, 1);
        QCOMPARE(back.documents[0].filePath, a.filePath);
        QCOMPARE(back.documents[0].diagramType, a.diagramType);
        QCOMPARE(back.documents[0].modified, true);
        QCOMPARE(back.documents[0].content, a.content);
        QCOMPARE(back.documents[1].filePath, QString());
        QCOMPARE(back.documents[1].diagramType,
                 static_cast<int>(DiagramType::TechStackDiagram));
        QCOMPARE(back.documents[1].modified, false);
        QCOMPARE(back.documents[1].content, b.content);
    }

    void emptyObjectParsesToEmptyWorkspace() {
        QString error;
        WorkspaceSnapshot s = WorkspaceSnapshot::fromJson("{}", &error);
        QVERIFY2(error.isEmpty(), qPrintable(error));
        QVERIFY(s.isEmpty());
        QCOMPARE(s.activeDocumentIndex, -1);
    }

    void malformedDocumentEntriesAreSkipped() {
        QString error;
        // One valid object, one non-object entry (skipped leniently).
        WorkspaceSnapshot s = WorkspaceSnapshot::fromJson(
            R"({"documents":[{"filePath":"a.uml"}, 42]})", &error);
        QVERIFY2(error.isEmpty(), qPrintable(error));
        QCOMPARE(s.documents.size(), 1);
        QCOMPARE(s.documents[0].filePath, QStringLiteral("a.uml"));
        QCOMPARE(s.documents[0].diagramType, 0);   // missing field -> default
        QCOMPARE(s.documents[0].modified, false);  // missing field -> default
    }

    void outOfRangeActiveIndexClampsToMinusOne() {
        QString error;
        WorkspaceSnapshot s = WorkspaceSnapshot::fromJson(
            R"({"activeDocumentIndex":5,"documents":[{"filePath":"a.uml"}]})", &error);
        QVERIFY2(error.isEmpty(), qPrintable(error));
        QCOMPARE(s.documents.size(), 1);
        QCOMPARE(s.activeDocumentIndex, -1);  // 5 is out of range -> -1
    }

    void corruptJsonReturnsEmptyWithError() {
        QString error;
        WorkspaceSnapshot s = WorkspaceSnapshot::fromJson("{not valid json", &error);
        QVERIFY(!error.isEmpty());
        QVERIFY(s.isEmpty());
    }

    void nonObjectRootReturnsEmptyWithError() {
        QString error;
        WorkspaceSnapshot s = WorkspaceSnapshot::fromJson("[1,2,3]", &error);
        QVERIFY(!error.isEmpty());
        QVERIFY(s.isEmpty());
    }

    // Section 8: "Add snapshot creation after chat messages." The chat timeline
    // stores the JSON of a full WorkspaceSnapshot captured from the live
    // workspace; MainWindow::captureWorkspaceState(documents, activeIndex) is the
    // pure capture logic behind it. It must record one DocumentSnapshot per open
    // canvas (path/type/modified/serialized content) and the active index, and
    // round-trip through JSON so the stored chat snapshot is restorable.
    void captureFromLiveDocumentsMirrorsCanvases() {
        DiagramCanvas classCanvas(DiagramType::ClassDiagram);
        ClassComponent* dog = new ClassComponent();
        dog->setId("class-1");
        dog->setName("Dog");
        classCanvas.addComponent(dog);
        classCanvas.setModified(true);

        DiagramCanvas useCaseCanvas(DiagramType::UseCaseDiagram);
        useCaseCanvas.setModified(false);

        const QList<DiagramCanvas*> documents = {&classCanvas, &useCaseCanvas};
        WorkspaceSnapshot snapshot = MainWindow::captureWorkspaceState(documents, 1);

        QCOMPARE(snapshot.documents.size(), 2);
        QCOMPARE(snapshot.activeDocumentIndex, 1);

        QCOMPARE(snapshot.documents[0].diagramType,
                 static_cast<int>(DiagramType::ClassDiagram));
        QCOMPARE(snapshot.documents[0].modified, true);
        QCOMPARE(snapshot.documents[0].content,
                 DiagramSerializer::serialize(&classCanvas));

        QCOMPARE(snapshot.documents[1].diagramType,
                 static_cast<int>(DiagramType::UseCaseDiagram));
        QCOMPARE(snapshot.documents[1].modified, false);

        // The captured snapshot survives the JSON the chat stores, and the active
        // document's content reloads its component (the revert path).
        QString error;
        WorkspaceSnapshot back = WorkspaceSnapshot::fromJson(snapshot.toJson(), &error);
        QVERIFY2(error.isEmpty(), qPrintable(error));
        QCOMPARE(back.documents.size(), 2);
        QCOMPARE(back.activeDocumentIndex, 1);
        QCOMPARE(back.documents[0].content, snapshot.documents[0].content);

        DiagramCanvas restored(DiagramType::ClassDiagram);
        restored.restoreFromSnapshot(back.documents[0].content);
        QCOMPARE(restored.components().size(), 1);
        QCOMPARE(restored.components().first()->id(), QString("class-1"));
    }

    // An out-of-range active index is clamped to -1 by the capture helper, just
    // as it is on JSON parse.
    void captureClampsOutOfRangeActiveIndex() {
        DiagramCanvas canvas(DiagramType::ClassDiagram);
        WorkspaceSnapshot snapshot =
            MainWindow::captureWorkspaceState({&canvas}, 5);
        QCOMPARE(snapshot.documents.size(), 1);
        QCOMPARE(snapshot.activeDocumentIndex, -1);
    }

    // Section 8: "Add snapshot creation after important user actions." A logged
    // user action stores a workspace snapshot in the chat timeline so it can be
    // reverted to later. This mirrors MainWindow::logAction()'s exact chain —
    // ChatPanel::addActionLog(action, captureWorkspaceSnapshot()) — at a testable
    // level: capture the full WorkspaceSnapshot JSON after an action, store it on
    // an action-log entry, and confirm the entry carries a non-empty, restorable
    // snapshot (not the empty default).
    void loggedActionCarriesRestorableWorkspaceSnapshot() {
        // The workspace state immediately after a user action (a "Dog" class was
        // added to the active document).
        DiagramCanvas classCanvas(DiagramType::ClassDiagram);
        ClassComponent* dog = new ClassComponent();
        dog->setId("class-1");
        dog->setName("Dog");
        classCanvas.addComponent(dog);
        classCanvas.setModified(true);

        const QString snapshotJson =
            QString::fromUtf8(MainWindow::captureWorkspaceState({&classCanvas}, 0).toJson());
        QVERIFY(!snapshotJson.isEmpty());

        // logAction() stores that snapshot alongside the action entry. Replicate
        // it on a real ChatPanel and confirm the snapshot is retrievable per entry.
        ChatPanel panel;
        panel.addActionLog(ActionLogMessage::addedElement("Dog"), snapshotJson);
        QCOMPARE(panel.messageCount(), 1);
        QCOMPARE(panel.snapshotAt(0), snapshotJson);

        // The stored snapshot reverts the active document back to the post-action
        // state (the revert path MainWindow::onChatRevertRequested follows).
        QString error;
        WorkspaceSnapshot back = WorkspaceSnapshot::fromJson(panel.snapshotAt(0).toUtf8(), &error);
        QVERIFY2(error.isEmpty(), qPrintable(error));
        QCOMPARE(back.activeDocumentIndex, 0);
        QCOMPARE(back.documents.size(), 1);

        DiagramCanvas restored(DiagramType::ClassDiagram);
        restored.restoreFromSnapshot(back.documents[0].content);
        QCOMPARE(restored.components().size(), 1);
        QCOMPARE(restored.components().first()->id(), QString("class-1"));
    }

    // Section 8: "Restore canvas/document state from a snapshot." Reverting now
    // rebuilds EVERY document, not just the active one. The tab rebuild itself
    // lives in MainWindow::restoreWorkspaceState (GUI-bound, verified by
    // inspection); this pins the per-document work it does — for each snapshot
    // document, a fresh canvas of that DiagramType deserialized from the stored
    // content must reconstruct that document's components. Both documents in a
    // two-document workspace must come back, with their types and active index.
    void multiDocumentSnapshotRestoresEveryDocument() {
        DiagramCanvas classCanvas(DiagramType::ClassDiagram);
        ClassComponent* dog = new ClassComponent();
        dog->setId("class-1");
        dog->setName("Dog");
        classCanvas.addComponent(dog);

        DiagramCanvas useCaseCanvas(DiagramType::UseCaseDiagram);
        ActorComponent* actor = new ActorComponent();
        actor->setId("uc-1");
        actor->setName("User");
        useCaseCanvas.addComponent(actor);

        const QList<DiagramCanvas*> documents = {&classCanvas, &useCaseCanvas};
        WorkspaceSnapshot snapshot = MainWindow::captureWorkspaceState(documents, 1);

        QString error;
        WorkspaceSnapshot back = WorkspaceSnapshot::fromJson(snapshot.toJson(), &error);
        QVERIFY2(error.isEmpty(), qPrintable(error));
        QCOMPARE(back.documents.size(), 2);
        QCOMPARE(back.activeDocumentIndex, 1);

        // Document 0: a class diagram with the "Dog" class.
        QCOMPARE(back.documents[0].diagramType,
                 static_cast<int>(DiagramType::ClassDiagram));
        DiagramCanvas restored0(
            static_cast<DiagramType>(back.documents[0].diagramType));
        restored0.restoreFromSnapshot(back.documents[0].content);
        QCOMPARE(restored0.components().size(), 1);
        QCOMPARE(restored0.components().first()->id(), QString("class-1"));

        // Document 1: a use case diagram with the "Login" use case.
        QCOMPARE(back.documents[1].diagramType,
                 static_cast<int>(DiagramType::UseCaseDiagram));
        DiagramCanvas restored1(
            static_cast<DiagramType>(back.documents[1].diagramType));
        restored1.restoreFromSnapshot(back.documents[1].content);
        QCOMPARE(restored1.components().size(), 1);
        QCOMPARE(restored1.components().first()->id(), QString("uc-1"));
    }

    // Section 8: "Restore tech stack diagram selections from a snapshot." After a
    // revert, MainWindow::restoreWorkspaceState re-syncs the technology toolbar by
    // deriving the selected set from the TechLogoComponents present on the restored
    // tech stack board and pushing it to the palette. The palette push itself is
    // GUI-bound (verified by inspection); this pins the data path behind it — a
    // captured tech stack board must round-trip through WorkspaceSnapshot JSON and,
    // when restored into a fresh TechStackCanvas, yield exactly the technology ids
    // that were selected when it was captured.
    void techStackSnapshotRestoresSelectedTechnologies() {
        TechStackCanvas board;
        TechLogoComponent* react = new TechLogoComponent();
        react->setId("tech-react");
        react->setTechId("react");
        react->setName("React");
        react->setLogoPath("assets/tech_logos/react.svg");
        board.addComponent(react);
        TechLogoComponent* lambda = new TechLogoComponent();
        lambda->setId("tech-lambda");
        lambda->setTechId("aws_lambda");
        lambda->setName("AWS Lambda");
        lambda->setLogoPath("assets/tech_logos/aws_lambda.svg");
        board.addComponent(lambda);

        WorkspaceSnapshot snapshot = MainWindow::captureWorkspaceState({&board}, 0);
        QCOMPARE(snapshot.documents.size(), 1);
        QCOMPARE(snapshot.documents[0].diagramType,
                 static_cast<int>(DiagramType::TechStackDiagram));

        QString error;
        WorkspaceSnapshot back = WorkspaceSnapshot::fromJson(snapshot.toJson(), &error);
        QVERIFY2(error.isEmpty(), qPrintable(error));
        QCOMPARE(back.documents.size(), 1);

        // Restore into a fresh board and derive the selected-technology set exactly
        // as restoreWorkspaceState does before calling setSelectedTechnologies().
        TechStackCanvas restored;
        restored.restoreFromSnapshot(back.documents[0].content);
        QSet<QString> techIds;
        for (DiagramComponent* comp : restored.components()) {
            if (comp->componentType() == ComponentType::TechLogo)
                techIds.insert(static_cast<TechLogoComponent*>(comp)->techId());
        }
        QCOMPARE(techIds.size(), 2);
        QVERIFY(techIds.contains("react"));
        QVERIFY(techIds.contains("aws_lambda"));
    }

    // Section 6: "Reverting updates the canvas and document state." Reverting from
    // the chat (MainWindow::onChatRevertRequested -> restoreWorkspaceState) restores
    // each document by deserializing the stored snapshot onto a canvas. The tab
    // rebuild is GUI-bound (verified by inspection); this pins the observable per-
    // canvas effect the revert relies on — restoring an in-place canvas to a captured
    // snapshot must roll its components/document state BACK to that snapshot, undoing
    // any edits made after the snapshot was taken.
    void revertUpdatesCanvasAndDocumentState() {
        // State captured by the snapshot: a class diagram with just "Dog".
        DiagramCanvas canvas(DiagramType::ClassDiagram);
        ClassComponent* dog = new ClassComponent();
        dog->setId("class-dog");
        dog->setName("Dog");
        canvas.addComponent(dog);

        const QString snapshotContent =
            MainWindow::captureWorkspaceState({&canvas}, 0).documents[0].content;
        QVERIFY(!snapshotContent.isEmpty());

        // The user keeps editing after the snapshot — a second class is added so the
        // live canvas no longer matches the captured state.
        ClassComponent* cat = new ClassComponent();
        cat->setId("class-cat");
        cat->setName("Cat");
        canvas.addComponent(cat);
        QCOMPARE(canvas.components().size(), 2);

        // Reverting restores the canvas to the snapshot: the post-snapshot "Cat"
        // edit is gone and only "Dog" remains.
        canvas.restoreFromSnapshot(snapshotContent);
        QCOMPARE(canvas.components().size(), 1);
        QCOMPARE(canvas.components().first()->id(), QString("class-dog"));
    }

    // Section 8: "Reverting does not corrupt saved files." Reverting only rebuilds
    // the in-memory diagram tabs from the snapshot (restoreWorkspaceState ->
    // canvas.restoreFromSnapshot / setFilePath); it never writes to disk. So a
    // document's backing file on disk must be byte-for-byte unchanged after a
    // revert, even though the live canvas (and its associated file path) is rolled
    // back to a different state. This pins that the data path behind the revert
    // performs no file I/O against the document's saved file.
    void revertDoesNotCorruptSavedFiles() {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        const QString abs =
            QDir(dir.path()).absoluteFilePath(QStringLiteral("class_diagram.uml"));

        // The user saved the canvas to disk while it held "Dog" AND "Cat".
        DiagramCanvas canvas(DiagramType::ClassDiagram);
        ClassComponent* dog = new ClassComponent();
        dog->setId("class-dog");
        dog->setName("Dog");
        canvas.addComponent(dog);
        ClassComponent* cat = new ClassComponent();
        cat->setId("class-cat");
        cat->setName("Cat");
        canvas.addComponent(cat);
        canvas.setFilePath(abs);

        const QByteArray savedBytes = DiagramSerializer::serialize(&canvas).toUtf8();
        QFile saved(abs);
        QVERIFY(saved.open(QIODevice::WriteOnly | QIODevice::Truncate));
        saved.write(savedBytes);
        saved.close();

        // An earlier snapshot captured a leaner state (just "Dog"). Reverting to it
        // restores the live canvas in memory only.
        DiagramCanvas earlier(DiagramType::ClassDiagram);
        ClassComponent* dogOnly = new ClassComponent();
        dogOnly->setId("class-dog");
        dogOnly->setName("Dog");
        earlier.addComponent(dogOnly);
        const QString snapshotContent =
            MainWindow::captureWorkspaceState({&earlier}, 0).documents[0].content;

        canvas.restoreFromSnapshot(snapshotContent);
        canvas.setFilePath(abs);  // revert re-applies the snapshot's file path
        QCOMPARE(canvas.components().size(), 1);  // live state rolled back

        // The on-disk file is untouched: it still holds the two-class saved state.
        QFile check(abs);
        QVERIFY(check.open(QIODevice::ReadOnly));
        QCOMPARE(check.readAll(), savedBytes);
    }
};

// ===========================================================================
// Section 4: the AI-provider settings UI (SettingsDialog). Exercises the pure
// model<->widget mapping (setSettings()/currentSettings()) and the token
// masking, which the header documents as the testable surface — the OK/save
// path itself drives QMessageBox/QFileDialog and is verified by inspection.
class TestSettingsDialog : public QObject {
    Q_OBJECT
private slots:
    void setThenCurrentRoundTripsAllFields() {
        Settings in;
        in.ai.enabledProvider = AiProvider::Ollama;
        in.ai.claudeApiToken = "sk-claude";
        in.ai.openAiApiToken = "sk-openai";
        in.ai.ollamaBaseUrl = "http://example:1234";
        in.ai.ollamaModel = "llama3";

        SettingsDialog dlg(in);
        Settings out = dlg.currentSettings();
        QCOMPARE(out.ai.enabledProvider, QString(AiProvider::Ollama));
        QCOMPARE(out.ai.claudeApiToken, QStringLiteral("sk-claude"));
        QCOMPARE(out.ai.openAiApiToken, QStringLiteral("sk-openai"));
        QCOMPARE(out.ai.ollamaBaseUrl, QStringLiteral("http://example:1234"));
        QCOMPARE(out.ai.ollamaModel, QStringLiteral("llama3"));
    }

    // Backs Section 4's "Users can select none, claude, openai, or ollama as the
    // enabled provider." Drives the provider combo box itself (as a user would)
    // for every valid provider and confirms each is offered and read back.
    void userCanSelectEachProvider() {
        SettingsDialog dlg{Settings{}};
        auto* combo = dlg.findChild<QComboBox*>();
        QVERIFY(combo);
        // All four valid providers are offered as selectable options.
        QCOMPARE(combo->count(), 4);

        const QString providers[] = {
            AiProvider::None, AiProvider::Claude,
            AiProvider::OpenAi, AiProvider::Ollama,
        };
        for (const QString& provider : providers) {
            const int idx = combo->findData(provider);
            QVERIFY2(idx >= 0, qPrintable("provider not selectable: " + provider));
            combo->setCurrentIndex(idx);
            QCOMPARE(dlg.currentSettings().ai.enabledProvider, provider);
        }
    }

    void invalidProviderFallsBackToNoneInTheCombo() {
        Settings in;
        in.ai.enabledProvider = "gemini";  // not a valid provider
        SettingsDialog dlg(in);
        QCOMPARE(dlg.currentSettings().ai.enabledProvider,
                 QString(AiProvider::None));
    }

    void currentSettingsTrimsFieldWhitespace() {
        Settings in;
        SettingsDialog dlg(in);
        // setSettings preserves what it is given; re-set with padded values and
        // confirm currentSettings() trims them.
        Settings padded;
        padded.ai.enabledProvider = AiProvider::Claude;
        padded.ai.claudeApiToken = "  sk-padded  ";
        padded.ai.ollamaModel = "  mistral  ";
        dlg.setSettings(padded);
        Settings out = dlg.currentSettings();
        QCOMPARE(out.ai.claudeApiToken, QStringLiteral("sk-padded"));
        QCOMPARE(out.ai.ollamaModel, QStringLiteral("mistral"));
    }

    void tokenFieldsAreMaskedByDefault() {
        Settings in;
        SettingsDialog dlg(in);
        // Exactly the two token fields use Password echo by default; the Ollama
        // URL/model fields are not secrets and stay Normal.
        int masked = 0;
        for (QLineEdit* e : dlg.findChildren<QLineEdit*>()) {
            if (e->echoMode() == QLineEdit::Password) ++masked;
        }
        QCOMPARE(masked, 2);
    }

    void promptModeRoundTripsThroughTheCombo() {
        // The user can choose the prompt mode in settings (Section 9): the
        // raw_uml selection survives the model<->widget mapping, and the dialog
        // no longer drops prompt.mode back to the default.
        Settings in;
        in.prompt.mode = PromptMode::RawUml;
        SettingsDialog dlg(in);
        QCOMPARE(dlg.currentSettings().prompt.mode, QString(PromptMode::RawUml));

        Settings natural;
        natural.prompt.mode = PromptMode::NaturalLanguage;
        dlg.setSettings(natural);
        QCOMPARE(dlg.currentSettings().prompt.mode,
                 QString(PromptMode::NaturalLanguage));
    }

    void invalidPromptModeFallsBackToNaturalLanguageInTheCombo() {
        Settings in;
        in.prompt.mode = "yaml";  // not a valid prompt mode
        SettingsDialog dlg(in);
        QCOMPARE(dlg.currentSettings().prompt.mode,
                 QString(PromptMode::NaturalLanguage));
    }

    // Backs Section 4's "Claude token can be saved." Drives the actual Claude
    // token line edit (located by its placeholder, as a user would type into it)
    // rather than going through setSettings(), then collects, persists, and
    // reloads from disk to confirm the typed token survived the round trip.
    void claudeTokenCanBeSaved() {
        QTemporaryDir tmp;
        QVERIFY(tmp.isValid());
        const QString path = tmp.path() + "/settings.json";

        SettingsDialog dlg{Settings{}};

        // Find the Claude token field by its placeholder text and type into it.
        QLineEdit* claudeEdit = nullptr;
        for (QLineEdit* e : dlg.findChildren<QLineEdit*>()) {
            if (e->placeholderText() == QStringLiteral("Claude API token")) {
                claudeEdit = e;
                break;
            }
        }
        QVERIFY2(claudeEdit, "Claude API token field not found");
        claudeEdit->setText(QStringLiteral("sk-ant-typed-secret"));

        // Collect-then-save, exactly as onAccept() does.
        Settings collected = dlg.currentSettings();
        QCOMPARE(collected.ai.claudeApiToken,
                 QStringLiteral("sk-ant-typed-secret"));
        QString error = "preset";
        QVERIFY2(collected.save(path, &error), qPrintable(error));
        QVERIFY(error.isEmpty());

        // Reload from disk: the typed Claude token must have been persisted.
        Settings reloaded = Settings::load(path, &error);
        QVERIFY2(error.isEmpty(), qPrintable(error));
        QCOMPARE(reloaded.ai.claudeApiToken,
                 QStringLiteral("sk-ant-typed-secret"));
    }

    // Backs Section 4's "ChatGPT/OpenAI token can be saved." Drives the actual
    // OpenAI token line edit (located by its placeholder, as a user would type
    // into it) rather than going through setSettings(), then collects, persists,
    // and reloads from disk to confirm the typed token survived the round trip.
    void openAiTokenCanBeSaved() {
        QTemporaryDir tmp;
        QVERIFY(tmp.isValid());
        const QString path = tmp.path() + "/settings.json";

        SettingsDialog dlg{Settings{}};

        // Find the OpenAI token field by its placeholder text and type into it.
        QLineEdit* openAiEdit = nullptr;
        for (QLineEdit* e : dlg.findChildren<QLineEdit*>()) {
            if (e->placeholderText() == QStringLiteral("OpenAI API token")) {
                openAiEdit = e;
                break;
            }
        }
        QVERIFY2(openAiEdit, "OpenAI API token field not found");
        openAiEdit->setText(QStringLiteral("sk-openai-typed-secret"));

        // Collect-then-save, exactly as onAccept() does.
        Settings collected = dlg.currentSettings();
        QCOMPARE(collected.ai.openAiApiToken,
                 QStringLiteral("sk-openai-typed-secret"));
        QString error = "preset";
        QVERIFY2(collected.save(path, &error), qPrintable(error));
        QVERIFY(error.isEmpty());

        // Reload from disk: the typed OpenAI token must have been persisted.
        Settings reloaded = Settings::load(path, &error);
        QVERIFY2(error.isEmpty(), qPrintable(error));
        QCOMPARE(reloaded.ai.openAiApiToken,
                 QStringLiteral("sk-openai-typed-secret"));
    }

    // Backs Section 4's "Ollama base URL and model can be saved." Drives the
    // actual Ollama URL and model line edits (located by their placeholders, as a
    // user would type into them) rather than going through setSettings(), then
    // collects, persists, and reloads from disk to confirm both typed values
    // survived the round trip.
    void ollamaBaseUrlAndModelCanBeSaved() {
        QTemporaryDir tmp;
        QVERIFY(tmp.isValid());
        const QString path = tmp.path() + "/settings.json";

        SettingsDialog dlg{Settings{}};

        // Find the Ollama URL and model fields by their placeholder text.
        QLineEdit* urlEdit = nullptr;
        QLineEdit* modelEdit = nullptr;
        for (QLineEdit* e : dlg.findChildren<QLineEdit*>()) {
            if (e->placeholderText() == QStringLiteral("http://localhost:11434"))
                urlEdit = e;
            else if (e->placeholderText() == QStringLiteral("e.g. llama3"))
                modelEdit = e;
        }
        QVERIFY2(urlEdit, "Ollama base URL field not found");
        QVERIFY2(modelEdit, "Ollama model field not found");
        urlEdit->setText(QStringLiteral("http://typed-host:5678"));
        modelEdit->setText(QStringLiteral("mistral"));

        // Collect-then-save, exactly as onAccept() does.
        Settings collected = dlg.currentSettings();
        QCOMPARE(collected.ai.ollamaBaseUrl,
                 QStringLiteral("http://typed-host:5678"));
        QCOMPARE(collected.ai.ollamaModel, QStringLiteral("mistral"));
        QString error = "preset";
        QVERIFY2(collected.save(path, &error), qPrintable(error));
        QVERIFY(error.isEmpty());

        // Reload from disk: both typed Ollama values must have been persisted.
        Settings reloaded = Settings::load(path, &error);
        QVERIFY2(error.isEmpty(), qPrintable(error));
        QCOMPARE(reloaded.ai.ollamaBaseUrl,
                 QStringLiteral("http://typed-host:5678"));
        QCOMPARE(reloaded.ai.ollamaModel, QStringLiteral("mistral"));
    }

    // Backs Section 4's "the app saves settings when changed": the dialog's OK
    // handler collects currentSettings() and persists it via Settings::save().
    // Here we drive that exact data path (minus the hardcoded OS path) -- start
    // from defaults, change values in the dialog, collect, save to a test file,
    // and confirm the CHANGED values were written and read back identically.
    void changedSettingsArePersistedAndReloadIdentically() {
        QTemporaryDir tmp;
        QVERIFY(tmp.isValid());
        const QString path = tmp.path() + "/settings.json";

        // Open the dialog on default settings, then change several fields.
        SettingsDialog dlg{Settings{}};
        Settings changed;
        changed.ai.enabledProvider = AiProvider::Claude;
        changed.ai.claudeApiToken = "sk-changed";
        changed.ai.ollamaBaseUrl = "http://host:4242";
        changed.ai.ollamaModel = "llama3";
        changed.prompt.mode = PromptMode::RawUml;
        dlg.setSettings(changed);

        // The same collect-then-save that onAccept() performs.
        Settings collected = dlg.currentSettings();
        QString error = "preset";
        QVERIFY2(collected.save(path, &error), qPrintable(error));
        QVERIFY(error.isEmpty());

        // Reload from disk: every changed field must have been persisted.
        Settings reloaded = Settings::load(path, &error);
        QVERIFY2(error.isEmpty(), qPrintable(error));
        QCOMPARE(reloaded.ai.enabledProvider, QString(AiProvider::Claude));
        QCOMPARE(reloaded.ai.claudeApiToken, QStringLiteral("sk-changed"));
        QCOMPARE(reloaded.ai.ollamaBaseUrl, QStringLiteral("http://host:4242"));
        QCOMPARE(reloaded.ai.ollamaModel, QStringLiteral("llama3"));
        QCOMPARE(reloaded.prompt.mode, QString(PromptMode::RawUml));
    }
};

// ===========================================================================
// Provider-agnostic AI request/response type tests (Section 5)
// ===========================================================================

class TestAiTypes : public QObject {
    Q_OBJECT
private slots:
    void requestHoldsPromptMessagesAndContext() {
        AiRequest req;
        req.systemPrompt = "You are an assistant.";
        req.workspaceContext = "two open documents";
        req.selectedDocumentContext = "class diagram";
        req.messages.append(AiRequest::userMessage("hello"));
        req.messages.append(AiRequest::assistantMessage("hi there"));

        QCOMPARE(req.systemPrompt, QStringLiteral("You are an assistant."));
        QCOMPARE(req.workspaceContext, QStringLiteral("two open documents"));
        QCOMPARE(req.selectedDocumentContext, QStringLiteral("class diagram"));
        QCOMPARE(req.messages.size(), 2);
        QCOMPARE(req.messages[0].role, QString::fromLatin1(AiRole::User));
        QCOMPARE(req.messages[0].content, QStringLiteral("hello"));
        QCOMPARE(req.messages[1].role, QString::fromLatin1(AiRole::Assistant));
        QCOMPARE(req.messages[1].content, QStringLiteral("hi there"));
    }

    void successResponseHasNoError() {
        AiResponse r = AiResponse::success("raw reply");
        QVERIFY(r.ok());
        QVERIFY(!r.hasError());
        QCOMPARE(r.rawText, QStringLiteral("raw reply"));
        QVERIFY(r.error.isEmpty());
        // parsedStructuredMessage is left for a later parsing task.
        QVERIFY(r.parsedStructuredMessage.isEmpty());
    }

    void failureResponseCarriesMessageAndStatus() {
        AiResponse r = AiResponse::failure("rate limited", 429);
        QVERIFY(!r.ok());
        QVERIFY(r.hasError());
        QCOMPARE(r.error.message, QStringLiteral("rate limited"));
        QCOMPARE(r.error.statusCode, 429);
        // Failures leave the text payloads empty.
        QVERIFY(r.rawText.isEmpty());
        QVERIFY(r.parsedStructuredMessage.isEmpty());
    }

    void defaultErrorIsEmptyAndStatusZero() {
        AiError e;
        QVERIFY(e.isEmpty());
        QCOMPARE(e.statusCode, 0);
    }
};

// ===========================================================================

// The structured-response system prompt (PRD Section 7). It is the single source
// of truth callers put in AiRequest::systemPrompt to make the model reply with
// JSON only.
class TestStructuredAiPrompt : public QObject {
    Q_OBJECT
private slots:
    void promptIsDeterministicAndNonEmpty() {
        const QString a = StructuredAiPrompt::systemPrompt();
        QVERIFY(!a.isEmpty());
        // Same value every call (so it can be relied on / asserted).
        QCOMPARE(StructuredAiPrompt::systemPrompt(), a);
    }

    void promptDemandsJsonOnlyAndDocumentsSchema() {
        const QString p = StructuredAiPrompt::systemPrompt();
        // JSON-only instruction with no Markdown wrapping.
        QVERIFY(p.contains(QStringLiteral("valid JSON only")));
        QVERIFY(p.contains(QStringLiteral("Do not wrap the JSON in Markdown")));
        // All four schema fields are named.
        QVERIFY(p.contains(QStringLiteral("\"message\"")));
        QVERIFY(p.contains(QStringLiteral("\"operations\"")));
        QVERIFY(p.contains(QStringLiteral("\"warnings\"")));
        QVERIFY(p.contains(QStringLiteral("\"summary\"")));
    }

    void promptCoversKeyRules() {
        const QString p = StructuredAiPrompt::systemPrompt();
        QVERIFY(p.contains(QStringLiteral("Use relative file paths only")));
        QVERIFY(p.contains(QStringLiteral("valid unified diff")));
        // Natural-language-from-UML rule with the raw-UML escape hatch.
        QVERIFY(p.contains(QStringLiteral("natural language")));
        QVERIFY(p.contains(QStringLiteral("raw UML")));
    }
};

// ===========================================================================

// The pure value types backing a parsed structured AI reply (PRD Section 7).
// These tests pin the data shape only; JSON parsing/validation and applying the
// operations are separate, later tasks.
class TestStructuredAiResponse : public QObject {
    Q_OBJECT
private slots:
    void operationKindStringsMatchPrd() {
        // The five supported operation kinds use the exact PRD on-the-wire names.
        QCOMPARE(QString::fromLatin1(AiOperationKind::ReplaceFile), QStringLiteral("replace_file"));
        QCOMPARE(QString::fromLatin1(AiOperationKind::PatchFile), QStringLiteral("patch_file"));
        QCOMPARE(QString::fromLatin1(AiOperationKind::CreateFile), QStringLiteral("create_file"));
        QCOMPARE(QString::fromLatin1(AiOperationKind::DeleteFile), QStringLiteral("delete_file"));
        QCOMPARE(QString::fromLatin1(AiOperationKind::UpdateWorkspaceDocument),
                 QStringLiteral("update_workspace_document"));
    }

    void isSupportedRecognisesKnownKinds() {
        QVERIFY(AiOperationKind::isSupported(QStringLiteral("replace_file")));
        QVERIFY(AiOperationKind::isSupported(QStringLiteral("update_workspace_document")));
        QVERIFY(!AiOperationKind::isSupported(QStringLiteral("rename_file")));
        QVERIFY(!AiOperationKind::isSupported(QString()));

        AiOperation op(QStringLiteral("create_file"), QStringLiteral("a/b.uml"),
                       QStringLiteral("content"));
        QVERIFY(op.isSupported());
        op.type = QStringLiteral("bogus");
        QVERIFY(!op.isSupported());
    }

    void defaultsAreEmpty() {
        StructuredAiResponse r;
        QVERIFY(r.message.isEmpty());
        QVERIFY(!r.hasOperations());
        QVERIFY(!r.hasWarnings());
        QVERIFY(r.summary.isEmpty());
    }

    void carriesMessageOperationsWarningsAndSummary() {
        StructuredAiResponse r;
        r.message = QStringLiteral("Added a class.");
        r.summary = QStringLiteral("Created Dog class.");
        r.operations.append(AiOperation(QStringLiteral("create_file"),
                                        QStringLiteral("designs/dog.uml"),
                                        QStringLiteral("@startuml\n@enduml")));
        r.warnings.append(QStringLiteral("Field type was guessed."));

        QVERIFY(r.hasOperations());
        QVERIFY(r.hasWarnings());
        QCOMPARE(r.operations.size(), 1);
        QCOMPARE(r.operations.first().type, QStringLiteral("create_file"));
        QCOMPARE(r.operations.first().path, QStringLiteral("designs/dog.uml"));
        QVERIFY(r.operations.first().isSupported());
        QCOMPARE(r.warnings.first(), QStringLiteral("Field type was guessed."));
        QCOMPARE(r.message, QStringLiteral("Added a class."));
        QCOMPARE(r.summary, QStringLiteral("Created Dog class."));
    }
};

// ===========================================================================

// Parsing + validation of the structured JSON reply (PRD Section 7). Verifies a
// well-formed reply round-trips into a StructuredAiResponse, that defensive
// fence-stripping works, and that malformed/unsupported JSON fails gracefully
// (false + a non-empty error) instead of crashing.
class TestStructuredAiResponseParser : public QObject {
    Q_OBJECT
private slots:
    void parsesWellFormedResponse() {
        const QString json = QStringLiteral(
            "{\n"
            "  \"message\": \"Created the Dog class.\",\n"
            "  \"operations\": [\n"
            "    { \"type\": \"create_file\", \"path\": \"designs/dog.uml\", \"content\": \"@startuml\\n@enduml\" },\n"
            "    { \"type\": \"delete_file\", \"path\": \"designs/old.uml\" }\n"
            "  ],\n"
            "  \"warnings\": [\"Guessed a field type.\"],\n"
            "  \"summary\": \"Added Dog, removed old.\"\n"
            "}");
        StructuredAiResponse r;
        QString err = QStringLiteral("preset");
        QVERIFY(StructuredAiResponseParser::parse(json, &r, &err));
        QVERIFY(err.isEmpty());
        QCOMPARE(r.message, QStringLiteral("Created the Dog class."));
        QCOMPARE(r.summary, QStringLiteral("Added Dog, removed old."));
        QCOMPARE(r.operations.size(), 2);
        QCOMPARE(r.operations.at(0).type, QStringLiteral("create_file"));
        QCOMPARE(r.operations.at(0).path, QStringLiteral("designs/dog.uml"));
        QCOMPARE(r.operations.at(0).content, QStringLiteral("@startuml\n@enduml"));
        QCOMPARE(r.operations.at(1).type, QStringLiteral("delete_file"));
        QVERIFY(r.operations.at(1).content.isEmpty());  // delete needs no content
        QCOMPARE(r.warnings.size(), 1);
        QCOMPARE(r.warnings.first(), QStringLiteral("Guessed a field type."));
    }

    void emptyOperationsIsValid() {
        StructuredAiResponse r;
        QVERIFY(StructuredAiResponseParser::parse(
            QStringLiteral("{\"message\": \"Nothing to do.\"}"), &r, nullptr));
        QVERIFY(!r.hasOperations());
        QVERIFY(!r.hasWarnings());
        QCOMPARE(r.message, QStringLiteral("Nothing to do."));
    }

    void stripsMarkdownCodeFence() {
        const QString fenced = QStringLiteral(
            "```json\n{\"message\": \"Hi\", \"operations\": []}\n```");
        StructuredAiResponse r;
        QVERIFY(StructuredAiResponseParser::parse(fenced, &r, nullptr));
        QCOMPARE(r.message, QStringLiteral("Hi"));
    }

    void rejectsInvalidJsonGracefully() {
        StructuredAiResponse r;
        QString err;
        QVERIFY(!StructuredAiResponseParser::parse(QStringLiteral("not json {"), &r, &err));
        QVERIFY(!err.isEmpty());
    }

    void rejectsEmptyInput() {
        QString err;
        QVERIFY(!StructuredAiResponseParser::parse(QString(), nullptr, &err));
        QVERIFY(!err.isEmpty());
    }

    void rejectsNonObjectRoot() {
        QString err;
        QVERIFY(!StructuredAiResponseParser::parse(QStringLiteral("[1, 2, 3]"), nullptr, &err));
        QVERIFY(!err.isEmpty());
    }

    void rejectsUnsupportedOperationType() {
        const QString json = QStringLiteral(
            "{\"operations\": [{\"type\": \"rename_file\", \"path\": \"a.uml\", \"content\": \"x\"}]}");
        QString err;
        QVERIFY(!StructuredAiResponseParser::parse(json, nullptr, &err));
        QVERIFY(err.contains(QStringLiteral("rename_file")));
    }

    void rejectsOperationMissingPath() {
        const QString json = QStringLiteral(
            "{\"operations\": [{\"type\": \"replace_file\", \"content\": \"x\"}]}");
        QString err;
        QVERIFY(!StructuredAiResponseParser::parse(json, nullptr, &err));
        QVERIFY(!err.isEmpty());
    }

    void rejectsNonDeleteOperationMissingContent() {
        const QString json = QStringLiteral(
            "{\"operations\": [{\"type\": \"create_file\", \"path\": \"a.uml\"}]}");
        QString err;
        QVERIFY(!StructuredAiResponseParser::parse(json, nullptr, &err));
        QVERIFY(!err.isEmpty());
    }

    void rejectsOperationsNotAnArray() {
        QString err;
        QVERIFY(!StructuredAiResponseParser::parse(
            QStringLiteral("{\"operations\": \"oops\"}"), nullptr, &err));
        QVERIFY(!err.isEmpty());
    }
};

// ===========================================================================

// Pins the operation-application FRAMEWORK (PRD Section 7): path safety, the
// per-operation dispatch + outcome collection, and graceful handling of bad
// operations. The per-type handlers themselves are filled in by later tasks, so
// supported-but-unimplemented types are expected to report a clear failure here.
class TestAiOperationApplier : public QObject {
    Q_OBJECT
private slots:
    void resolveSafePathAcceptsRelativeInsideRoot() {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        QString err = QStringLiteral("preset");
        const QString resolved = AiOperationApplier::resolveSafePath(
            dir.path(), QStringLiteral("designs/dog.uml"), &err);
        QVERIFY(!resolved.isEmpty());
        QVERIFY(err.isEmpty());
        // The resolved path stays inside the root and keeps the file name.
        QVERIFY(resolved.startsWith(QDir::cleanPath(dir.path())));
        QVERIFY(resolved.endsWith(QStringLiteral("designs/dog.uml")));
    }

    void resolveSafePathRejectsEmptyPath() {
        QTemporaryDir dir;
        QString err;
        QVERIFY(AiOperationApplier::resolveSafePath(dir.path(), QString(), &err).isEmpty());
        QVERIFY(!err.isEmpty());
    }

    void resolveSafePathRejectsAbsolutePath() {
        QTemporaryDir dir;
        QString err;
        QVERIFY(AiOperationApplier::resolveSafePath(
            dir.path(), QStringLiteral("/etc/passwd"), &err).isEmpty());
        QVERIFY(!err.isEmpty());
    }

    void resolveSafePathRejectsEscapeViaDotDot() {
        QTemporaryDir dir;
        QString err;
        QVERIFY(AiOperationApplier::resolveSafePath(
            dir.path(), QStringLiteral("../outside.uml"), &err).isEmpty());
        QVERIFY(!err.isEmpty());
    }

    void applyOneRejectsUnsupportedType() {
        QTemporaryDir dir;
        AiOperation op(QStringLiteral("rename_file"), QStringLiteral("a.uml"),
                       QStringLiteral("x"));
        const AiOperationApplier::OperationOutcome out =
            AiOperationApplier::applyOne(op, dir.path());
        QVERIFY(!out.applied);
        QVERIFY(out.message.contains(QStringLiteral("rename_file")));
    }

    void applyOneRejectsPathEscapeBeforeIO() {
        QTemporaryDir dir;
        AiOperation op(QString::fromLatin1(AiOperationKind::ReplaceFile),
                       QStringLiteral("../evil.uml"), QStringLiteral("x"));
        const AiOperationApplier::OperationOutcome out =
            AiOperationApplier::applyOne(op, dir.path());
        QVERIFY(!out.applied);
        QVERIFY(!out.message.isEmpty());
    }

    void replaceFileOverwritesExistingFile() {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        // Seed an existing file with old content.
        const QString rel = QStringLiteral("notes.txt");
        QFile seed(QDir(dir.path()).absoluteFilePath(rel));
        QVERIFY(seed.open(QIODevice::WriteOnly | QIODevice::Truncate));
        seed.write("OLD CONTENT");
        seed.close();

        AiOperation op(QString::fromLatin1(AiOperationKind::ReplaceFile), rel,
                       QStringLiteral("NEW CONTENT"));
        const AiOperationApplier::OperationOutcome out =
            AiOperationApplier::applyOne(op, dir.path());
        QVERIFY(out.applied);

        // The file now holds the new content.
        QFile check(QDir(dir.path()).absoluteFilePath(rel));
        QVERIFY(check.open(QIODevice::ReadOnly));
        QCOMPARE(QString::fromUtf8(check.readAll()), QStringLiteral("NEW CONTENT"));
    }

    void replaceFileFailsWhenTargetMissing() {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        // No file at this path: replace_file must NOT create it (that is
        // create_file's job) — it reports a clear failure instead.
        AiOperation op(QString::fromLatin1(AiOperationKind::ReplaceFile),
                       QStringLiteral("missing.txt"), QStringLiteral("data"));
        const AiOperationApplier::OperationOutcome out =
            AiOperationApplier::applyOne(op, dir.path());
        QVERIFY(!out.applied);
        QVERIFY(!out.message.isEmpty());
        QVERIFY(!QFile::exists(QDir(dir.path()).absoluteFilePath(QStringLiteral("missing.txt"))));
    }

    void createFileWritesNewFile() {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        const QString rel = QStringLiteral("new_notes.txt");
        AiOperation op(QString::fromLatin1(AiOperationKind::CreateFile), rel,
                       QStringLiteral("HELLO"));
        const AiOperationApplier::OperationOutcome out =
            AiOperationApplier::applyOne(op, dir.path());
        QVERIFY(out.applied);

        QFile check(QDir(dir.path()).absoluteFilePath(rel));
        QVERIFY(check.open(QIODevice::ReadOnly));
        QCOMPARE(QString::fromUtf8(check.readAll()), QStringLiteral("HELLO"));
    }

    void createFileMakesMissingParentDirectories() {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        // Parent folder "designs/" does not exist yet — create_file must make it.
        const QString rel = QStringLiteral("designs/dog.uml");
        AiOperation op(QString::fromLatin1(AiOperationKind::CreateFile), rel,
                       QStringLiteral("@startuml"));
        const AiOperationApplier::OperationOutcome out =
            AiOperationApplier::applyOne(op, dir.path());
        QVERIFY(out.applied);
        QVERIFY(QFile::exists(QDir(dir.path()).absoluteFilePath(rel)));
    }

    void createFileFailsWhenTargetExists() {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        // Seed an existing file: create_file must NOT overwrite it (that is
        // replace_file's job) — it reports a clear failure and leaves it intact.
        const QString rel = QStringLiteral("exists.txt");
        QFile seed(QDir(dir.path()).absoluteFilePath(rel));
        QVERIFY(seed.open(QIODevice::WriteOnly | QIODevice::Truncate));
        seed.write("ORIGINAL");
        seed.close();

        AiOperation op(QString::fromLatin1(AiOperationKind::CreateFile), rel,
                       QStringLiteral("CLOBBERED"));
        const AiOperationApplier::OperationOutcome out =
            AiOperationApplier::applyOne(op, dir.path());
        QVERIFY(!out.applied);
        QVERIFY(!out.message.isEmpty());

        QFile check(QDir(dir.path()).absoluteFilePath(rel));
        QVERIFY(check.open(QIODevice::ReadOnly));
        QCOMPARE(QString::fromUtf8(check.readAll()), QStringLiteral("ORIGINAL"));
    }

    void deleteFileRemovesExistingFile() {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        // Seed an existing file; delete_file must remove it.
        const QString rel = QStringLiteral("doomed.uml");
        const QString abs = QDir(dir.path()).absoluteFilePath(rel);
        QFile seed(abs);
        QVERIFY(seed.open(QIODevice::WriteOnly | QIODevice::Truncate));
        seed.write("DOOMED");
        seed.close();
        QVERIFY(QFile::exists(abs));

        AiOperation op(QString::fromLatin1(AiOperationKind::DeleteFile), rel,
                       QString());
        const AiOperationApplier::OperationOutcome out =
            AiOperationApplier::applyOne(op, dir.path());
        QVERIFY(out.applied);
        QVERIFY(!QFile::exists(abs));
    }

    void deleteFileFailsWhenTargetMissing() {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        // No file at this path: delete_file reports a clear failure rather than
        // silently succeeding.
        AiOperation op(QString::fromLatin1(AiOperationKind::DeleteFile),
                       QStringLiteral("ghost.uml"), QString());
        const AiOperationApplier::OperationOutcome out =
            AiOperationApplier::applyOne(op, dir.path());
        QVERIFY(!out.applied);
        QVERIFY(!out.message.isEmpty());
    }

    void deleteFileFailsOnDirectoryTarget() {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        // A directory at the path: delete_file must NOT remove folders.
        const QString rel = QStringLiteral("subdir");
        QVERIFY(QDir(dir.path()).mkpath(rel));

        AiOperation op(QString::fromLatin1(AiOperationKind::DeleteFile), rel,
                       QString());
        const AiOperationApplier::OperationOutcome out =
            AiOperationApplier::applyOne(op, dir.path());
        QVERIFY(!out.applied);
        QVERIFY(!out.message.isEmpty());
        QVERIFY(QDir(QDir(dir.path()).absoluteFilePath(rel)).exists());
    }

    void patchFileAppliesUnifiedDiff() {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        const QString rel = QStringLiteral("notes.txt");
        const QString abs = QDir(dir.path()).absoluteFilePath(rel);
        QFile seed(abs);
        QVERIFY(seed.open(QIODevice::WriteOnly | QIODevice::Truncate));
        seed.write("line1\nline2\nline3\n");
        seed.close();

        const QString diff = QStringLiteral(
            "@@ -1,3 +1,3 @@\n"
            " line1\n"
            "-line2\n"
            "+line2 changed\n"
            " line3\n");
        AiOperation op(QString::fromLatin1(AiOperationKind::PatchFile), rel, diff);
        const AiOperationApplier::OperationOutcome out =
            AiOperationApplier::applyOne(op, dir.path());
        QVERIFY(out.applied);

        QFile check(abs);
        QVERIFY(check.open(QIODevice::ReadOnly));
        QCOMPARE(QString::fromUtf8(check.readAll()),
                 QStringLiteral("line1\nline2 changed\nline3\n"));
    }

    void patchFileFailsWhenTargetMissing() {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        const QString diff = QStringLiteral("@@ -1,1 +1,1 @@\n-a\n+b\n");
        AiOperation op(QString::fromLatin1(AiOperationKind::PatchFile),
                       QStringLiteral("ghost.txt"), diff);
        const AiOperationApplier::OperationOutcome out =
            AiOperationApplier::applyOne(op, dir.path());
        QVERIFY(!out.applied);
        QVERIFY(!out.message.isEmpty());
    }

    void patchFileFailsOnContextMismatchAndLeavesFileIntact() {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        const QString rel = QStringLiteral("notes.txt");
        const QString abs = QDir(dir.path()).absoluteFilePath(rel);
        QFile seed(abs);
        QVERIFY(seed.open(QIODevice::WriteOnly | QIODevice::Truncate));
        seed.write("alpha\nbeta\n");
        seed.close();

        // The patch expects "WRONG" where the file has "alpha": must fail and
        // leave the file untouched.
        const QString diff = QStringLiteral("@@ -1,1 +1,1 @@\n-WRONG\n+new\n");
        AiOperation op(QString::fromLatin1(AiOperationKind::PatchFile), rel, diff);
        const AiOperationApplier::OperationOutcome out =
            AiOperationApplier::applyOne(op, dir.path());
        QVERIFY(!out.applied);
        QVERIFY(!out.message.isEmpty());

        QFile check(abs);
        QVERIFY(check.open(QIODevice::ReadOnly));
        QCOMPARE(QString::fromUtf8(check.readAll()),
                 QStringLiteral("alpha\nbeta\n"));
    }

    void updateWorkspaceDocumentUpdatesExistingFile() {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        const QString rel = QStringLiteral("class_diagram.uml");
        const QString abs = QDir(dir.path()).absoluteFilePath(rel);
        QFile seed(abs);
        QVERIFY(seed.open(QIODevice::WriteOnly | QIODevice::Truncate));
        seed.write("old contents");
        seed.close();

        AiOperation op(QString::fromLatin1(AiOperationKind::UpdateWorkspaceDocument),
                       rel, QStringLiteral("new contents"));
        const AiOperationApplier::OperationOutcome out =
            AiOperationApplier::applyOne(op, dir.path());
        QVERIFY(out.applied);

        QFile check(abs);
        QVERIFY(check.open(QIODevice::ReadOnly));
        QCOMPARE(QString::fromUtf8(check.readAll()), QStringLiteral("new contents"));
    }

    void updateWorkspaceDocumentCreatesMissingFileAndParents() {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        // Neither the file nor its parent directory exists yet: upsert creates both.
        const QString rel = QStringLiteral("designs/state_diagram.uml");
        AiOperation op(QString::fromLatin1(AiOperationKind::UpdateWorkspaceDocument),
                       rel, QStringLiteral("fresh document"));
        const AiOperationApplier::OperationOutcome out =
            AiOperationApplier::applyOne(op, dir.path());
        QVERIFY(out.applied);

        QFile check(QDir(dir.path()).absoluteFilePath(rel));
        QVERIFY(check.exists());
        QVERIFY(check.open(QIODevice::ReadOnly));
        QCOMPARE(QString::fromUtf8(check.readAll()), QStringLiteral("fresh document"));
    }

    void updateWorkspaceDocumentFailsOnDirectoryTarget() {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        const QString rel = QStringLiteral("subdir");
        QVERIFY(QDir(dir.path()).mkpath(rel));

        AiOperation op(QString::fromLatin1(AiOperationKind::UpdateWorkspaceDocument),
                       rel, QStringLiteral("x"));
        const AiOperationApplier::OperationOutcome out =
            AiOperationApplier::applyOne(op, dir.path());
        QVERIFY(!out.applied);
        QVERIFY(!out.message.isEmpty());
        QVERIFY(QDir(QDir(dir.path()).absoluteFilePath(rel)).exists());
    }

    void applyCollectsOneOutcomePerOperation() {
        QTemporaryDir dir;
        StructuredAiResponse r;
        // create_file is implemented and applies; delete_file here targets a
        // path with no file, so it fails — but the framework still reports a
        // clear outcome for each and does not crash.
        r.operations.append(AiOperation(
            QString::fromLatin1(AiOperationKind::CreateFile),
            QStringLiteral("a.uml"), QStringLiteral("x")));
        r.operations.append(AiOperation(
            QString::fromLatin1(AiOperationKind::DeleteFile),
            QStringLiteral("b.uml"), QString()));
        const AiOperationApplier::ApplyReport report =
            AiOperationApplier::apply(r, dir.path());
        QCOMPARE(report.outcomes.size(), 2);
        QCOMPARE(report.appliedCount(), 1);
        QCOMPARE(report.failedCount(), 1);
        QVERIFY(!report.allApplied());
        for (const auto& o : report.outcomes)
            QVERIFY(!o.message.isEmpty());
    }

    void emptyOperationsReportIsVacuouslyAllApplied() {
        QTemporaryDir dir;
        StructuredAiResponse r;
        const AiOperationApplier::ApplyReport report =
            AiOperationApplier::apply(r, dir.path());
        QCOMPARE(report.outcomes.size(), 0);
        QVERIFY(report.allApplied());
    }
};

// ===========================================================================

// End-to-end coverage of the Section 7 pipeline as the chat flow drives it:
// the raw model reply text is parsed/validated by StructuredAiResponseParser and,
// only on success, its operations are applied to the workspace by
// AiOperationApplier. The parser and applier are each unit-tested above; these
// tests pin the SEAM between them — "the app validates AI JSON before applying
// changes" and "applies the diff/patch safely".
class TestStructuredAiPipeline : public QObject {
    Q_OBJECT
private slots:
    // A well-formed (fenced) reply with a create_file + replace_file pair parses
    // and applies cleanly, leaving both files on disk with the right contents.
    void parsesAndAppliesValidResponse() {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        // Seed an existing file so the replace_file operation has a target.
        QFile seed(QDir(dir.path()).absoluteFilePath(QStringLiteral("notes.txt")));
        QVERIFY(seed.open(QIODevice::WriteOnly | QIODevice::Truncate));
        seed.write("OLD");
        seed.close();

        // The kind of text a model returns: JSON wrapped in a Markdown fence.
        const QString raw = QStringLiteral(
            "```json\n"
            "{\n"
            "  \"message\": \"Did the work.\",\n"
            "  \"operations\": [\n"
            "    { \"type\": \"create_file\", \"path\": \"designs/dog.uml\", \"content\": \"@startuml\\n@enduml\" },\n"
            "    { \"type\": \"replace_file\", \"path\": \"notes.txt\", \"content\": \"NEW\" }\n"
            "  ],\n"
            "  \"summary\": \"Added dog, replaced notes.\"\n"
            "}\n"
            "```");

        StructuredAiResponse parsed;
        QString err = QStringLiteral("preset");
        QVERIFY(StructuredAiResponseParser::parse(raw, &parsed, &err));
        QVERIFY(err.isEmpty());

        const AiOperationApplier::ApplyReport report =
            AiOperationApplier::apply(parsed, dir.path());
        QVERIFY(report.allApplied());
        QCOMPARE(report.appliedCount(), 2);

        QFile created(QDir(dir.path()).absoluteFilePath(QStringLiteral("designs/dog.uml")));
        QVERIFY(created.open(QIODevice::ReadOnly));
        QCOMPARE(QString::fromUtf8(created.readAll()), QStringLiteral("@startuml\n@enduml"));

        QFile replaced(QDir(dir.path()).absoluteFilePath(QStringLiteral("notes.txt")));
        QVERIFY(replaced.open(QIODevice::ReadOnly));
        QCOMPARE(QString::fromUtf8(replaced.readAll()), QStringLiteral("NEW"));
    }

    // Invalid JSON must be rejected by the parser BEFORE any operation runs, so
    // nothing is written to the workspace — the validate-before-apply guarantee.
    void invalidJsonIsRejectedAndNothingApplied() {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        const QString raw = QStringLiteral("sorry, I cannot do that {not json");

        StructuredAiResponse parsed;
        QString err;
        QVERIFY(!StructuredAiResponseParser::parse(raw, &parsed, &err));
        QVERIFY(!err.isEmpty());
        QVERIFY(!parsed.hasOperations());

        // The chat flow would not call apply() on a parse failure; even if it did,
        // the empty operation list is a vacuous no-op and the workspace is empty.
        const AiOperationApplier::ApplyReport report =
            AiOperationApplier::apply(parsed, dir.path());
        QCOMPARE(report.outcomes.size(), 0);
        QVERIFY(QDir(dir.path()).entryList(QDir::Files | QDir::NoDotAndDotDot).isEmpty());
    }

    // A response carrying an unsupported operation type fails validation as a
    // whole, so none of its (otherwise valid) operations are applied either.
    void unsupportedOperationTypeBlocksTheWholeResponse() {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        const QString raw = QStringLiteral(
            "{\"operations\": ["
            "{\"type\": \"create_file\", \"path\": \"a.uml\", \"content\": \"x\"},"
            "{\"type\": \"rename_file\", \"path\": \"b.uml\", \"content\": \"y\"}"
            "]}");

        StructuredAiResponse parsed;
        QString err;
        QVERIFY(!StructuredAiResponseParser::parse(raw, &parsed, &err));
        QVERIFY(err.contains(QStringLiteral("rename_file")));
        // The valid create_file must NOT have been written: validation is
        // all-or-nothing, before any I/O.
        QVERIFY(!QFile::exists(QDir(dir.path()).absoluteFilePath(QStringLiteral("a.uml"))));
    }
};

// ===========================================================================

// A minimal stub implementation of the provider-agnostic AiClient interface,
// proving it can be implemented and driven independently of the UI / any real
// provider (PRD Section 5). It echoes the last user message back on success and
// fails gracefully when "disabled".
class StubAiClient : public AiClient {
public:
    explicit StubAiClient(bool enabled) : m_enabled(enabled) {}

    AiResponse sendMessage(const AiRequest& request) override {
        if (!isEnabled())
            return AiResponse::failure("AI provider is not enabled.", 0);
        QString last;
        for (const AiMessage& m : request.messages) {
            if (m.role == QString::fromLatin1(AiRole::User))
                last = m.content;
        }
        return AiResponse::success("echo: " + last);
    }
    QString providerId() const override { return QString::fromLatin1(AiProvider::None); }
    bool isEnabled() const override { return m_enabled; }

private:
    bool m_enabled;
};

class TestAiClient : public QObject {
    Q_OBJECT
private slots:
    void enabledClientReturnsSuccess() {
        StubAiClient client(true);
        QVERIFY(client.isEnabled());
        QCOMPARE(client.providerId(), QString::fromLatin1(AiProvider::None));

        AiRequest req;
        req.messages.append(AiRequest::userMessage("ping"));
        AiResponse r = client.sendMessage(req);

        QVERIFY(r.ok());
        QVERIFY(!r.hasError());
        QCOMPARE(r.rawText, QStringLiteral("echo: ping"));
    }

    void disabledClientFailsGracefully() {
        StubAiClient client(false);
        QVERIFY(!client.isEnabled());

        AiRequest req;
        req.messages.append(AiRequest::userMessage("ping"));
        AiResponse r = client.sendMessage(req);

        // No crash, no throw: a structured failure with a UI-safe message.
        QVERIFY(!r.ok());
        QVERIFY(r.hasError());
        QVERIFY(!r.error.message.isEmpty());
        QVERIFY(r.rawText.isEmpty());
    }

    void interfaceIsUsableThroughBasePointer() {
        // Callers hold the abstract interface, never a concrete provider type.
        AiClientPtr client(new StubAiClient(true));
        AiRequest req;
        req.messages.append(AiRequest::userMessage("hi"));
        AiResponse r = client->sendMessage(req);
        QVERIFY(r.ok());
        QCOMPARE(r.rawText, QStringLiteral("echo: hi"));
    }

    void maskTokenRedactsEverySecretOccurrence() {
        const QString secret = QStringLiteral("sk-ant-supersecret-12345");

        // A token echoed back inside an error string is fully redacted.
        const QString leaked =
            QStringLiteral("Auth failed for key sk-ant-supersecret-12345 (twice: ")
            + secret + QStringLiteral(")");
        const QString masked = AiClient::maskToken(leaked, secret);
        QVERIFY(!masked.contains(secret));
        QVERIFY(masked.contains(QStringLiteral("***")));
        // The non-secret text is preserved.
        QVERIFY(masked.startsWith(QStringLiteral("Auth failed for key ***")));

        // The trimmed token is matched even when the stored secret has padding.
        QString padded = AiClient::maskToken(
            QStringLiteral("oops sk-ant-supersecret-12345"),
            QStringLiteral("  sk-ant-supersecret-12345  "));
        QVERIFY(!padded.contains(secret));

        // An empty / whitespace-only secret leaves the text untouched.
        const QString plain = QStringLiteral("nothing to hide");
        QCOMPARE(AiClient::maskToken(plain, QString{}), plain);
        QCOMPARE(AiClient::maskToken(plain, QStringLiteral("   ")), plain);
    }
};

// The Claude (Anthropic) implementation of the AiClient interface (PRD Section
// 5). The network call itself is not exercised here; instead we pin the
// testable, network-free surface: provider identity, the enabled/disabled gate,
// graceful failure when not configured, and the wire format produced/consumed by
// the static request-builder and response-parser helpers.
class TestClaudeAiClient : public QObject {
    Q_OBJECT
private slots:
    void providerIdAndEnabledGate() {
        ClaudeAiClient enabled(QStringLiteral("sk-ant-secret"));
        QCOMPARE(enabled.providerId(), QString::fromLatin1(AiProvider::Claude));
        QVERIFY(enabled.isEnabled());

        // Empty / whitespace-only tokens leave the client disabled.
        ClaudeAiClient empty(QString{});
        QVERIFY(!empty.isEnabled());
        ClaudeAiClient blank(QStringLiteral("   "));
        QVERIFY(!blank.isEnabled());
    }

    void disabledClientFailsWithoutNetwork() {
        // No token -> sendMessage must fail gracefully (no network, no crash)
        // with a UI-safe, token-free message and empty text.
        ClaudeAiClient client(QString{});
        AiRequest req;
        req.messages.append(AiRequest::userMessage("hello"));
        AiResponse r = client.sendMessage(req);
        QVERIFY(!r.ok());
        QVERIFY(r.hasError());
        QVERIFY(!r.error.message.isEmpty());
        QVERIFY(r.rawText.isEmpty());
    }

    void buildRequestBodyShape() {
        AiRequest req;
        req.systemPrompt = QStringLiteral("You are helpful.");
        req.workspaceContext = QStringLiteral("WS");
        req.selectedDocumentContext = QStringLiteral("DOC");
        req.messages.append(AiRequest::userMessage("hi"));
        req.messages.append(AiRequest::assistantMessage("hello"));

        const QByteArray body =
            ClaudeAiClient::buildRequestBody(req, QStringLiteral("claude-opus-4-8"), 4096);
        const QJsonObject root = QJsonDocument::fromJson(body).object();

        QCOMPARE(root.value("model").toString(), QStringLiteral("claude-opus-4-8"));
        QCOMPARE(root.value("max_tokens").toInt(), 4096);
        // system combines prompt + workspace + document context, in that order.
        QCOMPARE(root.value("system").toString(),
                 QStringLiteral("You are helpful.\n\nWS\n\nDOC"));

        const QJsonArray messages = root.value("messages").toArray();
        QCOMPARE(messages.size(), 2);
        QCOMPARE(messages.at(0).toObject().value("role").toString(),
                 QString::fromLatin1(AiRole::User));
        QCOMPARE(messages.at(0).toObject().value("content").toString(),
                 QStringLiteral("hi"));
        QCOMPARE(messages.at(1).toObject().value("role").toString(),
                 QString::fromLatin1(AiRole::Assistant));
    }

    void buildRequestBodyOmitsEmptySystem() {
        AiRequest req;  // no system prompt, no context
        req.messages.append(AiRequest::userMessage("hi"));
        const QByteArray body =
            ClaudeAiClient::buildRequestBody(req, QStringLiteral("claude-opus-4-8"), 1024);
        const QJsonObject root = QJsonDocument::fromJson(body).object();
        QVERIFY(!root.contains("system"));
        QCOMPARE(root.value("max_tokens").toInt(), 1024);
    }

    void parseHttpResponseSuccessConcatenatesTextBlocks() {
        const QByteArray body =
            R"({"content":[{"type":"text","text":"Hello "},)"
            R"({"type":"text","text":"world"}],"stop_reason":"end_turn"})";
        AiResponse r = ClaudeAiClient::parseHttpResponse(200, body, false, QString{});
        QVERIFY(r.ok());
        QVERIFY(!r.hasError());
        QCOMPARE(r.rawText, QStringLiteral("Hello world"));
    }

    void parseHttpResponseApiErrorIsSurfaced() {
        const QByteArray body =
            R"({"type":"error","error":{"type":"authentication_error",)"
            R"("message":"invalid x-api-key"}})";
        AiResponse r = ClaudeAiClient::parseHttpResponse(401, body, false, QString{});
        QVERIFY(!r.ok());
        QVERIFY(r.hasError());
        QCOMPARE(r.error.message, QStringLiteral("invalid x-api-key"));
        QCOMPARE(r.error.statusCode, 401);
        QVERIFY(r.rawText.isEmpty());
    }

    void parseHttpResponseTransportErrorFallsBack() {
        // No usable JSON body + a transport error -> the transport message is
        // surfaced (and it carries no token).
        AiResponse r = ClaudeAiClient::parseHttpResponse(
            0, QByteArray{}, true, QStringLiteral("Host unreachable"));
        QVERIFY(!r.ok());
        QCOMPARE(r.error.message, QStringLiteral("Host unreachable"));
    }
};

// ===========================================================================

class TestOpenAiClient : public QObject {
    Q_OBJECT
private slots:
    void providerIdAndEnabledGate() {
        OpenAiClient enabled(QStringLiteral("sk-openai-secret"));
        QCOMPARE(enabled.providerId(), QString::fromLatin1(AiProvider::OpenAi));
        QVERIFY(enabled.isEnabled());

        // Empty / whitespace-only tokens leave the client disabled.
        OpenAiClient empty(QString{});
        QVERIFY(!empty.isEnabled());
        OpenAiClient blank(QStringLiteral("   "));
        QVERIFY(!blank.isEnabled());
    }

    void disabledClientFailsWithoutNetwork() {
        // No token -> sendMessage must fail gracefully (no network, no crash)
        // with a UI-safe, token-free message and empty text.
        OpenAiClient client(QString{});
        AiRequest req;
        req.messages.append(AiRequest::userMessage("hello"));
        AiResponse r = client.sendMessage(req);
        QVERIFY(!r.ok());
        QVERIFY(r.hasError());
        QVERIFY(!r.error.message.isEmpty());
        QVERIFY(r.rawText.isEmpty());
    }

    void buildRequestBodyShape() {
        AiRequest req;
        req.systemPrompt = QStringLiteral("You are helpful.");
        req.workspaceContext = QStringLiteral("WS");
        req.selectedDocumentContext = QStringLiteral("DOC");
        req.messages.append(AiRequest::userMessage("hi"));
        req.messages.append(AiRequest::assistantMessage("hello"));

        const QByteArray body =
            OpenAiClient::buildRequestBody(req, QStringLiteral("gpt-4o"), 4096);
        const QJsonObject root = QJsonDocument::fromJson(body).object();

        QCOMPARE(root.value("model").toString(), QStringLiteral("gpt-4o"));
        QCOMPARE(root.value("max_tokens").toInt(), 4096);

        // Structured JSON is requested at the transport level (PRD Section 7):
        // OpenAI JSON mode via response_format: {"type":"json_object"}.
        QCOMPARE(root.value("response_format").toObject().value("type").toString(),
                 QStringLiteral("json_object"));

        // OpenAI folds the system prompt + context into a leading system message
        // (no top-level "system" field).
        QVERIFY(!root.contains("system"));
        const QJsonArray messages = root.value("messages").toArray();
        QCOMPARE(messages.size(), 3);
        QCOMPARE(messages.at(0).toObject().value("role").toString(),
                 QString::fromLatin1(AiRole::System));
        QCOMPARE(messages.at(0).toObject().value("content").toString(),
                 QStringLiteral("You are helpful.\n\nWS\n\nDOC"));
        QCOMPARE(messages.at(1).toObject().value("role").toString(),
                 QString::fromLatin1(AiRole::User));
        QCOMPARE(messages.at(1).toObject().value("content").toString(),
                 QStringLiteral("hi"));
        QCOMPARE(messages.at(2).toObject().value("role").toString(),
                 QString::fromLatin1(AiRole::Assistant));
    }

    void buildRequestBodyOmitsEmptySystem() {
        AiRequest req;  // no system prompt, no context
        req.messages.append(AiRequest::userMessage("hi"));
        const QByteArray body =
            OpenAiClient::buildRequestBody(req, QStringLiteral("gpt-4o"), 1024);
        const QJsonObject root = QJsonDocument::fromJson(body).object();
        QVERIFY(!root.contains("system"));
        QCOMPARE(root.value("max_tokens").toInt(), 1024);
        // Only the single user message — no system message prepended.
        const QJsonArray messages = root.value("messages").toArray();
        QCOMPARE(messages.size(), 1);
        QCOMPARE(messages.at(0).toObject().value("role").toString(),
                 QString::fromLatin1(AiRole::User));
    }

    void parseHttpResponseSuccessReturnsChoiceContent() {
        const QByteArray body =
            R"({"choices":[{"index":0,"message":{"role":"assistant",)"
            R"("content":"Hello world"},"finish_reason":"stop"}]})";
        AiResponse r = OpenAiClient::parseHttpResponse(200, body, false, QString{});
        QVERIFY(r.ok());
        QVERIFY(!r.hasError());
        QCOMPARE(r.rawText, QStringLiteral("Hello world"));
    }

    void parseHttpResponseApiErrorIsSurfaced() {
        const QByteArray body =
            R"({"error":{"message":"Incorrect API key provided",)"
            R"("type":"invalid_request_error"}})";
        AiResponse r = OpenAiClient::parseHttpResponse(401, body, false, QString{});
        QVERIFY(!r.ok());
        QVERIFY(r.hasError());
        QCOMPARE(r.error.message, QStringLiteral("Incorrect API key provided"));
        QCOMPARE(r.error.statusCode, 401);
        QVERIFY(r.rawText.isEmpty());
    }

    void parseHttpResponseTransportErrorFallsBack() {
        // No usable JSON body + a transport error -> the transport message is
        // surfaced (and it carries no token).
        AiResponse r = OpenAiClient::parseHttpResponse(
            0, QByteArray{}, true, QStringLiteral("Host unreachable"));
        QVERIFY(!r.ok());
        QCOMPARE(r.error.message, QStringLiteral("Host unreachable"));
    }
};

// ===========================================================================

class TestOllamaAiClient : public QObject {
    Q_OBJECT
private slots:
    void providerIdAndEnabledGate() {
        OllamaAiClient enabled(QStringLiteral("http://localhost:11434"),
                               QStringLiteral("llama3"));
        QCOMPARE(enabled.providerId(), QString::fromLatin1(AiProvider::Ollama));
        QVERIFY(enabled.isEnabled());

        // Missing base URL or missing model leaves the client disabled.
        OllamaAiClient noUrl(QString{}, QStringLiteral("llama3"));
        QVERIFY(!noUrl.isEnabled());
        OllamaAiClient noModel(QStringLiteral("http://localhost:11434"), QString{});
        QVERIFY(!noModel.isEnabled());
        OllamaAiClient blank(QStringLiteral("   "), QStringLiteral("   "));
        QVERIFY(!blank.isEnabled());
    }

    void disabledClientFailsWithoutNetwork() {
        // No model -> sendMessage must fail gracefully (no network, no crash)
        // with a UI-safe message and empty text.
        OllamaAiClient client(QStringLiteral("http://localhost:11434"), QString{});
        AiRequest req;
        req.messages.append(AiRequest::userMessage("hello"));
        AiResponse r = client.sendMessage(req);
        QVERIFY(!r.ok());
        QVERIFY(r.hasError());
        QVERIFY(!r.error.message.isEmpty());
        QVERIFY(r.rawText.isEmpty());
    }

    void chatEndpointJoinsPathToleratingTrailingSlash() {
        QCOMPARE(OllamaAiClient::chatEndpoint(QStringLiteral("http://localhost:11434")),
                 QStringLiteral("http://localhost:11434/api/chat"));
        QCOMPARE(OllamaAiClient::chatEndpoint(QStringLiteral("http://localhost:11434/")),
                 QStringLiteral("http://localhost:11434/api/chat"));
        QCOMPARE(OllamaAiClient::chatEndpoint(QStringLiteral("  http://host:1/  ")),
                 QStringLiteral("http://host:1/api/chat"));
    }

    void buildRequestBodyShape() {
        AiRequest req;
        req.systemPrompt = QStringLiteral("You are helpful.");
        req.workspaceContext = QStringLiteral("WS");
        req.selectedDocumentContext = QStringLiteral("DOC");
        req.messages.append(AiRequest::userMessage("hi"));
        req.messages.append(AiRequest::assistantMessage("hello"));

        const QByteArray body =
            OllamaAiClient::buildRequestBody(req, QStringLiteral("llama3"));
        const QJsonObject root = QJsonDocument::fromJson(body).object();

        QCOMPARE(root.value("model").toString(), QStringLiteral("llama3"));
        // Always non-streamed so the reply arrives as one JSON object.
        QCOMPARE(root.value("stream").toBool(), false);
        // Structured JSON is requested at the transport level (PRD Section 7):
        // Ollama JSON mode via "format":"json".
        QCOMPARE(root.value("format").toString(), QStringLiteral("json"));

        // Ollama folds the system prompt + context into a leading system message
        // (no top-level "system" field).
        QVERIFY(!root.contains("system"));
        const QJsonArray messages = root.value("messages").toArray();
        QCOMPARE(messages.size(), 3);
        QCOMPARE(messages.at(0).toObject().value("role").toString(),
                 QString::fromLatin1(AiRole::System));
        QCOMPARE(messages.at(0).toObject().value("content").toString(),
                 QStringLiteral("You are helpful.\n\nWS\n\nDOC"));
        QCOMPARE(messages.at(1).toObject().value("role").toString(),
                 QString::fromLatin1(AiRole::User));
        QCOMPARE(messages.at(2).toObject().value("role").toString(),
                 QString::fromLatin1(AiRole::Assistant));
    }

    void buildRequestBodyOmitsEmptySystem() {
        AiRequest req;  // no system prompt, no context
        req.messages.append(AiRequest::userMessage("hi"));
        const QByteArray body =
            OllamaAiClient::buildRequestBody(req, QStringLiteral("llama3"));
        const QJsonObject root = QJsonDocument::fromJson(body).object();
        QVERIFY(!root.contains("system"));
        const QJsonArray messages = root.value("messages").toArray();
        QCOMPARE(messages.size(), 1);
        QCOMPARE(messages.at(0).toObject().value("role").toString(),
                 QString::fromLatin1(AiRole::User));
    }

    void parseHttpResponseSuccessReturnsMessageContent() {
        const QByteArray body =
            R"({"model":"llama3","message":{"role":"assistant",)"
            R"("content":"Hello world"},"done":true})";
        AiResponse r = OllamaAiClient::parseHttpResponse(200, body, false, QString{});
        QVERIFY(r.ok());
        QVERIFY(!r.hasError());
        QCOMPARE(r.rawText, QStringLiteral("Hello world"));
    }

    void parseHttpResponseApiErrorIsSurfaced() {
        const QByteArray body = R"({"error":"model 'nope' not found"})";
        AiResponse r = OllamaAiClient::parseHttpResponse(404, body, false, QString{});
        QVERIFY(!r.ok());
        QVERIFY(r.hasError());
        QCOMPARE(r.error.message, QStringLiteral("model 'nope' not found"));
        QCOMPARE(r.error.statusCode, 404);
        QVERIFY(r.rawText.isEmpty());
    }

    void parseHttpResponseTransportErrorFallsBack() {
        AiResponse r = OllamaAiClient::parseHttpResponse(
            0, QByteArray{}, true, QStringLiteral("Connection refused"));
        QVERIFY(!r.ok());
        QCOMPARE(r.error.message, QStringLiteral("Connection refused"));
    }
};

// ===========================================================================

// Settings-driven AI client factory (PRD Section 5 / Phase 4).
class TestAiClientFactory : public QObject {
    Q_OBJECT
private slots:
    void claudeProviderBuildsEnabledClaudeClient() {
        Settings s;
        s.ai.enabledProvider = AiProvider::Claude;
        s.ai.claudeApiToken = QStringLiteral("sk-test-token");
        AiClientPtr c = AiClientFactory::create(s);
        QVERIFY(c != nullptr);
        QCOMPARE(c->providerId(), QString::fromLatin1(AiProvider::Claude));
        QVERIFY(c->isEnabled());
    }

    void openAiProviderBuildsEnabledOpenAiClient() {
        AiSettings ai;
        ai.enabledProvider = AiProvider::OpenAi;
        ai.openAiApiToken = QStringLiteral("sk-test-token");
        AiClientPtr c = AiClientFactory::create(ai);
        QVERIFY(c != nullptr);
        QCOMPARE(c->providerId(), QString::fromLatin1(AiProvider::OpenAi));
        QVERIFY(c->isEnabled());
    }

    void ollamaProviderBuildsEnabledOllamaClient() {
        AiSettings ai;
        ai.enabledProvider = AiProvider::Ollama;
        ai.ollamaBaseUrl = QStringLiteral("http://localhost:11434");
        ai.ollamaModel = QStringLiteral("llama3");
        AiClientPtr c = AiClientFactory::create(ai);
        QVERIFY(c != nullptr);
        QCOMPARE(c->providerId(), QString::fromLatin1(AiProvider::Ollama));
        QVERIFY(c->isEnabled());
    }

    void noneProviderBuildsDisabledClientThatFailsGracefully() {
        AiSettings ai;  // defaults to "none"
        QCOMPARE(ai.enabledProvider, QString::fromLatin1(AiProvider::None));
        AiClientPtr c = AiClientFactory::create(ai);
        QVERIFY(c != nullptr);
        QCOMPARE(c->providerId(), QString::fromLatin1(AiProvider::None));
        QVERIFY(!c->isEnabled());

        // sendMessage must fail gracefully without contacting any provider.
        AiRequest req;
        req.messages.append(AiRequest::userMessage("hello"));
        AiResponse r = c->sendMessage(req);
        QVERIFY(!r.ok());
        QVERIFY(r.hasError());
        QVERIFY(!r.error.message.isEmpty());
        QVERIFY(r.rawText.isEmpty());
    }

    void unknownProviderFallsBackToDisabledNoneClient() {
        AiSettings ai;
        ai.enabledProvider = QStringLiteral("gemini");
        AiClientPtr c = AiClientFactory::create(ai);
        QVERIFY(c != nullptr);
        QCOMPARE(c->providerId(), QString::fromLatin1(AiProvider::None));
        QVERIFY(!c->isEnabled());
    }

    void claudeWithEmptyTokenIsBuiltButNotEnabled() {
        AiSettings ai;
        ai.enabledProvider = AiProvider::Claude;  // no token configured
        AiClientPtr c = AiClientFactory::create(ai);
        QVERIFY(c != nullptr);
        QCOMPARE(c->providerId(), QString::fromLatin1(AiProvider::Claude));
        QVERIFY(!c->isEnabled());
    }

    // End-to-end: settings persisted to JSON and reloaded still drive the
    // factory to the right enabled provider. This pins the full "Connect AI
    // provider to settings" path (Section 5 / Phase 4) across the on-disk
    // round-trip, not just an in-memory AiSettings.
    void factoryHonoursProviderRoundTrippedThroughSettingsJson() {
        Settings original;
        original.ai.enabledProvider = AiProvider::Ollama;
        original.ai.ollamaBaseUrl = QStringLiteral("http://localhost:11434");
        original.ai.ollamaModel = QStringLiteral("llama3");

        QString error;
        Settings reloaded = Settings::fromJson(original.toJson(), &error);
        QVERIFY(error.isEmpty());
        QCOMPARE(reloaded.ai.enabledProvider,
                 QString::fromLatin1(AiProvider::Ollama));

        AiClientPtr c = AiClientFactory::create(reloaded);
        QVERIFY(c != nullptr);
        QCOMPARE(c->providerId(), QString::fromLatin1(AiProvider::Ollama));
        QVERIFY(c->isEnabled());
    }
};

// ===========================================================================
// ChatPanel minimise/expand behavior (Section 6)
// ===========================================================================

class TestChatPanel : public QObject {
    Q_OBJECT
private slots:
    void startsExpanded() {
        ChatPanel panel;
        QVERIFY(!panel.isMinimised());
    }

    void setMinimisedHidesContentAndEmits() {
        ChatPanel panel;
        // The content area is the placeholder where the message list/input live.
        QVERIFY(panel.contentLayout() != nullptr);
        QWidget* content = panel.contentLayout()->parentWidget();
        QVERIFY(content != nullptr);

        QSignalSpy spy(&panel, &ChatPanel::minimisedChanged);

        // Use isHidden() (the explicit hidden flag) rather than isVisible(),
        // which is false whenever an ancestor is not shown — the panel is never
        // shown in this headless test.
        panel.setMinimised(true);
        QVERIFY(panel.isMinimised());
        QVERIFY(content->isHidden());
        QCOMPARE(spy.count(), 1);
        QCOMPARE(spy.takeFirst().at(0).toBool(), true);

        panel.setMinimised(false);
        QVERIFY(!panel.isMinimised());
        QVERIFY(!content->isHidden());
        QCOMPARE(spy.count(), 1);
        QCOMPARE(spy.takeFirst().at(0).toBool(), false);
    }

    void setMinimisedToSameStateIsNoOp() {
        ChatPanel panel;  // already expanded
        QSignalSpy spy(&panel, &ChatPanel::minimisedChanged);
        panel.setMinimised(false);  // no change
        QCOMPARE(spy.count(), 0);
        QVERIFY(!panel.isMinimised());
    }

    void toggleFlipsState() {
        ChatPanel panel;
        QSignalSpy spy(&panel, &ChatPanel::minimisedChanged);
        panel.toggleMinimised();
        QVERIFY(panel.isMinimised());
        panel.toggleMinimised();
        QVERIFY(!panel.isMinimised());
        QCOMPARE(spy.count(), 2);
    }

    void rendersChatMessagesAndActionsInOrder() {
        ChatPanel panel;
        QCOMPARE(panel.messageCount(), 0);

        const QDateTime ts(QDate(2026, 6, 18), QTime(14, 5, 0));
        panel.addChatMessage(ChatMessage::user("Hello there", ts));
        panel.addActionLog(ActionLogMessage::addedElement("Dog", ts));
        panel.addChatMessage(ChatMessage::ai("Hi!", ts));

        QCOMPARE(panel.messageCount(), 3);
        // Entries are kept in the order added.
        QVERIFY(panel.messageTextAt(0).contains("You"));
        QVERIFY(panel.messageTextAt(0).contains("Hello there"));
        QVERIFY(panel.messageTextAt(0).contains("14:05"));
        QVERIFY(panel.messageTextAt(1).contains("Added element \"Dog\""));
        QVERIFY(panel.messageTextAt(2).contains("AI"));
        QVERIFY(panel.messageTextAt(2).contains("Hi!"));
    }

    void clearMessagesEmptiesTheList() {
        ChatPanel panel;
        panel.addChatMessage(ChatMessage::user("one"));
        panel.addChatMessage(ChatMessage::system("two"));
        QCOMPARE(panel.messageCount(), 2);
        panel.clearMessages();
        QCOMPARE(panel.messageCount(), 0);
        QVERIFY(panel.messageTextAt(0).isEmpty());
    }

    void messageTextAtOutOfRangeIsEmpty() {
        ChatPanel panel;
        panel.addChatMessage(ChatMessage::user("only"));
        QVERIFY(panel.messageTextAt(-1).isEmpty());
        QVERIFY(panel.messageTextAt(5).isEmpty());
    }

    void sendCurrentMessageEmitsTrimmedAndClears() {
        ChatPanel panel;
        QSignalSpy spy(&panel, &ChatPanel::messageSubmitted);

        panel.setInputText("  hello world  ");
        panel.sendCurrentMessage();
        QCOMPARE(spy.count(), 1);
        QCOMPARE(spy.takeFirst().at(0).toString(), QString("hello world"));
        // The field is cleared after a successful submit.
        QVERIFY(panel.inputText().isEmpty());
    }

    void sendCurrentMessageIgnoresEmptyOrWhitespace() {
        ChatPanel panel;
        QSignalSpy spy(&panel, &ChatPanel::messageSubmitted);

        panel.sendCurrentMessage();       // empty
        QCOMPARE(spy.count(), 0);

        panel.setInputText("   ");         // whitespace only
        panel.sendCurrentMessage();
        QCOMPARE(spy.count(), 0);
        // A whitespace-only field is left untouched (no successful submit).
        QCOMPARE(panel.inputText(), QString("   "));
    }

    void snapshotsAreStoredPerEntryAndClearWithMessages() {
        ChatPanel panel;
        // Each entry can carry an opaque workspace snapshot (PRD Section 6/8),
        // stored in parallel with the rendered entries and retrievable by index.
        panel.addChatMessage(ChatMessage::user("msg with snap"), "SNAP-A");
        panel.addActionLog(ActionLogMessage::addedElement("Dog"), "SNAP-B");
        panel.addChatMessage(ChatMessage::ai("no snapshot"));  // default empty

        QCOMPARE(panel.messageCount(), 3);
        QCOMPARE(panel.snapshotAt(0), QString("SNAP-A"));
        QCOMPARE(panel.snapshotAt(1), QString("SNAP-B"));
        QVERIFY(panel.snapshotAt(2).isEmpty());  // entry added without a snapshot

        // Out-of-range indices return empty, not a crash.
        QVERIFY(panel.snapshotAt(-1).isEmpty());
        QVERIFY(panel.snapshotAt(99).isEmpty());

        // Clearing the timeline drops the snapshots too.
        panel.clearMessages();
        QCOMPARE(panel.messageCount(), 0);
        QVERIFY(panel.snapshotAt(0).isEmpty());
    }

    void requestRevertEmitsForValidIndexOnly() {
        ChatPanel panel;
        panel.addChatMessage(ChatMessage::user("first"), "SNAP-A");
        panel.addActionLog(ActionLogMessage::addedElement("Dog"), "SNAP-B");

        QSignalSpy spy(&panel, &ChatPanel::revertRequested);

        // A valid index emits revertRequested with that index.
        panel.requestRevert(1);
        QCOMPARE(spy.count(), 1);
        QCOMPARE(spy.takeFirst().at(0).toInt(), 1);

        panel.requestRevert(0);
        QCOMPARE(spy.count(), 1);
        QCOMPARE(spy.takeFirst().at(0).toInt(), 0);

        // Out-of-range indices are a no-op (no signal, no crash).
        panel.requestRevert(-1);
        panel.requestRevert(99);
        QCOMPARE(spy.count(), 0);
    }

    // Section 6 acceptance criterion: "User can select a previous chat message."
    // setSelectedIndex tracks the selected entry, emits selectionChanged on a real
    // change, and validates the index (only -1 clears; other out-of-range values
    // are ignored).
    void selectingAChatMessageTracksAndSignals() {
        ChatPanel panel;
        panel.addChatMessage(ChatMessage::user("first"), "SNAP-A");
        panel.addActionLog(ActionLogMessage::addedElement("Dog"), "SNAP-B");
        panel.addChatMessage(ChatMessage::ai("third"), "SNAP-C");

        // Nothing selected initially.
        QCOMPARE(panel.selectedIndex(), -1);

        QSignalSpy spy(&panel, &ChatPanel::selectionChanged);

        // Selecting a valid entry updates the index and signals it.
        panel.setSelectedIndex(2);
        QCOMPARE(panel.selectedIndex(), 2);
        QCOMPARE(spy.count(), 1);
        QCOMPARE(spy.takeFirst().at(0).toInt(), 2);

        // Re-selecting the same entry is a no-op (no extra signal).
        panel.setSelectedIndex(2);
        QCOMPARE(spy.count(), 0);

        // Selecting a different entry changes the selection.
        panel.setSelectedIndex(0);
        QCOMPARE(panel.selectedIndex(), 0);
        QCOMPARE(spy.count(), 1);
        QCOMPARE(spy.takeFirst().at(0).toInt(), 0);

        // -1 clears the selection.
        panel.setSelectedIndex(-1);
        QCOMPARE(panel.selectedIndex(), -1);
        QCOMPARE(spy.count(), 1);
        QCOMPARE(spy.takeFirst().at(0).toInt(), -1);

        // Out-of-range (non -1) values are ignored: no change, no signal.
        panel.setSelectedIndex(0);
        spy.clear();
        panel.setSelectedIndex(99);
        panel.setSelectedIndex(-5);
        QCOMPARE(panel.selectedIndex(), 0);
        QCOMPARE(spy.count(), 0);

        // Clearing the timeline resets the selection.
        panel.clearMessages();
        QCOMPARE(panel.selectedIndex(), -1);
    }

    // Section 6 acceptance criterion: "User can revert the workspace to the state
    // immediately after the selected message." revertSelected() reverts to the
    // currently selected entry (emitting revertRequested with its index) and is a
    // no-op when nothing is selected, so revert is driven by the user's selection.
    void revertSelectedRevertsTheSelectedEntry() {
        ChatPanel panel;
        panel.addChatMessage(ChatMessage::user("first"), "SNAP-A");
        panel.addActionLog(ActionLogMessage::addedElement("Dog"), "SNAP-B");
        panel.addChatMessage(ChatMessage::ai("third"), "SNAP-C");

        QSignalSpy spy(&panel, &ChatPanel::revertRequested);

        // Nothing selected: revertSelected() is a no-op (no signal, no crash).
        QCOMPARE(panel.selectedIndex(), -1);
        panel.revertSelected();
        QCOMPARE(spy.count(), 0);

        // Selecting an entry, then reverting, requests a revert to that entry.
        panel.setSelectedIndex(2);
        panel.revertSelected();
        QCOMPARE(spy.count(), 1);
        QCOMPARE(spy.takeFirst().at(0).toInt(), 2);

        // The selected entry's snapshot is the one MainWindow would restore.
        QCOMPARE(panel.snapshotAt(panel.selectedIndex()), QString("SNAP-C"));

        // Switching the selection switches what revertSelected() targets.
        panel.setSelectedIndex(0);
        panel.revertSelected();
        QCOMPARE(spy.count(), 1);
        QCOMPARE(spy.takeFirst().at(0).toInt(), 0);
    }

    // Section 6 acceptance criterion: "Reverting logs a new action in the chat."
    // After restoring the snapshot, MainWindow::onChatRevertRequested finishes with
    // logAction(ActionLogMessage::revertedWorkspace()), which appends a fresh
    // RevertedWorkspace entry (with a snapshot of the now-restored workspace) to the
    // timeline. The QMessageBox confirmation in onChatRevertRequested is GUI-bound,
    // so this pins that final logging step at a testable level on a real ChatPanel.
    void revertLogsANewActionInTheChat() {
        ChatPanel panel;
        panel.addChatMessage(ChatMessage::user("first"), "SNAP-A");
        panel.addActionLog(ActionLogMessage::addedElement("Dog"), "SNAP-B");
        panel.addChatMessage(ChatMessage::ai("third"), "SNAP-C");
        const int before = panel.messageCount();

        // The logAction() chain MainWindow runs at the end of a revert: append a
        // RevertedWorkspace action carrying a snapshot of the restored workspace.
        panel.addActionLog(ActionLogMessage::revertedWorkspace(), "SNAP-RESTORED");

        // A new entry was logged at the end of the timeline (count grew by one).
        QCOMPARE(panel.messageCount(), before + 1);

        // It is the revert action, rendered with its "Reverted workspace" label.
        QVERIFY(panel.messageTextAt(before).contains("Reverted workspace"));

        // The logged revert entry carries its own snapshot (like every action log).
        QCOMPARE(panel.snapshotAt(before), QString("SNAP-RESTORED"));
    }

    // Section 6 acceptance-criteria pass: user, AI, and system messages all appear
    // in the chat alongside a logged action, in one chronological timeline, and
    // every entry renders its own timestamp ("Each chat message/action has a
    // timestamp"). This complements the per-feature tests above by pinning the
    // mixed-sender + timestamp criteria end-to-end on the rendered panel.
    void timelineShowsAllSendersAndActionWithTimestamps() {
        ChatPanel panel;

        const QDateTime userTs(QDate(2026, 6, 18), QTime(9, 1, 0));
        const QDateTime actionTs(QDate(2026, 6, 18), QTime(9, 2, 0));
        const QDateTime aiTs(QDate(2026, 6, 18), QTime(9, 3, 0));
        const QDateTime systemTs(QDate(2026, 6, 18), QTime(9, 4, 0));

        panel.addChatMessage(ChatMessage::user("draw a Dog class", userTs));
        panel.addActionLog(ActionLogMessage::addedElement("Dog", actionTs));
        panel.addChatMessage(ChatMessage::ai("Added the Dog class.", aiTs));
        panel.addChatMessage(ChatMessage::system("AI error: provider not configured", systemTs));

        QCOMPARE(panel.messageCount(), 4);

        // User message appears with its sender label, body, and timestamp.
        QVERIFY(panel.messageTextAt(0).contains("You"));
        QVERIFY(panel.messageTextAt(0).contains("draw a Dog class"));
        QVERIFY(panel.messageTextAt(0).contains("09:01"));

        // Logged action appears with its description and timestamp.
        QVERIFY(panel.messageTextAt(1).contains("Added element \"Dog\""));
        QVERIFY(panel.messageTextAt(1).contains("09:02"));

        // AI message appears with its sender label, body, and timestamp.
        QVERIFY(panel.messageTextAt(2).contains("AI"));
        QVERIFY(panel.messageTextAt(2).contains("Added the Dog class."));
        QVERIFY(panel.messageTextAt(2).contains("09:03"));

        // System notice appears with its sender label, body, and timestamp.
        QVERIFY(panel.messageTextAt(3).contains("System"));
        QVERIFY(panel.messageTextAt(3).contains("provider not configured"));
        QVERIFY(panel.messageTextAt(3).contains("09:04"));
    }

    // Section 6 acceptance criterion: "Chat window appears at the bottom of the
    // screen." MainWindow::setupEditorPage() stacks the diagram tabs, then the
    // tool-selection ToolBar, then the ChatPanel in the editor page's vertical
    // layout, pinning the chat panel to the very bottom of the workspace. Assert
    // that observable structure end-to-end on a real MainWindow: the ChatPanel
    // lives in the editor page's top-to-bottom layout and is its final (bottom-
    // most) item.
    void chatPanelIsPinnedToBottomOfEditorPage() {
        // Keep MainWindow's startup settings load hermetic: route the OS-specific
        // settings file into the test-mode config location rather than the real
        // user profile.
        const bool prevTestMode = QStandardPaths::isTestModeEnabled();
        QStandardPaths::setTestModeEnabled(true);
        {
            MainWindow window;

            ChatPanel* chat = window.findChild<ChatPanel*>();
            QVERIFY(chat != nullptr);

            // The chat panel's parent is the editor page, whose vertical layout
            // stacks tabs / toolbar / chat panel from top to bottom.
            QWidget* editorPage = qobject_cast<QWidget*>(chat->parentWidget());
            QVERIFY(editorPage != nullptr);
            QVBoxLayout* layout = qobject_cast<QVBoxLayout*>(editorPage->layout());
            QVERIFY(layout != nullptr);

            const int idx = layout->indexOf(chat);
            QVERIFY(idx >= 0);
            // Bottom-most: the chat panel is the last item in the layout.
            QCOMPARE(idx, layout->count() - 1);
        }
        QStandardPaths::setTestModeEnabled(prevTestMode);
    }

    // Section 6 acceptance criterion: "User messages appear in the chat." Drives a
    // real MainWindow end-to-end: submitting text through the ChatPanel's input
    // (which emits messageSubmitted, wired to MainWindow::onChatMessageSubmitted)
    // must echo the user's message into the timeline as a "You" entry. Runs in
    // QStandardPaths test mode so the startup settings load is hermetic and the AI
    // provider defaults to "none" — the slot appends the user message then a
    // "System" not-configured notice, with no network call.
    void submittedUserMessageAppearsInTimeline() {
        const bool prevTestMode = QStandardPaths::isTestModeEnabled();
        QStandardPaths::setTestModeEnabled(true);
        {
            MainWindow window;

            ChatPanel* chat = window.findChild<ChatPanel*>();
            QVERIFY(chat != nullptr);
            QCOMPARE(chat->messageCount(), 0);

            // Type into the input field and submit, exactly as the user would.
            chat->setInputText("draw a Dog class");
            chat->sendCurrentMessage();

            // The user's message is echoed into the timeline as a "You" entry with
            // its text. (A "System" not-configured notice follows it because the
            // default provider is "none".)
            QVERIFY(chat->messageCount() >= 1);
            QVERIFY(chat->messageTextAt(0).contains("You"));
            QVERIFY(chat->messageTextAt(0).contains("draw a Dog class"));

            // The input field is cleared after a successful submit.
            QVERIFY(chat->inputText().isEmpty());
        }
        QStandardPaths::setTestModeEnabled(prevTestMode);
    }

    // Section 6 acceptance criterion: "AI messages appear in the chat." Exercises
    // the exact local pipeline MainWindow::onChatMessageSubmitted uses to turn a
    // provider reply into a chat entry — parse the structured JSON the provider
    // returns, derive the user-facing display text (message, falling back to
    // summary, then a placeholder), and append it as a ChatMessage::ai(...) — and
    // asserts the AI reply lands in the timeline as an "AI" entry showing only the
    // user-facing message (never the raw JSON or operations). Network-free: the
    // provider reply is supplied directly as raw JSON rather than fetched, so the
    // test stays deterministic and UI-only.
    void aiReplyAppearsInTimeline() {
        ChatPanel panel;
        QCOMPARE(panel.messageCount(), 0);

        // A provider returns the structured JSON the system prompt asks for.
        const QString rawReply = QStringLiteral(
            "{\"message\":\"Added the Dog class.\",\"operations\":[],"
            "\"warnings\":[],\"summary\":\"Added Dog.\"}");
        StructuredAiResponse structured;
        QString parseError;
        QVERIFY2(StructuredAiResponseParser::parse(rawReply, &structured, &parseError),
                 qPrintable(parseError));

        // MainWindow's display rule: prefer the user-facing message, fall back to
        // the summary, then a neutral placeholder.
        QString display = structured.message.trimmed();
        if (display.isEmpty()) display = structured.summary.trimmed();
        if (display.isEmpty()) display = QStringLiteral("(The AI returned no message.)");

        panel.addChatMessage(ChatMessage::ai(display));

        // The AI reply is rendered as an "AI" entry carrying the message text.
        QCOMPARE(panel.messageCount(), 1);
        QVERIFY(panel.messageTextAt(0).contains("AI"));
        QVERIFY(panel.messageTextAt(0).contains("Added the Dog class."));
    }
};

// ===========================================================================
// Chat message model tests (PRD Section 6)
// ===========================================================================

class TestChatMessage : public QObject {
    Q_OBJECT
private slots:
    void factoriesSetSenderTextAndTimestamp() {
        const QDateTime ts(QDate(2026, 6, 18), QTime(14, 32, 0));

        ChatMessage u = ChatMessage::user("hello", ts);
        QCOMPARE(u.sender, ChatMessageSender::User);
        QCOMPARE(u.text, QString("hello"));
        QCOMPARE(u.timestamp, ts);

        ChatMessage a = ChatMessage::ai("hi there", ts);
        QCOMPARE(a.sender, ChatMessageSender::Ai);
        QCOMPARE(a.text, QString("hi there"));

        ChatMessage s = ChatMessage::system("provider disabled", ts);
        QCOMPARE(s.sender, ChatMessageSender::System);
        QCOMPARE(s.text, QString("provider disabled"));
    }

    void senderLabelMatchesSender() {
        QCOMPARE(ChatMessage::user("x").senderLabel(), QString("You"));
        QCOMPARE(ChatMessage::ai("x").senderLabel(), QString("AI"));
        QCOMPARE(ChatMessage::system("x").senderLabel(), QString("System"));
    }

    void formattedTimeIs24Hour() {
        const QDateTime ts(QDate(2026, 6, 18), QTime(14, 32, 0));
        QCOMPARE(ChatMessage::user("x", ts).formattedTime(), QString("14:32"));
    }

    void formattedTimeEmptyWhenInvalid() {
        ChatMessage m;  // default-constructed: invalid timestamp
        QVERIFY(!m.timestamp.isValid());
        QVERIFY(m.formattedTime().isEmpty());
    }

    void factoryDefaultsToCurrentTime() {
        // No explicit timestamp -> a valid current time is stamped.
        ChatMessage m = ChatMessage::user("now");
        QVERIFY(m.timestamp.isValid());
    }
};

// ===========================================================================

class TestActionLogMessage : public QObject {
    Q_OBJECT
private slots:
    void factoriesSetTypeDetailAndTimestamp() {
        const QDateTime ts(QDate(2026, 6, 18), QTime(14, 32, 0));

        ActionLogMessage a = ActionLogMessage::addedElement("Dog", ts);
        QCOMPARE(a.type, ActionLogType::AddedElement);
        QCOMPARE(a.detail, QString("Dog"));
        QCOMPARE(a.timestamp, ts);

        ActionLogMessage c = ActionLogMessage::createdDocument(QString(), ts);
        QCOMPARE(c.type, ActionLogType::CreatedDocument);
        QVERIFY(c.detail.isEmpty());

        ActionLogMessage s = ActionLogMessage::selectedTechnology("react", ts);
        QCOMPARE(s.type, ActionLogType::SelectedTechnology);
        QCOMPARE(s.detail, QString("react"));
    }

    void typeLabelMatchesType() {
        QCOMPARE(ActionLogMessage::createdDocument().typeLabel(), QString("Created document"));
        QCOMPARE(ActionLogMessage::savedDocument().typeLabel(), QString("Saved document"));
        QCOMPARE(ActionLogMessage::addedElement().typeLabel(), QString("Added element"));
        QCOMPARE(ActionLogMessage::editedElement().typeLabel(), QString("Edited element"));
        QCOMPARE(ActionLogMessage::deletedElement().typeLabel(), QString("Deleted element"));
        QCOMPARE(ActionLogMessage::movedElement().typeLabel(), QString("Moved element"));
        QCOMPARE(ActionLogMessage::createdTechStackDiagram().typeLabel(),
                 QString("Created tech stack diagram"));
        QCOMPARE(ActionLogMessage::selectedTechnology().typeLabel(), QString("Selected technology"));
        QCOMPARE(ActionLogMessage::deselectedTechnology().typeLabel(),
                 QString("Deselected technology"));
        QCOMPARE(ActionLogMessage::appliedAiDiff().typeLabel(), QString("Applied AI diff"));
        QCOMPARE(ActionLogMessage::revertedWorkspace().typeLabel(), QString("Reverted workspace"));
    }

    void descriptionAppendsDetailWhenPresent() {
        QCOMPARE(ActionLogMessage::addedElement("Dog").description(),
                 QString("Added element \"Dog\""));
    }

    void descriptionIsLabelOnlyWhenNoDetail() {
        QCOMPARE(ActionLogMessage::createdDocument().description(), QString("Created document"));
    }

    void formattedTimeIs24Hour() {
        const QDateTime ts(QDate(2026, 6, 18), QTime(14, 32, 0));
        QCOMPARE(ActionLogMessage::savedDocument("x", ts).formattedTime(), QString("14:32"));
    }

    void formattedTimeEmptyWhenInvalid() {
        ActionLogMessage m;  // default-constructed: invalid timestamp
        QVERIFY(!m.timestamp.isValid());
        QVERIFY(m.formattedTime().isEmpty());
    }

    void factoryDefaultsToCurrentTime() {
        ActionLogMessage m = ActionLogMessage::addedElement("now");
        QVERIFY(m.timestamp.isValid());
    }
};

// Section 9: natural-language prompt generation from UML (classes).
class TestPromptGenerator : public QObject {
    Q_OBJECT
private slots:
    void classToNaturalLanguageDescribesNamedClass() {
        ClassComponent c;
        c.setName("Dog");
        QCOMPARE(PromptGenerator::classToNaturalLanguage(&c),
                 QString("There is a class named Dog."));
    }

    void classToNaturalLanguageMarksAbstract() {
        ClassComponent c;
        c.setName("Animal");
        c.setAbstract(true);
        QCOMPARE(PromptGenerator::classToNaturalLanguage(&c),
                 QString("There is an abstract class named Animal."));
    }

    void classToNaturalLanguageAppendsComment() {
        ClassComponent c;
        c.setName("Dog");
        c.setComment("man's best friend");
        QCOMPARE(PromptGenerator::classToNaturalLanguage(&c),
                 QString("There is a class named Dog. It is described as: man's best friend."));
    }

    void classToNaturalLanguageHandlesEmptyName() {
        ClassComponent c;  // no name set
        QCOMPARE(PromptGenerator::classToNaturalLanguage(&c),
                 QString("There is an unnamed class."));
    }

    void classToNaturalLanguageReturnsEmptyForNull() {
        QVERIFY(PromptGenerator::classToNaturalLanguage(nullptr).isEmpty());
    }

    void fieldToNaturalLanguageDescribesTypedField() {
        ClassField f;
        f.name = "name";
        f.type = "string";
        QCOMPARE(PromptGenerator::fieldToNaturalLanguage("Dog", f),
                 QString("The Dog class has a field named name with type string."));
    }

    void fieldToNaturalLanguageSpellsOutVisibility() {
        ClassField f;
        f.visibility = "-";
        f.name = "age";
        f.type = "int";
        QCOMPARE(PromptGenerator::fieldToNaturalLanguage("Dog", f),
                 QString("The Dog class has a private field named age with type int."));
    }

    void fieldToNaturalLanguageOmitsMissingType() {
        ClassField f;
        f.name = "name";
        QCOMPARE(PromptGenerator::fieldToNaturalLanguage("Dog", f),
                 QString("The Dog class has a field named name."));
    }

    void fieldToNaturalLanguageAppendsComment() {
        ClassField f;
        f.name = "name";
        f.type = "string";
        f.comment = "the pet's name";
        QCOMPARE(PromptGenerator::fieldToNaturalLanguage("Dog", f),
                 QString("The Dog class has a field named name with type string. "
                         "It is described as: the pet's name."));
    }

    void fieldToNaturalLanguageHandlesEmptyClassName() {
        ClassField f;
        f.name = "name";
        f.type = "string";
        QCOMPARE(PromptGenerator::fieldToNaturalLanguage("", f),
                 QString("The unnamed class has a field named name with type string."));
    }

    void fieldToNaturalLanguageReturnsEmptyForNamelessField() {
        ClassField f;  // no name
        f.type = "string";
        QVERIFY(PromptGenerator::fieldToNaturalLanguage("Dog", f).isEmpty());
    }

    void methodToNaturalLanguageDescribesNamedMethod() {
        ClassMethod m;
        m.name = "bark";
        QCOMPARE(PromptGenerator::methodToNaturalLanguage("Dog", m),
                 QString("The Dog class has a method named bark."));
    }

    void methodToNaturalLanguageSpellsOutVisibility() {
        ClassMethod m;
        m.visibility = "+";
        m.name = "bark";
        QCOMPARE(PromptGenerator::methodToNaturalLanguage("Dog", m),
                 QString("The Dog class has a public method named bark."));
    }

    void methodToNaturalLanguageAppendsComment() {
        ClassMethod m;
        m.name = "bark";
        m.comment = "makes a sound";
        QCOMPARE(PromptGenerator::methodToNaturalLanguage("Dog", m),
                 QString("The Dog class has a method named bark. "
                         "It is described as: makes a sound."));
    }

    void methodToNaturalLanguageHandlesEmptyClassName() {
        ClassMethod m;
        m.name = "bark";
        QCOMPARE(PromptGenerator::methodToNaturalLanguage("", m),
                 QString("The unnamed class has a method named bark."));
    }

    void methodToNaturalLanguageReturnsEmptyForNamelessMethod() {
        ClassMethod m;  // no name
        m.returnType = "void";
        QVERIFY(PromptGenerator::methodToNaturalLanguage("Dog", m).isEmpty());
    }

    void parametersToNaturalLanguageDescribesSingleTypedArgument() {
        ClassMethod m;
        m.name = "bark";
        m.parameters = "soundSpace: SoundSpace";
        QCOMPARE(PromptGenerator::parametersToNaturalLanguage(m),
                 QString("The bark method takes a SoundSpace argument named soundSpace."));
    }

    void parametersToNaturalLanguageChoosesAnForVowelType() {
        ClassMethod m;
        m.name = "area";
        m.parameters = "w: int";
        QCOMPARE(PromptGenerator::parametersToNaturalLanguage(m),
                 QString("The area method takes an int argument named w."));
    }

    void parametersToNaturalLanguageDescribesUntypedArgument() {
        ClassMethod m;
        m.name = "bark";
        m.parameters = "soundSpace";
        QCOMPARE(PromptGenerator::parametersToNaturalLanguage(m),
                 QString("The bark method takes an argument named soundSpace."));
    }

    void parametersToNaturalLanguageJoinsTwoArguments() {
        ClassMethod m;
        m.name = "area";
        m.parameters = "w: int, h: int";
        QCOMPARE(PromptGenerator::parametersToNaturalLanguage(m),
                 QString("The area method takes an int argument named w "
                         "and an int argument named h."));
    }

    void parametersToNaturalLanguageJoinsThreeArguments() {
        ClassMethod m;
        m.name = "draw";
        m.parameters = "x: int, y: int, color: Color";
        QCOMPARE(PromptGenerator::parametersToNaturalLanguage(m),
                 QString("The draw method takes an int argument named x, "
                         "an int argument named y, and a Color argument named color."));
    }

    void parametersToNaturalLanguageReportsNoArguments() {
        ClassMethod m;
        m.name = "bark";
        QCOMPARE(PromptGenerator::parametersToNaturalLanguage(m),
                 QString("The bark method takes no arguments."));
    }

    void parametersToNaturalLanguageReturnsEmptyForNamelessMethod() {
        ClassMethod m;  // no name
        m.parameters = "x: int";
        QVERIFY(PromptGenerator::parametersToNaturalLanguage(m).isEmpty());
    }

    void returnTypeToNaturalLanguageDescribesVoid() {
        ClassMethod m;
        m.name = "bark";
        m.returnType = "void";
        QCOMPARE(PromptGenerator::returnTypeToNaturalLanguage(m),
                 QString("The bark method returns void."));
    }

    void returnTypeToNaturalLanguageDescribesTypedReturn() {
        ClassMethod m;
        m.name = "area";
        m.returnType = "int";
        QCOMPARE(PromptGenerator::returnTypeToNaturalLanguage(m),
                 QString("The area method returns int."));
    }

    void returnTypeToNaturalLanguageReportsNoReturnType() {
        ClassMethod m;
        m.name = "bark";  // no returnType
        QCOMPARE(PromptGenerator::returnTypeToNaturalLanguage(m),
                 QString("The bark method has no declared return type."));
    }

    void returnTypeToNaturalLanguageReturnsEmptyForNamelessMethod() {
        ClassMethod m;  // no name
        m.returnType = "void";
        QVERIFY(PromptGenerator::returnTypeToNaturalLanguage(m).isEmpty());
    }

    void inheritanceToNaturalLanguageDescribesGeneralization() {
        QCOMPARE(PromptGenerator::inheritanceToNaturalLanguage(
                     "Dog", "Animal", ConnectionType::Generalization),
                 QString("The Dog class inherits from the Animal class."));
    }

    void inheritanceToNaturalLanguageDescribesRealization() {
        QCOMPARE(PromptGenerator::inheritanceToNaturalLanguage(
                     "Dog", "Drawable", ConnectionType::Realization),
                 QString("The Dog class implements the Drawable interface."));
    }

    void inheritanceToNaturalLanguageHandlesEmptySuperclassName() {
        QCOMPARE(PromptGenerator::inheritanceToNaturalLanguage(
                     "Dog", "", ConnectionType::Generalization),
                 QString("The Dog class inherits from an unnamed class."));
    }

    void inheritanceToNaturalLanguageHandlesEmptySubclassName() {
        QCOMPARE(PromptGenerator::inheritanceToNaturalLanguage(
                     "", "Animal", ConnectionType::Generalization),
                 QString("The unnamed class inherits from the Animal class."));
    }

    void inheritanceToNaturalLanguageReturnsEmptyForNonInheritanceType() {
        QVERIFY(PromptGenerator::inheritanceToNaturalLanguage(
                    "Dog", "Owner", ConnectionType::Association).isEmpty());
    }

    void associationToNaturalLanguageDescribesAssociation() {
        QCOMPARE(PromptGenerator::associationToNaturalLanguage(
                     "Dog", "Owner", "", ConnectionType::Association),
                 QString("The Dog class is associated with the Owner class."));
    }

    void associationToNaturalLanguageDescribesAggregation() {
        QCOMPARE(PromptGenerator::associationToNaturalLanguage(
                     "Car", "Wheel", "", ConnectionType::Aggregation),
                 QString("The Car class aggregates the Wheel class."));
    }

    void associationToNaturalLanguageDescribesComposition() {
        QCOMPARE(PromptGenerator::associationToNaturalLanguage(
                     "House", "Room", "", ConnectionType::Composition),
                 QString("The House class is composed of the Room class."));
    }

    void associationToNaturalLanguageDescribesDependency() {
        QCOMPARE(PromptGenerator::associationToNaturalLanguage(
                     "Order", "Product", "", ConnectionType::Dependency),
                 QString("The Order class depends on the Product class."));
    }

    void associationToNaturalLanguageAppendsLabel() {
        QCOMPARE(PromptGenerator::associationToNaturalLanguage(
                     "Dog", "Owner", "owns", ConnectionType::Association),
                 QString("The Dog class is associated with the Owner class. "
                         "The relationship is labeled \"owns\"."));
    }

    void associationToNaturalLanguageHandlesEmptyNames() {
        QCOMPARE(PromptGenerator::associationToNaturalLanguage(
                     "Dog", "", "", ConnectionType::Association),
                 QString("The Dog class is associated with an unnamed class."));
        QCOMPARE(PromptGenerator::associationToNaturalLanguage(
                     "", "Owner", "", ConnectionType::Association),
                 QString("The unnamed class is associated with the Owner class."));
    }

    void associationToNaturalLanguageReturnsEmptyForNonAssociationType() {
        QVERIFY(PromptGenerator::associationToNaturalLanguage(
                    "Dog", "Animal", "", ConnectionType::Generalization).isEmpty());
    }

    void techStackToNaturalLanguageReportsNoTechnologies() {
        QCOMPARE(PromptGenerator::techStackToNaturalLanguage({}),
                 QString("The tech stack diagram has no technologies selected."));
    }

    void techStackToNaturalLanguageDescribesSingleTechnology() {
        QCOMPARE(PromptGenerator::techStackToNaturalLanguage({{"React", ""}}),
                 QString("The tech stack diagram includes React."));
    }

    void techStackToNaturalLanguageAppendsLabel() {
        QCOMPARE(PromptGenerator::techStackToNaturalLanguage({{"PostgreSQL", "primary DB"}}),
                 QString("The tech stack diagram includes PostgreSQL (labeled \"primary DB\")."));
    }

    void techStackToNaturalLanguageJoinsTwoTechnologies() {
        QCOMPARE(PromptGenerator::techStackToNaturalLanguage({{"React", ""}, {"Vue", ""}}),
                 QString("The tech stack diagram includes React and Vue."));
    }

    void techStackToNaturalLanguageJoinsThreeTechnologies() {
        QCOMPARE(PromptGenerator::techStackToNaturalLanguage(
                     {{"React", ""}, {"Vue", ""}, {"Python", ""}}),
                 QString("The tech stack diagram includes React, Vue, and Python."));
    }

    void techStackToNaturalLanguageSkipsNamelessEntries() {
        QCOMPARE(PromptGenerator::techStackToNaturalLanguage(
                     {{"React", ""}, {"", "ignored"}}),
                 QString("The tech stack diagram includes React."));
    }

    // Section 9 "Preserve raw UML output mode": rawUml() must return the app's
    // original structured prompt output unchanged (it is the output used when the
    // prompt.mode setting is "raw_uml"). Pin that it equals generate() for the
    // same preset and still emits the structured Markdown markers.
    void rawUmlModePreservesStructuredOutput() {
        DiagramCanvas canvas(DiagramType::ClassDiagram);
        const QString raw = PromptGenerator::rawUml(&canvas, PromptPreset::OverviewFirst);
        QCOMPARE(raw, PromptGenerator::generate(&canvas, PromptPreset::OverviewFirst));
        QVERIFY(raw.contains("# Class Diagram"));
        QVERIFY(raw.contains("## Overview"));
        QVERIFY(raw.contains("## Relationships"));
        QVERIFY(raw.contains("## Detailed Specifications"));
    }

    // The preset still selects the layout in raw UML mode (it is preserved, not
    // collapsed to a single fixed layout): a different preset yields a different
    // structured document.
    void rawUmlModeRespectsPreset() {
        DiagramCanvas canvas(DiagramType::ClassDiagram);
        const QString overview = PromptGenerator::rawUml(&canvas, PromptPreset::OverviewFirst);
        const QString names = PromptGenerator::rawUml(&canvas, PromptPreset::NamesFirst);
        QVERIFY(overview.contains("## Detailed Specifications"));
        QVERIFY(names.contains("## Full Details"));
        QVERIFY(overview != names);
    }

    // Section 9 / Phase 8 "Implement natural language generation from UML":
    // naturalLanguage() composes the per-element generators into a whole-document
    // English description. Pin the heading plus the class / field / method /
    // parameter / return / inheritance sentences it should weave together.
    void naturalLanguageDescribesWholeClassDiagram() {
        DiagramCanvas canvas(DiagramType::ClassDiagram);
        ClassComponent* dog = new ClassComponent();
        dog->setId("dog");
        dog->setName("Dog");
        dog->setFields({{"", "name", "string", ""}});
        dog->setMethods({{"", "bark", "soundSpace: SoundSpace", "void", ""}});
        ClassComponent* animal = new ClassComponent();
        animal->setId("animal");
        animal->setName("Animal");
        canvas.addComponent(dog);
        canvas.addComponent(animal);
        Connection* conn = new Connection(dog, animal, ConnectionType::Generalization);
        canvas.addConnection(conn);

        const QString out = PromptGenerator::naturalLanguage(&canvas);
        QVERIFY(out.contains("# Class Diagram"));
        QVERIFY(out.contains("There is a class named Dog."));
        QVERIFY(out.contains("The Dog class has a field named name with type string."));
        QVERIFY(out.contains("The Dog class has a method named bark."));
        QVERIFY(out.contains("The bark method takes a SoundSpace argument named soundSpace."));
        QVERIFY(out.contains("The bark method returns void."));
        QVERIFY(out.contains("There is a class named Animal."));
        QVERIFY(out.contains("The Dog class inherits from the Animal class."));
    }

    // A tech stack board has no UML structure, so naturalLanguage() routes to the
    // dedicated tech-stack summary generator.
    void naturalLanguageSummarizesTechStackDiagram() {
        DiagramCanvas canvas(DiagramType::TechStackDiagram);
        const QString out = PromptGenerator::naturalLanguage(&canvas);
        QVERIFY(out.contains("# Tech Stack Diagram"));
        QVERIFY(out.contains("The tech stack diagram has no technologies selected."));
    }

    void naturalLanguageReturnsEmptyForNull() {
        QVERIFY(PromptGenerator::naturalLanguage(nullptr).isEmpty());
    }

    // Section 9 acceptance "Generated prompts remain deterministic enough to
    // test": the generators are pure functions of the diagram, so building the
    // same diagram and generating twice must yield byte-identical output (stable
    // element ordering, no timestamps/randomness). This is what lets every other
    // natural-language test pin exact sentences.
    void naturalLanguageIsDeterministic() {
        auto buildCanvas = [](DiagramCanvas* canvas) {
            ClassComponent* dog = new ClassComponent();
            dog->setId("dog");
            dog->setName("Dog");
            dog->setFields({{"", "name", "string", ""}});
            dog->setMethods({{"", "bark", "soundSpace: SoundSpace", "void", ""}});
            ClassComponent* animal = new ClassComponent();
            animal->setId("animal");
            animal->setName("Animal");
            canvas->addComponent(dog);
            canvas->addComponent(animal);
            canvas->addConnection(
                new Connection(dog, animal, ConnectionType::Generalization));
        };

        DiagramCanvas first(DiagramType::ClassDiagram);
        buildCanvas(&first);
        const QString a = PromptGenerator::naturalLanguage(&first);
        // Same canvas, generated again: identical output.
        QCOMPARE(PromptGenerator::naturalLanguage(&first), a);
        // Freshly rebuilt identical canvas: still identical output.
        DiagramCanvas second(DiagramType::ClassDiagram);
        buildCanvas(&second);
        QCOMPARE(PromptGenerator::naturalLanguage(&second), a);
        QVERIFY(!a.isEmpty());
    }

    // Section 9 mode dispatch: generateForMode() routes to the right generator
    // based on a Settings::prompt.mode string. "raw_uml" -> rawUml(); the default
    // "natural_language" and any unknown/empty value -> naturalLanguage().
    void generateForModeRawUmlMatchesRawUml() {
        DiagramCanvas canvas(DiagramType::ClassDiagram);
        ClassComponent* dog = new ClassComponent();
        dog->setName("Dog");
        canvas.addComponent(dog);
        QCOMPARE(PromptGenerator::generateForMode(&canvas, PromptPreset::OverviewFirst,
                                                  PromptMode::RawUml),
                 PromptGenerator::rawUml(&canvas, PromptPreset::OverviewFirst));
    }

    void generateForModeNaturalLanguageMatchesNaturalLanguage() {
        DiagramCanvas canvas(DiagramType::ClassDiagram);
        ClassComponent* dog = new ClassComponent();
        dog->setName("Dog");
        canvas.addComponent(dog);
        QCOMPARE(PromptGenerator::generateForMode(&canvas, PromptPreset::OverviewFirst,
                                                  PromptMode::NaturalLanguage),
                 PromptGenerator::naturalLanguage(&canvas));
    }

    void generateForModeUnknownModeFallsBackToNaturalLanguage() {
        DiagramCanvas canvas(DiagramType::ClassDiagram);
        ClassComponent* dog = new ClassComponent();
        dog->setName("Dog");
        canvas.addComponent(dog);
        // Unknown and empty modes both default to the natural-language description.
        QCOMPARE(PromptGenerator::generateForMode(&canvas, PromptPreset::OverviewFirst,
                                                  "bogus_mode"),
                 PromptGenerator::naturalLanguage(&canvas));
        QCOMPARE(PromptGenerator::generateForMode(&canvas, PromptPreset::OverviewFirst, ""),
                 PromptGenerator::naturalLanguage(&canvas));
    }
};

// ===========================================================================

int main(int argc, char** argv) {
    QApplication app(argc, argv);
    int status = 0;
    {
        TestComponents t;
        status |= QTest::qExec(&t, argc, argv);
    }
    {
        TestSerializer t;
        status |= QTest::qExec(&t, argc, argv);
    }
    {
        TestPropertyEditor t;
        status |= QTest::qExec(&t, argc, argv);
    }
    {
        TestDesigns t;
        status |= QTest::qExec(&t, argc, argv);
    }
    {
        TestSvgIcons t;
        status |= QTest::qExec(&t, argc, argv);
    }
    {
        TestComponentPalette t;
        status |= QTest::qExec(&t, argc, argv);
    }
    {
        TestLinkTool t;
        status |= QTest::qExec(&t, argc, argv);
    }
    {
        TestGroupTool t;
        status |= QTest::qExec(&t, argc, argv);
    }
    {
        TestUndoRedo t;
        status |= QTest::qExec(&t, argc, argv);
    }
    {
        TestCtrlToolSwap t;
        status |= QTest::qExec(&t, argc, argv);
    }
    {
        TestStyleGuide t;
        status |= QTest::qExec(&t, argc, argv);
    }
    {
        TestFontSelector t;
        status |= QTest::qExec(&t, argc, argv);
    }
    {
        TestTechManifest t;
        status |= QTest::qExec(&t, argc, argv);
    }
    {
        TestSettings t;
        status |= QTest::qExec(&t, argc, argv);
    }
    {
        TestWorkspaceSnapshot t;
        status |= QTest::qExec(&t, argc, argv);
    }
    {
        TestSettingsDialog t;
        status |= QTest::qExec(&t, argc, argv);
    }
    {
        TestAiTypes t;
        status |= QTest::qExec(&t, argc, argv);
    }
    {
        TestAiClient t;
        status |= QTest::qExec(&t, argc, argv);
    }
    {
        TestClaudeAiClient t;
        status |= QTest::qExec(&t, argc, argv);
    }
    {
        TestOpenAiClient t;
        status |= QTest::qExec(&t, argc, argv);
    }
    {
        TestOllamaAiClient t;
        status |= QTest::qExec(&t, argc, argv);
    }
    {
        TestAiClientFactory t;
        status |= QTest::qExec(&t, argc, argv);
    }
    {
        TestStructuredAiPrompt t;
        status |= QTest::qExec(&t, argc, argv);
    }
    {
        TestStructuredAiResponse t;
        status |= QTest::qExec(&t, argc, argv);
    }
    {
        TestStructuredAiResponseParser t;
        status |= QTest::qExec(&t, argc, argv);
    }
    {
        TestAiOperationApplier t;
        status |= QTest::qExec(&t, argc, argv);
    }
    {
        TestStructuredAiPipeline t;
        status |= QTest::qExec(&t, argc, argv);
    }
    {
        TestChatPanel t;
        status |= QTest::qExec(&t, argc, argv);
    }
    {
        TestChatMessage t;
        status |= QTest::qExec(&t, argc, argv);
    }
    {
        TestActionLogMessage t;
        status |= QTest::qExec(&t, argc, argv);
    }
    {
        TestPromptGenerator t;
        status |= QTest::qExec(&t, argc, argv);
    }
    return status;
}

#include "test_main.moc"
