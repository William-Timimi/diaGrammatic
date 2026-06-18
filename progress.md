# Progress Log

## 2026-06-18 — Verify and check off action logging (PRD Phase 5)

**What changed**
- No code change. Ticks the next unchecked task (PRD.md:934, Section 10 Phase 5),
  "Add action logging." The behavior is already implemented, wired, and tested:
  - `ActionLogMessage` (`src/widgets/ActionLogMessage.h`) models a logged user
    action — an `ActionLogType` enum covering all PRD Section 6 actions (created/
    saved document, added/edited/deleted/moved element, created tech stack
    diagram, selected/deselected technology, applied AI diff, reverted workspace),
    per-action factories, `typeLabel()`/`description()`, and an `HH:mm`
    `formattedTime()`.
  - `MainWindow::logAction()` (`src/MainWindow.cpp:942`) appends the action to the
    `ChatPanel` along with a workspace snapshot. It is invoked from the real app
    flows: document/tech-stack creation (`:642`, `:644`), save (`:693`, `:737`),
    added element (`:1162`, `:1257`), selected/deselected technology (`:1236`,
    `:1190`), applied AI diff (`:1041`), and revert (`:1093`).
  - Rendered by the `ChatPanel` timeline alongside chat messages.
- Checked off "Add action logging" in PRD.md (Section 10, Phase 5).

**Tests/checks run**
- `mingw32-make test` (Qt MinGW kit at `C:\Qt\Tools\mingw1310_64\bin` on PATH) —
  full ctest suite builds and passes: 1/1 tests, 0 failures, 4.05s.
- Pinned by `TestActionLogMessage` (`tests/test_main.cpp:4841`) covering factory
  types, labels, and formatting, plus `ChatPanel` action-log + snapshot tests
  (`:2690`, `:4435`, `:4628`, `:4660`).

**What remains**
- Phase 6 unchecked: parse structured JSON responses, apply safe file/workspace
  operations, log AI changes (section-level implementation tasks are checked;
  remaining work is verification + ticking the phase boxes).
- Phase 7 unchecked: workspace snapshots and revert (section-level tasks checked).


## 2026-06-18 — Verify and check off grouped left toolbar (PRD Phase 3)

**What changed**
- No code change. Ticks the next unchecked Phase 3 task (PRD.md:916),
  "Add grouped left toolbar." The behavior is already implemented:
  - `ComponentPalette::updateTechStack()`
    (`src/widgets/ComponentPalette.cpp:200-254`) loads the shipped tech manifest
    and, for a TechStackDiagram, builds the left palette as one bold section
    header per manifest category followed by a checkbox row per technology in
    that category (each row showing the technology's local logo icon). This is
    the grouped left toolbar broken into the technology sections from the PRD.
  - Routed from `ComponentPalette::updateForDiagramType()` /
    `updateContent()` (`src/widgets/ComponentPalette.cpp:156-159`), which calls
    `updateTechStack()` for `DiagramType::TechStackDiagram`.
- Checked off "Add grouped left toolbar" in PRD.md (Section 10, Phase 3).

**Tests/checks run**
- `mingw32-make test` (MinGW kit at `C:\Qt\Tools\mingw1310_64\bin` added to
  PATH for the session) — full ctest suite builds and passes: 1/1 tests, 0
  failures, 2.96s.

**What remains**
- Phase 3 still unchecked: "Add checkbox selection" (already implemented by the
  same `updateTechStack()` checkboxes — verification + tick remaining).
- Later phases still have unchecked tasks: Phase 5 (chat UI panel/messages/action
  logging), Phase 6 (parse structured JSON, apply operations, log AI changes),
  Phase 7 (snapshots and revert). Most have their section-level implementation
  tasks already checked; remaining work is verification + ticking the phase boxes.


## 2026-06-18 — Verify inheritance relationships are described in natural language (Section 9)

**What changed**
- No code change. This ticks the next unchecked Section 9 acceptance criterion,
  "Inheritance relationships are described in natural language." The behavior is
  already implemented and tested:
  - `PromptGenerator::inheritanceToNaturalLanguage(subclass, superclass, type)`
    (`src/prompt/PromptGenerator.cpp:463-492`) renders Generalization as
    "The Dog class inherits from the Animal class." and Realization as
    "The Dog class implements the Drawable interface.", handling empty sub/super
    names ("unnamed class", "an unnamed class"/"an unnamed interface"), and
    returning empty for non-inheritance connection types so other generators can
    handle them.
  - `naturalLanguage()` (`src/prompt/PromptGenerator.cpp:249-278`) iterates the
    canvas connections and applies this generator to each before falling back to
    association/generic relationship sentences.
- Checked off "Inheritance relationships are described in natural language" in
  PRD.md (Section 9 Acceptance Criteria).

**Tests/checks run**
- `mingw32-make test` (Qt MinGW kit on PATH) — full ctest suite builds and passes:
  1/1 tests, 0 failures, 3.72s.
- Pinned by `TestPromptGenerator` in `tests/test_main.cpp`:
  `inheritanceToNaturalLanguageDescribesGeneralization` (:5109),
  `...DescribesRealization` (:5115),
  `...HandlesEmptySuperclassName` (:5121),
  `...HandlesEmptySubclassName` (:5127),
  `...ReturnsEmptyForNonInheritanceType` (:5133).

**What remains**
- Section 9 acceptance criteria still unchecked: associations described in
  natural language, tech stack natural-language summary, and deterministic prompt
  testing. (Implementation tasks for these are already checked; remaining work is
  verification + ticking the acceptance boxes.)

## 2026-06-18 — Verify method arguments are described in natural language (Section 9)

**What changed**
- No code change. This ticks the next unchecked Section 9 acceptance criterion,
  "Method arguments are described in natural language." The behavior is already
  implemented and tested:
  - `PromptGenerator::parametersToNaturalLanguage()`
    (`src/prompt/PromptGenerator.cpp:384-445`) parses the raw
    `name: type, name: type` parameter text and renders sentences such as
    "The bark method takes a SoundSpace argument named soundSpace.", choosing
    "a"/"an" by the type's first letter, handling untyped arguments
    ("an argument named soundSpace"), joining 2 args with "and" and 3+ with an
    Oxford comma, reporting "takes no arguments." when empty, and returning empty
    for a nameless method.
  - `naturalLanguage()` (`src/prompt/PromptGenerator.cpp:225-226`) composes this
    into the whole-document description for each class method.

**Tests/checks run**
- `mingw32-make test` (Qt MinGW on PATH) — builds and runs the full ctest suite:
  100% passed, 0 failed. Existing coverage already exercises this:
  `parametersToNaturalLanguage*` cases (single typed, vowel "an", untyped, two,
  three, none, nameless) at `tests/test_main.cpp:5025-5077`, plus the
  whole-document assertion at `tests/test_main.cpp:5265`.

**What remains**
- Section 9 acceptance criteria still unchecked: inheritance relationships,
  associations, tech stack natural-language summary, and deterministic prompt
  testing. (Note: implementation tasks for these are already checked; remaining
  work is verification + ticking the acceptance boxes.)

## 2026-06-18 — Verify methods are described in natural language (Section 9)

**What changed**
- No code change. This ticks the next unchecked Section 9 acceptance criterion,
  "Methods are described in natural language." The behavior is already implemented
  and tested:
  - `PromptGenerator::methodToNaturalLanguage()`
    (`src/prompt/PromptGenerator.cpp:348-382`) renders a method as
    "The <Class> class has a <visibility >method named <name>.", spelling out the
    UML visibility marker (`+`/`-`/`#`/`~` → public/private/protected/package),
    handling an empty class name ("unnamed class"), appending the method comment
    when present, and returning empty for a nameless method.
  - `naturalLanguage()` (`src/prompt/PromptGenerator.cpp:222-229`) composes this
    per-method sentence into the whole-document description for each class.
- Checked off "Methods are described in natural language" in PRD.md (Section 9
  Acceptance Criteria).

**Tests/checks run**
- `mingw32-make test` — full suite builds and passes (1/1 ctest, 0 failures, 3.34s).
- Pinned by `TestPromptGenerator` in `tests/test_main.cpp`:
  `methodToNaturalLanguageDescribesNamedMethod` (:4988),
  `methodToNaturalLanguageSpellsOutVisibility` (:4995),
  `methodToNaturalLanguageAppendsComment` (:5003),
  `methodToNaturalLanguageHandlesEmptyClassName` (:5012),
  `methodToNaturalLanguageReturnsEmptyForNamelessMethod` (:5019), and the
  whole-diagram test `naturalLanguageDescribesWholeClassDiagram` (:5245) which
  asserts the output contains "The Dog class has a method named bark."

**What remains**
- Section 9 acceptance criteria still unchecked: method return types, method
  arguments, inheritance, associations, tech stack summaries, and deterministic
  prompts (note: the underlying generators for these already exist; the boxes are
  verification of behavior already implemented).
- Sections 7 and 8 also have remaining acceptance criteria.

## 2026-06-18 — Verify the app can apply `replace_file` operations (Section 7)

**What changed**
- No code change. This ticks the next unchecked Section 7 acceptance criterion,
  "The app can apply `replace_file` operations." The behavior is already
  implemented and tested end to end:
  - `AiOperationApplier::applyOne()` handles `replace_file`
    (`src/ai/AiOperationApplier.cpp:211-245`): it enforces path safety, requires
    an EXISTING non-directory target, then truncates and rewrites the file with
    the operation's UTF-8 content. Missing target or a directory target yield a
    clear failure (`create_file` is the separate "make a new file" operation).
- Checked off "The app can apply `replace_file` operations" in PRD.md (Section 7
  Acceptance Criteria).

**Tests/checks run**
- `mingw32-make test` — full suite builds and passes (1/1 ctest, 0 failures).
- Pinned by `TestAiOperationApplier` in `tests/test_main.cpp`:
  - `replaceFileOverwritesExistingFile` — seeds a file, applies `replace_file`,
    asserts the new content is on disk.
  - `replaceFileFailsWhenTargetMissing` — `replace_file` against a non-existent
    path reports a clear failure and does NOT create the file.

**What remains**
- Section 7 acceptance criteria still unchecked: apply `create_file` operations,
  failed operations reported clearly, and snapshots before/after AI changes.
- Sections 8 (snapshots/revert) and 9 (natural-language UML descriptions) have
  remaining acceptance criteria.

## 2026-06-18 — Verify user can type and send messages (Section 6)

**What changed**
- No code change. This ticks the next unchecked Section 6 acceptance criterion,
  "User can type and send messages." (All Section 6 *implementation tasks* are
  already checked; the unchecked boxes are acceptance criteria.) The behavior is
  already in place end to end:
  - `ChatPanel` (`src/widgets/ChatPanel.cpp:88-98`) builds a `QLineEdit` input
    field plus a "Send" button below the message list and wires both
    `QLineEdit::returnPressed` (Enter) and `QPushButton::clicked` to
    `sendCurrentMessage()`.
  - `sendCurrentMessage()` (`src/widgets/ChatPanel.cpp:114-121`) trims the field,
    no-ops on empty/whitespace, otherwise clears the field and emits
    `messageSubmitted(text)`.
  - `MainWindow` connects that signal to `onChatMessageSubmitted()`
    (`src/MainWindow.cpp:398`), which echoes the user's message into the timeline
    via `addChatMessage(ChatMessage::user(text), …)` and dispatches it to the
    enabled AI provider (`src/MainWindow.cpp:949-955`).
- Checked off "User can type and send messages" in PRD.md (Section 6 Acceptance
  Criteria).

**Tests/checks run**
- Pinned by `TestChatPanel` in `tests/test_main.cpp`:
  `sendCurrentMessageEmitsTrimmedAndClears` (`:4372`) asserts the trimmed text is
  emitted and the field cleared, and `sendCurrentMessageIgnoresEmptyOrWhitespace`
  (`:4384`) asserts empty/whitespace submissions are no-ops.
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1):
  build succeeded (ninja no-op, already built), `1/1 Test #1: uml_tests ...
  Passed`, 100% passed (2.90s).

**What remains**
- Section 6 acceptance criteria still unchecked: user/AI messages appear in chat,
  per-message timestamps, selecting a previous message, revert-to-message and its
  canvas/document restore + logging.
- Remaining acceptance-criteria boxes across Sections 5–9 and the Section 10 Phase
  ordering checkboxes.

## 2026-06-18 — Verify OpenAI/ChatGPT is implemented behind the interface (Section 5)

**What changed**
- No code change. This ticks the next unchecked Section 5 acceptance criterion,
  "OpenAI/ChatGPT is implemented behind the interface." (All Section 5
  *implementation tasks* for OpenAI are already checked; the unchecked boxes are
  acceptance criteria.) The behavior is already in place:
  - `OpenAiClient` (`src/ai/OpenAiClient.h/.cpp`) publicly subclasses the
    provider-agnostic `AiClient` interface (`src/ai/AiClient.h`) and overrides all
    three pure virtuals — `sendMessage()`, `providerId()` (returns
    `AiProvider::OpenAi` = "openai"), and `isEnabled()`.
  - It talks to the OpenAI Chat Completions API (`POST .../v1/chat/completions`)
    over Qt Network, folding systemPrompt + workspace/document context into a
    leading `{role:"system"}` message, and never throws — failures return
    `AiResponse::failure(...)` with the API token scrubbed via `maskToken()`.
  - The settings-driven `AiClientFactory` builds an `OpenAiClient` (returned as an
    `AiClient`) when the enabled provider is `openai`, so the rest of the app only
    ever holds the interface, never the concrete type.
- Checked off "OpenAI/ChatGPT is implemented behind the interface" in PRD.md
  (Section 5 Acceptance Criteria).

**Tests/checks run**
- Covered by `TestOpenAiClient` in `tests/test_main.cpp` (`:3963`): provider id /
  isEnabled, empty-token graceful failure, request-body shape (system + context
  folding, model/max_tokens), and `parseHttpResponse` success/API-error/transport
  cases. The factory wiring is pinned by `openAiProviderBuildsEnabledOpenAiClient`
  (`:4200`) which asserts the factory returns a client whose `providerId()` is
  "openai".
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1):
  build succeeded, `1/1 Test #1: uml_tests ... Passed`, 100% passed (3.68s).

**What remains**
- Section 5 acceptance criteria still unchecked: Ollama implemented behind the
  interface, `none`-provider graceful failure, API errors surfaced without
  crashing, tokens never in error messages, and interface testable independently
  of the UI.
- Remaining acceptance-criteria boxes across Sections 4–9 and the Section 10 Phase
  ordering checkboxes.

## 2026-06-18 — Verify app loads settings on startup (Section 4)

**What changed**
- No code change. This ticks the next unchecked Section 4 acceptance criterion,
  "The app loads settings on startup." (All Section 4 *implementation tasks* are
  already checked; the unchecked boxes are acceptance criteria.) The behavior is
  already in place: the `MainWindow` constructor calls
  `Settings::loadOrCreateDefaults()` at startup (`src/MainWindow.cpp:126`), which
  resolves the OS-specific `settings.json` (`Settings::filePath()`), reads any
  existing file back via `Settings::load()` (`src/Settings.cpp:123-155`), and only
  falls back to / writes defaults when the file is absent or corrupt. So when a
  settings file already exists, its persisted values are read into the running app
  at launch. (`MainWindow` re-reads via `loadOrCreateDefaults()` again after the
  Settings dialog closes, `src/MainWindow.cpp:822,828,960`.)
- Checked off "The app loads settings on startup" in PRD.md (Section 4 Acceptance
  Criteria).

**Tests/checks run**
- The load path is pinned by tests in `TestSettings` (`tests/test_main.cpp`):
  the save/load round trip (`:2231-2247`) asserts written settings load back
  identically, `saveOverwritesExistingFile` (`:2249-2266`) confirms a reload reads
  the latest values, and `loadOrCreateDefaultsWritesDefaultsWhenMissing`
  (`:2285-2303`) confirms a missing file yields defaults that reload identically.
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs added to PATH for this run): build succeeded,
  `1/1 Test #1: uml_tests ... Passed`, 100% passed (4.11s).
- The startup load itself is wired in the `MainWindow` constructor, so verified by
  inspection; the underlying load semantics are covered by the automated tests
  above.

**What remains**
- Section 4 acceptance criteria still unchecked: saves on change, missing/invalid
  file handling, AI schema section, provider selection, per-provider token/URL
  save, and tokens-not-logged.
- Remaining acceptance-criteria boxes across Sections 4–9 and the Section 10 Phase
  ordering checkboxes.

## 2026-06-18 — Verify app creates settings file in OS-specific location (Section 4)

**What changed**
- No code change. This ticks the first unchecked Section 4 acceptance criterion,
  "The app creates a settings file in the correct OS-specific location." (All
  Section 4 *implementation tasks* are already checked; the unchecked boxes are
  acceptance criteria.) The behavior is already in place at two levels:
  - OS-specific path: `Settings::filePath()` (`src/Settings.cpp:115`) resolves
    `settings.json` under `QStandardPaths::AppConfigLocation`, which nests beneath
    the org/app names set in `main()` — `app.setOrganizationName("UML Tools")` /
    `app.setApplicationName("UML Prompt Generator")` (`src/main.cpp:9-10`) —
    yielding e.g. `%APPDATA%/UML Tools/UML Prompt Generator/settings.json` on
    Windows.
  - Create-when-missing: `Settings::loadOrCreateDefaults()` (`src/Settings.cpp:157`)
    writes a fresh defaults file (creating the parent folder via `save()`) when the
    file does not yet exist.
  - App wiring: the `MainWindow` constructor calls `Settings::loadOrCreateDefaults()`
    with no path (`src/MainWindow.cpp:126`), so on startup the app actually creates
    the settings file at the OS-specific `filePath()` when it is absent.
- Checked off "The app creates a settings file in the correct OS-specific location"
  in PRD.md (Section 4 Acceptance Criteria).

**Tests/checks run**
- The criterion is pinned by two tests in `tests/test_main.cpp`:
  `TestSettings::filePathIsOsSpecificAndNamedSettingsJson` (`:2141`) asserts
  `filePath()` is `settings.json` under the standard `AppConfigLocation` (org/app
  nested) and that merely resolving the path does not create the file, and
  `TestSettings::loadOrCreateDefaultsWritesDefaultsWhenMissing` (`:2285`) asserts a
  missing nested path is created and reloads back to defaults.
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs added to PATH for this run): build succeeded,
  `1/1 Test #1: uml_tests ... Passed`, 100% passed (3.64s).

**What remains**
- Section 4 acceptance criteria still unchecked: loads settings on startup, saves
  on change, missing/invalid file handling, AI schema section, provider selection,
  per-provider token/URL save, and tokens-not-logged.
- Remaining acceptance-criteria boxes across Sections 4–9 and the Section 10 Phase
  ordering checkboxes.

## 2026-06-18 — Verify technology manifest maps categories/names/IDs/logo paths (Section 3)

**What changed**
- No code change. This ticks the last unchecked Section 3 acceptance criterion,
  "A technology manifest maps categories, names, IDs, and logo paths." The behavior
  is already in place: the canonical manifest at `assets/tech_manifest.json` is a
  `{"technologies":[...]}` array where each entry carries `id`, `name`, `category`,
  and `logo`. `TechManifest::fromJson/fromFile/loadShipped` parse it into
  `TechEntry{id, name, category, logo}` records, exposing lookup by id
  (`entryById`), grouping by category (`categories()` / `entriesInCategory()`),
  and the full list (`entries()`) — so categories, names, IDs, and logo paths are
  all mapped.
- Checked off "A technology manifest maps categories, names, IDs, and logo paths"
  in PRD.md (Section 3 Acceptance Criteria) — Section 3 acceptance criteria are now
  all complete.

**Tests/checks run**
- The criterion is pinned by two tests in `tests/test_main.cpp`:
  `TestTechManifest::parsesEntriesCategoriesAndLookup` (`:1890`) asserts a parsed
  manifest exposes id/name/category and the `logo` path per entry plus
  category-grouped/by-id lookup, and `TestTechManifest::shippedManifestFileParses`
  (`:1955`) parses the shipped `assets/tech_manifest.json` and asserts every entry
  has a non-empty id/name/category with unique ids and that representative
  technologies (react, python, aws_lambda) resolve.
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs added to PATH for this run): build succeeded,
  `1/1 Test #1: uml_tests ... Passed`, 100% passed (3.71s).
- Confirmed both manifest tests are genuinely exercised (not `QSKIP`ped) by running
  `uml_tests.exe` from `build_app/`:
  `PASS : TestTechManifest::parsesEntriesCategoriesAndLookup()` and
  `PASS : TestTechManifest::shippedManifestFileParses()`, with `0 skipped` for the
  `TestTechManifest` fixture.

**What remains**
- All Section 3 acceptance criteria and implementation tasks are now complete.
- Remaining acceptance-criteria boxes across Sections 4–9 (settings file lifecycle,
  AI interface, chat window, structured responses, snapshots/revert, and the
  per-construct natural-language criteria) and the Section 10 Phase ordering
  checkboxes.

## 2026-06-18 — Verify logo assets are stored locally (Section 3)

**What changed**
- No code change. This ticks the next unchecked Section 3 acceptance criterion,
  "Logo assets are stored locally." The behavior is already in place: the initial
  set of technology logos ships as 70+ SVG files under `assets/tech_logos/`
  (e.g. `react.svg`, `python.svg`, `aws_lambda.svg`, generated by
  `assets/tech_logos/generate_placeholder_logos.py`), and the manifest at
  `assets/tech_manifest.json` references each technology's logo by a repo-relative
  path. Nothing hotlinks a remote logo URL at runtime — the canvas/toolbar load
  from these local files, satisfying the PRD requirement
  ("Avoid hotlinking remote logo URLs at runtime").
- Checked off "Logo assets are stored locally" in PRD.md (Section 3 Acceptance
  Criteria).

**Tests/checks run**
- The criterion is pinned by `TestTechManifest::shippedLogoAssetsExist`
  (`tests/test_main.cpp:1991-2031`): it parses the shipped manifest and asserts
  every non-empty `logo` path resolves to an existing local file (and that at
  least one was checked), guarding the local asset set against drift.
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs added to PATH for this run): build succeeded,
  `1/1 Test #1: uml_tests ... Passed`, 100% passed (3.10s).
- Confirmed the test is genuinely exercised (not `QSKIP`ped) by running
  `uml_tests.exe` directly: `PASS : TestTechManifest::shippedLogoAssetsExist()`
  with `0 skipped`. The manifest resolves via the test's `../assets/...` search
  path from the build dir.

**What remains**
- Section 3 acceptance criterion still unchecked: "A technology manifest maps
  categories, names, IDs, and logo paths" (already implemented and pinned by
  `TestTechManifest::shippedManifestFileParses`; box not yet ticked).
- Remaining acceptance-criteria boxes across Sections 4–9 and the Section 10 Phase
  ordering checkboxes.

## 2026-06-18 — Verify left toolbar is grouped into technology sections (Section 3)

**What changed**
- No code change. This ticks the next unchecked Section 3 acceptance criterion,
  "The left toolbar is grouped into technology sections." The behavior is already
  in place: `ComponentPalette::updateTechStack()`
  (`src/widgets/ComponentPalette.cpp:200-254`) iterates
  `m_techManifest.categories()` and, for each category, adds one bold section-header
  `QLabel` followed by a `QCheckBox` per technology
  (`m_techManifest.entriesInCategory(category)`). The catalogue is therefore broken
  into the PRD's technology sections (Frontend, Backend, Mobile, … as defined in
  `assets/tech_manifest.json`), each with its technologies grouped beneath it.
- Checked off "The left toolbar is grouped into technology sections" in PRD.md
  (Section 3 Acceptance Criteria).

**Tests/checks run**
- The grouping is pinned by
  `TestComponentPalette::techStackPaletteHasGroupedCheckboxesAndNoConnections`
  (`tests/test_main.cpp:1030-1069`), which asserts the tech stack palette has more
  than one `QLabel` (i.e. multiple section headers) plus technology checkboxes, and
  that ticking/unticking a box drives `selectedTechnologies()`/`technologyToggled`.
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs added to PATH for this run): build succeeded,
  `1/1 Test #1: uml_tests ... Passed`, 100% passed (2.98s).
- Confirmed the grouping test is genuinely exercised (not `QSKIP`ped) by running
  `uml_tests.exe` from `build_app/`: `PASS :
  TestComponentPalette::techStackPaletteHasGroupedCheckboxesAndNoConnections()`
  with `0 skipped`. The manifest (`assets/tech_manifest.json`) resolves via
  `TechManifest::loadShipped()`'s `../assets/...` search path from the build dir.

**What remains**
- Section 3 acceptance criteria still unchecked: "Logo assets are stored locally"
  and "A technology manifest maps categories, names, IDs, and logo paths."
- Remaining acceptance-criteria boxes across Sections 4–9 and the Section 10 Phase
  ordering checkboxes.

## 2026-06-18 — Tech stack page has no connection/edge tools (Section 3)

**What changed**
- This ticks the next unchecked Section 3 acceptance criterion, "The page has no
  connection/edge tools." The connection *palette* was already empty for
  `DiagramType::TechStackDiagram` (`ComponentPalette::updateConnections()` adds no
  buttons in that case, `src/widgets/ComponentPalette.cpp:318-320`, pinned by
  `TestComponentPalette::techStackPaletteHasGroupedCheckboxesAndNoConnections`).
  But the global ToolBar still offers the Link tool for every diagram type, and
  `DiagramCanvas::mousePressEvent()` would still create a `Connection` between two
  clicked components in Link mode — so a user could draw an edge between two
  technology logos on the tech stack board. That contradicted the criterion and
  the PRD non-goal ("does not need connection lines between technologies").
- Smallest useful fix: added a guard at the top of the Link branch in
  `DiagramCanvas::mousePressEvent()` (`src/DiagramCanvas.cpp:229-246`) — when
  `m_diagramType == DiagramType::TechStackDiagram` the click is swallowed
  (`m_linkStart` reset, event accepted) and no link is ever started or created.
  The tech stack board now genuinely has no connection/edge tools regardless of
  how Link mode is entered. Updated the `mousePressEvent` header doc in
  `src/DiagramCanvas.h` to document the exception.
- Checked off "The page has no connection/edge tools" in PRD.md (Section 3
  Acceptance Criteria).

**Tests/checks run**
- Added `TestLinkTool::linkToolCreatesNoConnectionOnTechStackBoard`
  (`tests/test_main.cpp`): on a shown `TechStackCanvas` with two
  `TechLogoComponent`s, entering Link mode and clicking both logos leaves
  `connections().size() == 0` (vs. the sibling class-diagram test that asserts a
  connection IS created). This would have failed before the guard.
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs added to PATH for this run): build succeeded,
  `1/1 Test #1: uml_tests ... Passed`, 100% passed (3.32s).

**What remains**
- Section 3 acceptance criteria still unchecked: "The left toolbar is grouped into
  technology sections," "Logo assets are stored locally," and "A technology
  manifest maps categories, names, IDs, and logo paths."
- Remaining acceptance-criteria boxes across Sections 4–9 and the Section 10 Phase
  ordering checkboxes.

## 2026-06-18 — Verify tech stack diagram page can be created/opened (Section 3)

**What changed**
- No code change. This task ticks the first unchecked Section 3 acceptance
  criterion, "A tech stack diagram page can be created/opened." (All Section 3
  *implementation tasks* are already checked; the unchecked boxes are acceptance
  criteria.) The behavior is already in place:
  - Create: `MainWindow::newDiagram()` (`src/MainWindow.cpp:613-645`) offers
    "Tech Stack Diagram" in the New Diagram picker, maps it to
    `DiagramType::TechStackDiagram`, and adds a tab built by
    `createDiagramCanvas()`. `createDiagramCanvas(DiagramType::TechStackDiagram)`
    (`src/MainWindow.cpp:487-488`) constructs the dedicated, connection-less
    `TechStackCanvas`.
  - Open: `loadDesignsFolder()` (`src/MainWindow.cpp:592`) and `openDiagram()`
    both build the canvas via
    `createDiagramCanvas(DiagramSerializer::diagramTypeOf(filePath))`, so a saved
    tech stack `.uml` reopens into a `TechStackCanvas`.
  - Pinned by `TestSerializer::techStackDiagramSavesAndLoads`
    (`tests/test_main.cpp:652-681`): a `TechStackCanvas` with `TechLogoComponent`s
    saves, is detected as `DiagramType::TechStackDiagram`, and reloads into a fresh
    `TechStackCanvas` with both logos intact.
- Checked off "A tech stack diagram page can be created/opened" in PRD.md
  (Section 3 Acceptance Criteria).

**Tests/checks run**
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs added to PATH for this run): build succeeded,
  `1/1 Test #1: uml_tests ... Passed`, 100% passed (3.49s).
- The New Diagram picker is a `QInputDialog` GUI interaction, so the create flow's
  dialog step is verified by inspection; the open/round-trip is covered by the
  automated test above.

**What remains**
- Section 3 acceptance criteria still unchecked: "The page has no connection/edge
  tools," "The left toolbar is grouped into technology sections," "Logo assets are
  stored locally," and "A technology manifest maps categories, names, IDs, and
  logo paths."
- Remaining acceptance-criteria boxes across Sections 4–9 and the Section 10 Phase
  ordering checkboxes.

## 2026-06-18 — Verify UML documents still use `.uml` (Section 2)

**What changed**
- This ticks the last unchecked Section 2 acceptance criterion, "UML documents
  still use `.uml`." The behavior was already in place and pinned by
  `TestSerializer::normalUmlDocumentsKeepUmlExtension`
  (`tests/test_main.cpp:590-608`), which asserts every UML diagram type's
  `DiagramSerializer::defaultFileName(...)` ends in `.uml` and never `.umlstyle`,
  while only `StyleGuide` gets `.umlstyle`.
- Small useful improvement: the test's `umlTypes` list was missing the two
  newest UML diagram types, so I added `DiagramType::DeploymentDiagram` and
  `DiagramType::TechStackDiagram` to it. Both default to `.uml`
  (`deployment_diagram.uml`, `tech_stack_diagram.uml`), so the test now covers
  the full set of UML types when pinning the criterion. No production code change.
- Checked off "UML documents still use `.uml`" in PRD.md (Section 2 Acceptance
  Criteria) — all Section 2 acceptance criteria and implementation tasks are now
  checked.

**Tests/checks run**
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs added to PATH for this run): build succeeded,
  `1/1 Test #1: uml_tests ... Passed`, 100% passed (3.58s).

**What remains**
- Section 2 is fully complete. Remaining acceptance-criteria boxes across
  Sections 3–9 and the Section 10 Phase ordering checkboxes.

## 2026-06-18 — Verify existing style guide loading still works (Section 2)

**What changed**
- No code change. This task ticks the next unchecked Section 2 acceptance
  criterion, "Existing style guide loading logic still works or is migrated
  safely." The behavior is already in place and tested. Loading does not depend
  on the file extension: `DiagramSerializer::diagramTypeOf()`
  (`src/serialization/DiagramSerializer.cpp:86-103`) reads the embedded
  `diagram_type:` field from the file content, and `DiagramSerializer::load()`
  (`src/serialization/DiagramSerializer.cpp:69-84`) deserializes the shared
  serializer format regardless of whether the file ends in `.uml` or
  `.umlstyle`. `MainWindow::openDiagram()` (`src/MainWindow.cpp:647-668`) offers a
  combined `UML & Style Guide (*.uml *.umlstyle)` filter plus a dedicated
  `Style Guide (*.umlstyle)` filter, so both old `.uml`-saved guides and new
  `.umlstyle` guides open the same way — the extension change is migration-safe.
- Pinned by two tests: `TestSerializer::styleGuideSavedWithUmlstyleExtensionRoundTrips`
  (`tests/test_main.cpp:616-640`) saves a StyleGuide to a `.umlstyle` path,
  confirms `diagramTypeOf` detects `DiagramType::StyleGuide`, and reloads its
  components; `TestStyleGuide::styleGuideSurvivesSaveReopen`
  (`tests/test_main.cpp:1568-1598`) covers the broader save/reopen round trip.
- Checked off "Existing style guide loading logic still works or is migrated
  safely" in PRD.md (Section 2 Acceptance Criteria).

**Tests/checks run**
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs added to PATH for this run): build succeeded,
  `1/1 Test #1: uml_tests ... Passed`, 100% passed (3.75s).

**What remains**
- The last Section 2 acceptance criterion, "UML documents still use `.uml`," is
  implemented and tested (`TestSerializer::normalUmlDocumentsKeepUmlExtension`)
  but still has an unchecked box.
- Remaining acceptance-criteria boxes across Sections 3–9 and the Section 10 Phase
  ordering checkboxes.

## 2026-06-18 — Verify style guide save dialogs filter for `.umlstyle` (Section 2)

**What changed**
- No code change. This task ticks the next unchecked Section 2 acceptance
  criterion, "Style guide save dialogs filter for `.umlstyle` files." The behavior
  is already in place: `MainWindow::saveAsDiagram()`
  (`src/MainWindow.cpp:719-725`) selects the save filter by diagram type —
  `"Style Guide (*.umlstyle);;All Files (*)"` for `DiagramType::StyleGuide` and
  `"UML Diagram (*.uml);;All Files (*)"` for every other type — and passes it to
  `QFileDialog::getSaveFileName(...)`. The complementary Open dialog
  (`src/MainWindow.cpp:649-651`) also offers a dedicated `Style Guide (*.umlstyle)`
  filter alongside the combined `*.uml *.umlstyle` filter. The matching
  implementation task "Change the style guide file filter to use `.umlstyle`" was
  already checked.
- Checked off "Style guide save dialogs filter for `.umlstyle` files" in PRD.md
  (Section 2 Acceptance Criteria).

**Tests/checks run**
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs added to PATH for this run): build succeeded,
  `1/1 Test #1: uml_tests ... Passed`, 100% passed (3.46s).
- The save-dialog filter is a `QFileDialog` GUI interaction, so verified by
  inspection: a StyleGuide canvas reaches `getSaveFileName` with the `.umlstyle`
  filter, all other types with the `.uml` filter.

**What remains**
- The remaining Section 2 acceptance criteria (existing style guide loading still
  works, UML documents still use `.uml`) are implemented and tested but still have
  unchecked boxes.
- Remaining acceptance-criteria boxes across Sections 3–9 and the Section 10 Phase
  ordering checkboxes.

## 2026-06-18 — Verify style guides default to `style_guide.umlstyle` (Section 2)

**What changed**
- No code change. This task ticks the next unchecked Section 2 acceptance
  criterion, "Style guide documents default to `style_guide.umlstyle`." The
  behavior is already in place and tested:
  - `DiagramSerializer::defaultFileName(DiagramType::StyleGuide)` returns
    `style_guide.umlstyle` (`src/serialization/DiagramSerializer.cpp:113`), so a
    new style guide's suggested name is `style_guide.umlstyle`. It is wired into
    `MainWindow::saveAsDiagram()`, which pre-fills the Save As dialog from that
    helper (de-duplicated via `nextAvailableFileName`) when the canvas has no
    path yet.
  - Pinned directly by `TestSerializer::defaultFileNameMatchesDiagramType`
    (`tests/test_main.cpp:496-497`), which `QCOMPARE`s the StyleGuide default
    against `"style_guide.umlstyle"`.
- Checked off "Style guide documents default to `style_guide.umlstyle`" in PRD.md
  (Section 2 Acceptance Criteria).

**Tests/checks run**
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs added to PATH for this run): build succeeded,
  `1/1 Test #1: uml_tests ... Passed`, 100% passed (3.50s).

**What remains**
- The remaining Section 2 acceptance criteria (save dialogs filter for
  `.umlstyle`, existing loading still works, UML docs still use `.uml`) are all
  implemented and tested but still have unchecked boxes.
- Remaining acceptance-criteria boxes across Sections 3–9 and the Section 10 Phase
  ordering checkboxes.

## 2026-06-18 — Verify style guides no longer default to `.uml` (Section 2)

**What changed**
- No code change. This task ticks the next unchecked acceptance criterion, the
  first in Section 2: "Style guide documents no longer default to `.uml`." The
  behavior is already in place and tested:
  - `DiagramSerializer::defaultFileName(DiagramType::StyleGuide)` returns
    `style_guide.umlstyle` (`src/serialization/DiagramSerializer.cpp:113`), so a
    new style guide never suggests a `.uml` name.
  - `MainWindow::saveAsDiagram()` (`src/MainWindow.cpp:719-723`) selects the
    `Style Guide (*.umlstyle)` save filter for `DiagramType::StyleGuide` and the
    `.uml` filter for everything else.
  - Pinned by `TestSerializer::normalUmlDocumentsKeepUmlExtension`
    (`tests/test_main.cpp:590-608`): every UML type's default ends in `.uml` and
    NOT `.umlstyle`, while the StyleGuide default ends in `.umlstyle`.
- Checked off "Style guide documents no longer default to `.uml`" in PRD.md
  (Section 2 Acceptance Criteria).

**Tests/checks run**
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs added to PATH for this run): build succeeded,
  `1/1 Test #1: uml_tests ... Passed`, 100% passed (3.64s).

**What remains**
- The remaining Section 2 acceptance criteria (defaults to `style_guide.umlstyle`,
  save dialogs filter for `.umlstyle`, existing loading still works, UML docs still
  use `.uml`) are all implemented and tested but still have unchecked boxes.
- Remaining acceptance-criteria boxes across Sections 3–9 and the Section 10 Phase
  ordering checkboxes.

## 2026-06-18 — Deployment diagram default filename (Section 1)

**What changed**
- This completes the last unchecked Section 1 acceptance criterion, "New
  deployment diagrams suggest `deployment_diagram.uml` by default." Prior runs
  deferred it because there was no `DiagramType::DeploymentDiagram` enumerator;
  this run adds it as the minimal, safe change to satisfy the criterion:
  - Appended `DeploymentDiagram` to the `DiagramType` enum
    (`src/DiagramType.h`) — added at the END (after `TechStackDiagram`) so the
    raw-int persistence of existing types is unaffected, per the enum's own
    "append at end" note.
  - Added `case DiagramType::DeploymentDiagram: return "deployment_diagram.uml";`
    to `DiagramSerializer::defaultFileName()`
    (`src/serialization/DiagramSerializer.cpp`) and updated its header doc.
  - Added the matching display-name cases to `MainWindow::diagramTypeTitle()`
    ("Deployment Diagram") and `PromptGenerator::getDiagramTypeName()`
    ("Deployment Diagram") so the type reads correctly instead of falling
    through to the generic default labels.
- The build has no `-Werror`, and the remaining `switch(DiagramType)` sites
  (ComponentPalette, etc.) all have `default` cases, so the new enumerator does
  not break compilation; a Deployment diagram simply has no palette buttons yet
  (no UI to create one is in scope here — the criterion is only the default
  filename, verified at the serializer level like every other type's criterion).

**Tests/checks run**
- Added a `QCOMPARE` line to `TestSerializer::defaultFileNameMatchesDiagramType`
  (`tests/test_main.cpp`) asserting the DeploymentDiagram default is
  `deployment_diagram.uml`.
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs added to PATH for this run): build succeeded,
  `1/1 Test #1: uml_tests ... Passed`, 100% passed (3.36s).

**What remains**
- All Section 1 acceptance criteria and implementation tasks are now checked.
- Remaining acceptance-criteria boxes across Sections 2–9 and the Section 10
  Phase ordering checkboxes. (A full Deployment-diagram UI — palette,
  components, New Diagram picker entry — is not requested by any PRD task; only
  the default-filename criterion applied to this enumerator.)

## 2026-06-18 — Verify graceful inaccessible/deleted-path save criterion (Section 1)

**What changed**
- No code change. This task ticks the next *implementable* unchecked Section 1
  acceptance criterion, "Saving handles inaccessible or deleted file paths
  gracefully." (The criterion above it, the deployment diagram default, stays
  skipped — there is still no `DiagramType::DeploymentDiagram` enumerator and the
  PRD has no implementation tasks for adding a whole new diagram type, so it is
  out of scope for a small verification task.) The behavior is already in place at
  two levels:
  - `MainWindow::saveDiagram()` (`src/MainWindow.cpp:669-696`) saves directly to
    `canvas->filePath()` only when that path's parent folder still exists; when the
    folder was deleted/moved (`QFileInfo(filePath).absoluteDir().exists()` is false)
    it delegates to `saveAsDiagram()` instead of dead-ending, so the user can pick a
    new location.
  - `DiagramSerializer::save()` returns `false` (no crash) for a path under a
    nonexistent parent folder; `saveDiagram()`/`saveAsDiagram()` then show a
    non-fatal "Failed to save diagram." warning rather than crashing.
  This is pinned by `TestSerializer::savingToExistingPathOverwritesAndClearsModified`
  (`tests/test_main.cpp:573-579`): saving to `no_such_folder/deeper/class_diagram.uml`
  returns `false` and leaves the modified flag set, which is exactly the signal that
  lets the MainWindow flow fall back to Save As.
- Checked off "Saving handles inaccessible or deleted file paths gracefully" in
  PRD.md (Section 1 Acceptance Criteria).

**Tests/checks run**
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs added to PATH for this run): build succeeded,
  `1/1 Test #1: uml_tests ... Passed`, 100% passed (3.10s).
- The MainWindow Save/Save As dialog branching is a `QFileDialog` GUI interaction,
  so verified by inspection (missing folder -> Save As; usable path -> direct save);
  the serializer-level graceful failure is covered by the automated test above.

**What remains**
- The deployment-diagram default filename criterion (Section 1) stays unchecked
  until a `DiagramType::DeploymentDiagram` enumerator is added — it is the only
  remaining unchecked Section 1 criterion and has no PRD implementation tasks.
- Remaining acceptance-criteria boxes across Sections 3–9 and the Section 10 Phase
  ordering checkboxes.

## 2026-06-18 — Verify "Save As" always opens a dialog criterion (Section 1)

**What changed**
- No code change. This task ticks the next *implementable* unchecked Section 1
  acceptance criterion, "\"Save As\" always opens a dialog." (The criterion above
  it, the deployment diagram default, stays skipped — there is still no
  `DiagramType::DeploymentDiagram` enumerator, and adding a whole new diagram type
  is out of scope for a small verification task.) The behavior is already in place:
  `MainWindow::saveAsDiagram()` (`src/MainWindow.cpp:698-740`) unconditionally calls
  `QFileDialog::getSaveFileName(...)` (`src/MainWindow.cpp:723`) — there is no branch
  that skips the dialog for already-saved documents. When the canvas already has a
  path the dialog is pre-filled with it; otherwise it pre-fills a de-duplicated,
  type-based default in the designs folder. The only early return is *after* the
  dialog, when the user cancels (empty `filePath`). The matching implementation
  task "Update Save As so it always opens the save dialog" was already checked.
- Checked off "\"Save As\" always opens a dialog" in PRD.md (Section 1 Acceptance
  Criteria).

**Tests/checks run**
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs added to PATH for this run): build succeeded,
  `1/1 Test #1: uml_tests ... Passed`, 100% passed (3.74s).
- Save As is a `QFileDialog` GUI interaction, so verified by inspection: the action
  always reaches `getSaveFileName` regardless of whether the canvas has a path.

**What remains**
- "Saving handles inaccessible or deleted file paths gracefully" is implemented
  (`saveDiagram()` falls back to `saveAsDiagram()` when the folder is gone) but its
  box is still unchecked. The deployment-diagram default filename criterion stays
  unchecked until a `DeploymentDiagram` type is added.
- Remaining acceptance-criteria boxes across Sections 3–9 and the Section 10 Phase
  ordering checkboxes.

## 2026-06-18 — Verify existing-docs-save-without-dialog criterion (Section 1)

**What changed**
- No code change. This task ticks the next *implementable* unchecked Section 1
  acceptance criterion, "Existing saved documents save without opening a dialog."
  (The criterion above it, the deployment diagram default, stays skipped — there
  is still no `DiagramType::DeploymentDiagram` enumerator, and adding a whole new
  diagram type is out of scope for a small verification task.) The behavior is
  already in place: `MainWindow::saveDiagram()` (`src/MainWindow.cpp:669-696`)
  reads `canvas->filePath()` and, when it is non-empty and its parent folder still
  exists, calls `DiagramSerializer::save(canvas, filePath)` directly — no
  `QFileDialog` is opened. It delegates to `saveAsDiagram()` (which opens the
  dialog) only when there is no path yet or the existing folder is gone. The
  serializer-level backing is pinned by
  `TestSerializer::savingToExistingPathOverwritesAndClearsModified`: a re-save to
  the same path overwrites and clears the modified flag, confirming the no-dialog
  direct-save path works.
- Checked off "Existing saved documents save without opening a dialog" in PRD.md
  (Section 1 Acceptance Criteria).

**Tests/checks run**
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs added to PATH for this run): build succeeded,
  `1/1 Test #1: uml_tests ... Passed`, 100% passed (3.57s).
- The save-dialog suppression is a `QFileDialog` GUI interaction, so the dialog
  branching itself remains verified by inspection (empty path / missing folder ->
  Save As; existing usable path -> direct save).

**What remains**
- "Save As" always opens a dialog, and graceful handling of inaccessible/deleted
  file paths, are implemented and tested but still unchecked boxes. The
  deployment-diagram default filename criterion stays unchecked until a
  `DeploymentDiagram` type is added.
- Remaining acceptance-criteria boxes across Sections 3–9 and the Section 10
  Phase ordering checkboxes.

## 2026-06-18 — Verify numbering-starts-at-1 criterion (Section 1)

**What changed**
- No code change. This task ticks the next *implementable* unchecked Section 1
  acceptance criterion, "Numbering starts at `1`." (The criterion above it, the
  deployment diagram default, stays skipped — there is still no
  `DiagramType::DeploymentDiagram` enumerator, and adding a whole new diagram type
  is out of scope for a small verification task with no implementation tasks for
  it.) The behavior is already in place:
  `DiagramSerializer::nextAvailableFileName(dirPath, desiredName)`
  (`src/serialization/DiagramSerializer.cpp:131`) inserts the suffix number with a
  loop that begins at `int n = 1`, so the first de-duplicated name is
  `class_diagram1.uml` (not `class_diagram0.uml`). It is pinned by
  `TestSerializer::nextAvailableFileNameNumbersDuplicates`
  (`tests/test_main.cpp:517-520`), which `QCOMPARE`s the first collision result of
  `class_diagram.uml` against `class_diagram1.uml`.
- Checked off "Numbering starts at `1`" in PRD.md (Section 1 Acceptance Criteria).

**Tests/checks run**
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs added to PATH for this run): build succeeded,
  `1/1 Test #1: uml_tests ... Passed`, 100% passed (3.12s).

**What remains**
- The save-dialog-skipping criteria (existing docs save without a dialog, Save As
  always opens, graceful handling of inaccessible paths) are implemented and tested
  but still unchecked. The deployment-diagram default filename criterion stays
  unchecked until a `DeploymentDiagram` type is added.
- Remaining acceptance-criteria boxes across Sections 3–9 and the Section 10 Phase
  ordering checkboxes.

## 2026-06-18 — Verify numbered-filename-suggestion criterion (Section 1)

**What changed**
- No code change. This task ticks the next *implementable* unchecked Section 1
  acceptance criterion, "If the suggested filename already exists, the next
  available numbered filename is suggested." (The criterion immediately above it,
  the deployment diagram default, is skipped — there is still no
  `DiagramType::DeploymentDiagram` enumerator, and adding a whole new diagram type
  is out of scope for a small verification task with no implementation tasks for
  it.) The de-duplication behavior is already in place:
  `DiagramSerializer::nextAvailableFileName(dirPath, desiredName)`
  (`src/serialization/DiagramSerializer.cpp:119-137`) returns the desired name when
  it is free, otherwise inserts a number before the last extension
  (`class_diagram.uml` -> `class_diagram1.uml` -> `class_diagram2.uml` ...,
  multi-part extensions like `style_guide.umlstyle` handled too). It is wired into
  `MainWindow::saveAsDiagram()` (`src/MainWindow.cpp:714-716`), which pre-fills the
  Save As dialog with the de-duplicated, type-based default name when the canvas has
  no path yet. The behavior is pinned by
  `TestSerializer::nextAvailableFileNameNumbersDuplicates`
  (`tests/test_main.cpp:502-532`): unchanged-when-free, numbering from 1, skipping
  taken numbers, and the multi-part-extension case.
- Checked off "If the suggested filename already exists, the next available numbered
  filename is suggested" in PRD.md (Section 1 Acceptance Criteria).

**Tests/checks run**
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs added to PATH for this run): build succeeded,
  `1/1 Test #1: uml_tests ... Passed`, 100% passed (3.70s).

**What remains**
- "Numbering starts at `1`" is the same single behavior/test and is left for its own
  task (its box is still unchecked). The save-dialog-skipping criteria
  (existing docs save without a dialog, Save As always opens, graceful handling of
  inaccessible paths) are implemented and tested but still unchecked. The
  deployment-diagram default filename criterion stays unchecked until a
  `DeploymentDiagram` type is added.
- Remaining acceptance-criteria boxes across Sections 3–9 and the Section 10 Phase
  ordering checkboxes.

## 2026-06-18 — Verify tech-stack-diagram default filename criterion (Section 1)

**What changed**
- No code change. This task ticks the next *implementable* unchecked Section 1
  acceptance criterion, "New tech stack diagrams suggest `tech_stack_diagram.uml`
  by default." (The criterion immediately above it, the deployment diagram, is
  skipped because there is no `DiagramType::DeploymentDiagram` enumerator — adding
  a whole new diagram type is out of scope for a small verification task and the
  PRD has no implementation tasks for it.) The tech-stack behavior is already in
  place: `DiagramType::TechStackDiagram` exists (`src/DiagramType.h:35-36`) and
  `DiagramSerializer::defaultFileName(DiagramType::TechStackDiagram)` returns
  `tech_stack_diagram.uml` (`src/serialization/DiagramSerializer.cpp:114`), wired
  into `MainWindow::saveAsDiagram()` (de-duplicated via `nextAvailableFileName`)
  when the canvas has no path yet. The mapping is pinned by
  `TestSerializer::defaultFileNameMatchesDiagramType`
  (`tests/test_main.cpp:498-499`, `QCOMPARE`s the TechStackDiagram default against
  `"tech_stack_diagram.uml"`).
- Checked off "New tech stack diagrams suggest `tech_stack_diagram.uml` by
  default" in PRD.md (Section 1 Acceptance Criteria).

**Tests/checks run**
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs added to PATH for this run): build succeeded,
  `1/1 Test #1: uml_tests ... Passed`, 100% passed (3.60s).

**What remains**
- The deployment-diagram default filename criterion stays unchecked until a
  `DeploymentDiagram` type is added. The remaining Section 1 acceptance criteria
  (numbering, save-dialog skipping) are still unchecked though implemented and
  tested.
- Remaining acceptance-criteria boxes across Sections 3–9 and the Section 10
  Phase ordering checkboxes.

## 2026-06-18 — Verify component-diagram default filename criterion (Section 1)

**What changed**
- No code change. This task ticks the next unchecked Section 1 acceptance
  criterion, "New component diagrams suggest `component_diagram.uml` by default."
  The behavior is already in place:
  `DiagramSerializer::defaultFileName(DiagramType::ComponentDiagram)` returns
  `component_diagram.uml` (`src/serialization/DiagramSerializer.cpp:112`), and
  `MainWindow::saveAsDiagram()` pre-fills the Save As dialog from that helper
  (de-duplicated via `nextAvailableFileName`) when the canvas has no path yet.
  The mapping is pinned by `TestSerializer::defaultFileNameMatchesDiagramType`
  (`tests/test_main.cpp:494-495`, `QCOMPARE`s the ComponentDiagram default against
  `"component_diagram.uml"`).
- Checked off "New component diagrams suggest `component_diagram.uml` by default"
  in PRD.md (Section 1 Acceptance Criteria).

**Tests/checks run**
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs added to PATH for this run): build succeeded,
  `1/1 Test #1: uml_tests ... Passed`, 100% passed (2.89s).

**What remains**
- The remaining Section 1 acceptance-criteria boxes (tech-stack default filename,
  numbering, save-dialog skipping) are still unchecked though most are implemented
  and tested; the deployment diagram criterion depends on a `DiagramType` that
  doesn't exist yet.
- Remaining acceptance-criteria boxes across Sections 3–9 and the Section 10
  Phase ordering checkboxes.

## 2026-06-18 — Verify state-diagram default filename criterion (Section 1)

**What changed**
- No code change. This task ticks the next unchecked Section 1 acceptance
  criterion, "New state diagrams suggest `state_diagram.uml` by default." The
  behavior is already in place:
  `DiagramSerializer::defaultFileName(DiagramType::StateDiagram)` returns
  `state_diagram.uml` (`src/serialization/DiagramSerializer.cpp:111`), and
  `MainWindow::saveAsDiagram()` pre-fills the Save As dialog from that helper
  (de-duplicated via `nextAvailableFileName`) when the canvas has no path yet.
  The mapping is pinned by `TestSerializer::defaultFileNameMatchesDiagramType`
  (`tests/test_main.cpp:492-493`, `QCOMPARE`s the StateDiagram default against
  `"state_diagram.uml"`).
- Checked off "New state diagrams suggest `state_diagram.uml` by default" in
  PRD.md (Section 1 Acceptance Criteria).

**Tests/checks run**
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs added to PATH for this run): build succeeded,
  `1/1 Test #1: uml_tests ... Passed`, 100% passed (2.75s).

**What remains**
- The remaining Section 1 acceptance-criteria boxes (component/tech-stack default
  filenames, numbering, save-dialog skipping) are still unchecked though most are
  implemented and tested; the deployment diagram criterion depends on a
  `DiagramType` that doesn't exist yet.
- Remaining acceptance-criteria boxes across Sections 3–9 and the Section 10
  Phase ordering checkboxes.

## 2026-06-18 — Verify activity-diagram default filename criterion (Section 1)

**What changed**
- No code change. This task ticks the next unchecked Section 1 acceptance
  criterion, "New activity diagrams suggest `activity_diagram.uml` by default."
  The behavior is already in place:
  `DiagramSerializer::defaultFileName(DiagramType::ActivityDiagram)` returns
  `activity_diagram.uml` (`src/serialization/DiagramSerializer.cpp:110`), and
  `MainWindow::saveAsDiagram()` pre-fills the Save As dialog from that helper
  (de-duplicated via `nextAvailableFileName`) when the canvas has no path yet.
  The mapping is pinned by `TestSerializer::defaultFileNameMatchesDiagramType`
  (`tests/test_main.cpp:490-491`, `QCOMPARE`s the ActivityDiagram default against
  `"activity_diagram.uml"`).
- Checked off "New activity diagrams suggest `activity_diagram.uml` by default"
  in PRD.md (Section 1 Acceptance Criteria).

**Tests/checks run**
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs added to PATH for this run): build succeeded,
  `1/1 Test #1: uml_tests ... Passed`, 100% passed (2.80s).

**What remains**
- The remaining Section 1 acceptance-criteria boxes (state/component/tech-stack
  default filenames, numbering, save-dialog skipping) are still unchecked though
  most are implemented and tested; the deployment diagram criterion depends on a
  `DiagramType` that doesn't exist yet.
- Remaining acceptance-criteria boxes across Sections 3–9 and the Section 10
  Phase ordering checkboxes.

## 2026-06-18 — Verify use-case-diagram default filename criterion (Section 1)

**What changed**
- No code change. This task ticks the next unchecked Section 1 acceptance
  criterion, "New use case diagrams suggest `use_case_diagram.uml` by default."
  The behavior is already in place:
  `DiagramSerializer::defaultFileName(DiagramType::UseCaseDiagram)` returns
  `use_case_diagram.uml` (`src/serialization/DiagramSerializer.cpp:108`), and
  `MainWindow::saveAsDiagram()` pre-fills the Save As dialog from that helper
  (de-duplicated via `nextAvailableFileName`) when the canvas has no path yet.
  The mapping is pinned by `TestSerializer::defaultFileNameMatchesDiagramType`
  (`tests/test_main.cpp:486-487`, `QCOMPARE`s the UseCaseDiagram default against
  `"use_case_diagram.uml"`).
- Checked off "New use case diagrams suggest `use_case_diagram.uml` by default"
  in PRD.md (Section 1 Acceptance Criteria).

**Tests/checks run**
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs added to PATH for this run): build succeeded,
  `1/1 Test #1: uml_tests ... Passed`, 100% passed (3.16s).

**What remains**
- The remaining Section 1 acceptance-criteria boxes (activity/state/component/
  tech-stack default filenames, numbering, save-dialog skipping) are still
  unchecked though most are implemented and tested; the deployment diagram
  criterion depends on a `DiagramType` that doesn't exist yet.
- Remaining acceptance-criteria boxes across Sections 3–9 and the Section 10
  Phase ordering checkboxes.

## 2026-06-18 — Verify sequence-diagram default filename acceptance criterion (Section 1)

**What changed**
- No code change. This task ticks the next unchecked Section 1 acceptance
  criterion, "New sequence diagrams suggest `sequence_diagram.uml` by default."
  The behavior is already in place:
  `DiagramSerializer::defaultFileName(DiagramType::SequenceDiagram)` returns
  `sequence_diagram.uml` (`src/serialization/DiagramSerializer.cpp:109`), and
  `MainWindow::saveAsDiagram()` pre-fills the Save As dialog from that helper
  (de-duplicated via `nextAvailableFileName`) when the canvas has no path yet.
  The mapping is pinned by `TestSerializer::defaultFileNameMatchesDiagramType`
  (`tests/test_main.cpp:488-489`, `QCOMPARE`s the SequenceDiagram default against
  `"sequence_diagram.uml"`).
- Checked off "New sequence diagrams suggest `sequence_diagram.uml` by default"
  in PRD.md (Section 1 Acceptance Criteria).

**Tests/checks run**
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs added to PATH for this run): build succeeded,
  `1/1 Test #1: uml_tests ... Passed`, 100% passed (3.39s).

**What remains**
- The remaining Section 1 acceptance-criteria boxes (use-case/activity/state/
  component/tech-stack default filenames, numbering, save-dialog skipping) are
  still unchecked though most are implemented and tested; the deployment diagram
  criterion depends on a `DiagramType` that doesn't exist yet.
- Remaining acceptance-criteria boxes across Sections 3–9 and the Section 10
  Phase ordering checkboxes.

## 2026-06-18 — Verify class-diagram default filename acceptance criterion (Section 1)

**What changed**
- No code change. This task ticks the first unchecked Section 1 acceptance
  criterion, "New class diagrams suggest `class_diagram.uml` by default." The
  behavior is fully in place: `DiagramSerializer::defaultFileName(DiagramType::ClassDiagram)`
  returns `class_diagram.uml` (`src/serialization/DiagramSerializer.cpp:107`), and
  `MainWindow::saveAsDiagram()` (`src/MainWindow.cpp:714-716`) pre-fills the Save As
  dialog from that helper (de-duplicated via `nextAvailableFileName`) when the
  canvas has no path yet. The mapping is pinned by
  `TestSerializer::defaultFileNameMatchesDiagramType`
  (`tests/test_main.cpp:484-485`, `QCOMPARE`s the ClassDiagram default against
  `"class_diagram.uml"`).
- Checked off "New class diagrams suggest `class_diagram.uml` by default" in
  PRD.md (Section 1 Acceptance Criteria).

**Tests/checks run**
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs added to PATH for this run): build succeeded,
  `1/1 Test #1: uml_tests ... Passed`, 100% passed (3.13s).

**What remains**
- The remaining Section 1 acceptance-criteria boxes (sequence/use-case/activity/
  state/component/tech-stack default filenames, numbering, save-dialog skipping)
  are still unchecked though most are implemented and tested; the deployment
  diagram criterion depends on a `DiagramType` that doesn't exist yet.
- Remaining acceptance-criteria boxes across Sections 3–9 and the Section 10
  Phase ordering checkboxes.

## 2026-06-18 — Prompt-mode selector in the Settings dialog (Section 9)

**What changed**
- Added a "Prompt Generation" section to `SettingsDialog`
  (`src/widgets/SettingsDialog.{h,cpp}`) with a `Prompt mode:` drop-down
  (`m_promptModeCombo`) offering "Natural language" (`natural_language`) and
  "Raw UML" (`raw_uml`). Like the provider combo, each item carries its on-disk
  mode string as userData so `currentSettings()` reads it back without parsing
  the label.
- `setSettings()` now selects the combo entry matching `settings.prompt.mode`,
  falling back to natural language when the stored mode is invalid (mirrors the
  provider combo's fallback). `currentSettings()` now writes
  `settings.prompt.mode` from the combo — previously it built a fresh `Settings`
  and silently reset `prompt.mode` to the default, so saving from the dialog
  would have discarded any persisted raw-UML choice. This wires up the Section 9
  acceptance criterion "the user can choose natural language or raw UML mode in
  settings"; the load/save backend and the MainWindow re-read of
  `Settings::loadOrCreateDefaults().prompt.mode` after `showSettingsDialog()`
  were already in place, so the chosen mode takes effect without a restart.
- Updated the `SettingsDialog` header docs (class overview +
  setSettings/currentSettings comments).

**Tests/checks run**
- Added two cases to `TestSettingsDialog` in `tests/test_main.cpp`:
  `promptModeRoundTripsThroughTheCombo` (raw_uml and natural_language both
  survive the model<->widget round trip) and
  `invalidPromptModeFallsBackToNaturalLanguageInTheCombo`.
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs added to PATH for this run): build succeeded,
  `1/1 Test #1: uml_tests ... Passed`, 100% passed (3.36s).
- Checked off the Section 9 acceptance criterion "The user can choose natural
  language or raw UML mode in settings" in PRD.md.

**What remains**
- Section 9 acceptance criteria describing each UML construct in natural language
  (classes, fields, methods, return types, parameters, inheritance, associations,
  tech stack) and "generated prompts remain deterministic enough to test" are
  still unchecked boxes (the generators and their tests exist; the boxes just
  haven't been ticked).
- Remaining acceptance-criteria boxes across Sections 4–8 (settings file
  lifecycle, AI interface, chat window, structured responses, snapshots/revert).

## 2026-06-18 — Wire prompt-mode dispatch (Section 9 / Phase 8)

**What changed**
- Added `PromptGenerator::generateForMode(canvas, preset, mode)` (declared in
  `src/prompt/PromptGenerator.h`, implemented in the `.cpp`). It is the single,
  mode-aware entry point the UI uses: given a `Settings::prompt.mode` string it
  routes `PromptMode::RawUml` ("raw_uml") to `rawUml(canvas, preset)` and every
  other value (the default `PromptMode::NaturalLanguage`, or any unknown/empty
  string) to `naturalLanguage(canvas)`. This is what finally CONNECTS the
  Section 9 natural-language generators to the running app — previously
  `naturalLanguage()`/`rawUml()` existed but nothing called them. Added the
  `../Settings.h` include for the `PromptMode` constants.
- `PromptWindow` now honors the mode: added a `m_promptMode` member (defaults to
  `PromptMode::NaturalLanguage`) and a `setPromptMode(const QString&)` setter that
  regenerates immediately; `regeneratePrompt()` now calls `generateForMode(...,
  m_promptMode)` instead of `generate(...)`. Updated the class/setter/member docs
  in `src/prompt/PromptWindow.h`.
- `MainWindow` applies the persisted mode: it calls
  `m_promptWindow->setPromptMode(Settings::loadOrCreateDefaults().prompt.mode)`
  once at construction (after wiring the OptionsPanel signals) and again after
  `showSettingsDialog()`'s dialog closes, so a natural_language/raw_uml change
  takes effect without a restart. Updated the `showSettingsDialog()` header doc.

**Tests/checks run**
- Added three cases to `TestPromptGenerator` in `tests/test_main.cpp`:
  `generateForModeRawUmlMatchesRawUml`,
  `generateForModeNaturalLanguageMatchesNaturalLanguage`, and
  `generateForModeUnknownModeFallsBackToNaturalLanguage` (unknown + empty mode
  both fall back to the natural-language output).
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs added to PATH for this run): build succeeded,
  `1/1 Test #1: uml_tests ... Passed`, 100% passed (3.74s).
- The PromptWindow/MainWindow wiring is a GUI interaction, so verified by
  inspection: the Prompt Generator tab renders natural language by default and the
  raw UML structured prompt when `prompt.mode` is `raw_uml`.
- Checked off Section 9 acceptance criteria "The default prompt generation mode is
  natural language" and "The raw UML mode still exists", the Section 9
  "Add tests or manual verification notes" implementation task, and the Phase 8
  "Add tests/manual verification" box in PRD.md.

**What remains**
- Section 9 acceptance criterion "The user can choose natural language or raw UML
  mode in settings" still needs a mode selector in `SettingsDialog` (the AI-only
  dialog has no prompt-mode control yet); the backend (`Settings.prompt.mode`,
  load/save) and the dispatch are now both in place for it.
- Remaining acceptance-criteria boxes across Sections 4–8 (settings UI coverage,
  AI interface, chat window, structured responses, snapshots/revert).

## 2026-06-18 — Whole-document natural language generation from UML (Phase 8)

**What changed**
- Added `PromptGenerator::naturalLanguage(canvas)` (declared in
  `src/prompt/PromptGenerator.h`, implemented in the `.cpp`). It is the
  mode-explicit entry point for the `natural_language` prompt mode (the readable
  counterpart of `rawUml()`), and it COMPOSES the existing per-element Section 9
  generators into one deterministic whole-document English description:
  - Emits `"# <Diagram Type Name>"`.
  - For each `ClassComponent`: `classToNaturalLanguage()` followed by one sentence
    per field (`fieldToNaturalLanguage`) and, per method,
    `methodToNaturalLanguage()` + `parametersToNaturalLanguage()` +
    `returnTypeToNaturalLanguage()`, joined with a space into one paragraph.
  - For any non-class component: a single generic existence sentence
    ("There is an element named <name>." / "...an unnamed element.") plus the
    optional "It is described as: <comment>." sentence.
  - For each connection: `inheritanceToNaturalLanguage()` if it applies, else
    `associationToNaturalLanguage()`, else a generic
    "The <from> element is connected to the <to> element." (with the optional
    labeled-relationship sentence); null-endpoint connections are skipped.
  - SPECIAL CASE: a `TechStackDiagram` canvas (no UML structure/relationships) is
    summarized via `techStackToNaturalLanguage()` built from the placed
    `TechLogoComponent` names/labels.
  - Returns an empty string for a null canvas.
- Added the `TechLogoComponent` include to the `.cpp` for the tech-stack branch.
- Documented the new function fully in the header (output format + special case).

**Tests/checks run**
- Added three cases to `TestPromptGenerator` in `tests/test_main.cpp`:
  `naturalLanguageDescribesWholeClassDiagram` (Dog class with a field + a
  parameterized void method, an Animal class, and a Dog→Animal generalization;
  asserts the heading and the class/field/method/parameter/return/inheritance
  sentences are all woven in), `naturalLanguageSummarizesTechStackDiagram`
  (empty tech stack board → "no technologies selected"), and
  `naturalLanguageReturnsEmptyForNull`.
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs added to PATH for this run): build succeeded,
  `1/1 Test #1: uml_tests ... Passed`, 100% passed (3.39s).
- Checked off "Implement natural language generation from UML" in PRD.md (Phase 8,
  Section 10).

**What remains**
- Section 9 "Add tests or manual verification notes" task box and the
  settings-driven mode dispatch wiring (route prompt generation to `rawUml()` vs
  `naturalLanguage()` based on `Settings.prompt.mode`) plus the Phase 8
  "Add tests/manual verification" box, which depend on / accompany that dispatch.
- Remaining acceptance-criteria boxes across Sections 4–9.

## 2026-06-18 — Preserve raw UML output mode (Section 9)

**What changed**
- Added `PromptGenerator::rawUml(canvas, preset)` (declared in
  `src/prompt/PromptGenerator.h`, implemented in the `.cpp`). It is the named,
  mode-explicit entry point for the Section 9 `raw_uml` prompt mode: it returns
  the app's original structured Markdown prompt produced by `generate()`,
  unchanged, by delegating to `generate(canvas, preset)` (single source of truth).
  This preserves the existing raw UML output behavior as a first-class mode
  alongside the new natural-language generators, so that when the prompt mode
  setting (`Settings.prompt.mode`, valid values `natural_language` / `raw_uml`)
  is `raw_uml`, the dispatch task can route to `rawUml()` and get the original
  output verbatim. No change to `generate()` or any existing behavior.
- Documented the new function in the header.

**Tests/checks run**
- Added two cases to `TestPromptGenerator` in `tests/test_main.cpp`:
  `rawUmlModePreservesStructuredOutput` (asserts `rawUml()` equals `generate()`
  for the same preset and still emits the structured Markdown markers
  `# Class Diagram`, `## Overview`, `## Relationships`,
  `## Detailed Specifications`) and `rawUmlModeRespectsPreset` (different presets
  yield different documents, so the preset selection is preserved, not collapsed).
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs added to PATH for this run): build succeeded,
  `1/1 Test #1: uml_tests ... Passed`, 100% passed (3.27s).
- Checked off "Preserve raw UML output mode" in PRD.md (Section 9 Implementation
  Tasks) and the mirrored "Preserve raw UML mode" in Phase 8.

**What remains (Section 9)**
- Still unchecked: the Section 9 "Add tests or manual verification notes" task,
  and the Section 9 / Phase 8 acceptance-criteria items that depend on the
  whole-document natural-language generation + settings-driven mode dispatch
  ("Implement natural language generation from UML" in Phase 8).
- Remaining PRD sections 4–8 acceptance criteria.

## 2026-06-18 — Natural language prompt generation for tech stack diagrams (Section 9)

**What changed**
- Added `PromptGenerator::techStackToNaturalLanguage(technologies)` (declared in
  `src/prompt/PromptGenerator.h`, implemented in the `.cpp`), following the same
  plain-data, deterministic style as the other Section 9 generators. It takes an
  ordered `QList<QPair<QString, QString>>` where each entry's `.first` is a
  technology display name and `.second` is its optional user label, and renders
  one English sentence summarizing the board:
  - none → `"The tech stack diagram has no technologies selected."`
  - one → `"The tech stack diagram includes React."`
  - labeled → `"The tech stack diagram includes PostgreSQL (labeled \"primary DB\")."`
  - two → `"The tech stack diagram includes React and Vue."`
  - three+ → `"The tech stack diagram includes React, Vue, and Python."`
    (names joined with `", "` and a final `", and "`).
  Entries with an empty name are skipped. A tech stack board has no
  relationships, so a single flat sentence captures its meaning (unlike the UML
  graph generators). Added `<QList>`/`<QPair>` includes to the header.
- Documented the new function in the header.

**Tests/checks run**
- Added six cases to `TestPromptGenerator` in `tests/test_main.cpp`:
  `techStackToNaturalLanguageReportsNoTechnologies`,
  `...DescribesSingleTechnology`, `...AppendsLabel`, `...JoinsTwoTechnologies`,
  `...JoinsThreeTechnologies`, and `...SkipsNamelessEntries`.
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs added to PATH for this run): build succeeded,
  `1/1 Test #1: uml_tests ... Passed`, 100% passed (3.42s).
- Checked off "Add natural language prompt generation for tech stack diagrams" in
  PRD.md (Section 9 Implementation Tasks).

**What remains (Section 9)**
- Still unchecked: preserve raw UML output mode; and the Section 9
  tests/verification-notes task.
- Remaining PRD sections 5–8 acceptance criteria and Section 9 items above.

## 2026-06-18 — Natural language prompt generation for associations (Section 9)

**What changed**
- Added `PromptGenerator::associationToNaturalLanguage(fromName, toName, label, type)`
  (declared in `src/prompt/PromptGenerator.h`, implemented in the `.cpp`),
  following the same plain-data style as the inheritance generator (endpoint
  names + an optional label + a `ConnectionType`, so it is deterministic and
  testable without live `Connection`/QGraphicsItems). It renders one English
  sentence for the non-inheritance class relationships:
  - `Association` → `"The Dog class is associated with the Owner class."`
  - `Aggregation` → `"The Car class aggregates the Wheel class."`
  - `Composition` → `"The House class is composed of the Room class."`
  - `Dependency`  → `"The Order class depends on the Product class."`
  - empty endpoint name → "unnamed class" (article adjusted per position).
  When the connection has a non-empty `label`, a second sentence is appended:
  ` The relationship is labeled "<label>".`. Every other `ConnectionType`
  (Generalization/Realization belong to the inheritance generator; messages,
  transitions, include/extend, etc.) returns an empty string. The `fromName`
  maps to a connection's `from` endpoint and `toName` to its `to` endpoint.
- Documented the new function in the header.

**Tests/checks run**
- Added seven cases to `TestPromptGenerator` in `tests/test_main.cpp`:
  `associationToNaturalLanguageDescribesAssociation`, `...DescribesAggregation`,
  `...DescribesComposition`, `...DescribesDependency`, `...AppendsLabel`,
  `...HandlesEmptyNames`, and `...ReturnsEmptyForNonAssociationType`.
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs added to PATH for this run): build succeeded,
  `1/1 Test #1: uml_tests ... Passed`, 100% passed (3.33s).
- Checked off "Add natural language prompt generation for associations" in PRD.md
  (Section 9 Implementation Tasks).

**What remains (Section 9)**
- Still unchecked: natural language generation for tech stack diagrams; preserve
  raw UML output mode; and the Section 9 tests/verification-notes task.
- Remaining PRD sections 5–8 acceptance criteria and Section 9 items above.

## 2026-06-18 — Natural language prompt generation for inheritance (Section 9)

**What changed**
- Added `PromptGenerator::inheritanceToNaturalLanguage(subclassName, superclassName, type)`
  (declared in `src/prompt/PromptGenerator.h`, implemented in the `.cpp`),
  following the plain-data style of the existing class/field/method generators
  (it takes endpoint names + a `ConnectionType` rather than a live `Connection`,
  so it is deterministic and testable without constructing QGraphicsItems). It
  renders one English sentence for an inheritance edge:
  - `Generalization` → `"The Dog class inherits from the Animal class."`
  - `Realization` → `"The Dog class implements the Drawable interface."`
  - empty endpoint name → "unnamed class"/"an unnamed class"/"an unnamed interface".
  Every other `ConnectionType` (associations, dependencies, messages, etc.)
  returns an empty string — those are the concern of the separate associations
  generator (next unchecked Section 9 task). The `subclassName` maps to a
  connection's `from` endpoint and `superclassName` to its `to` endpoint (the
  `to` end carries the hollow-triangle generalization decoration in
  `Connection::paint`).
- Documented the new function in the header.

**Tests/checks run**
- Added five cases to `TestPromptGenerator` in `tests/test_main.cpp`:
  `inheritanceToNaturalLanguageDescribesGeneralization`, `...DescribesRealization`,
  `...HandlesEmptySuperclassName`, `...HandlesEmptySubclassName`, and
  `...ReturnsEmptyForNonInheritanceType`.
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs added to PATH for this run): build succeeded,
  `1/1 Test #1: uml_tests ... Passed`, 100% passed (3.94s).
- Checked off "Add natural language prompt generation for inheritance" in PRD.md
  (Section 9 Implementation Tasks).

**What remains (Section 9)**
- Still unchecked: natural language generation for associations and tech stack
  diagrams; preserve raw UML output mode; and the Section 9
  tests/verification-notes task.
- Remaining PRD sections 5–8 acceptance criteria and Section 9 items above.

## 2026-06-18 — Natural language prompt generation for return types (Section 9)

**What changed**
- Added `PromptGenerator::returnTypeToNaturalLanguage(const ClassMethod&)`
  (declared in `src/prompt/PromptGenerator.h`, implemented in the `.cpp`),
  mirroring the existing method/parameter generators. It renders one deterministic
  English sentence about a method's return type, keyed on the method's own name:
  - `void` → `"The bark method returns void."` (rendered as-is, per the PRD example)
  - any type → `"The area method returns int."`
  - no return type → `"The bark method has no declared return type."`
  - nameless method → empty string (matching the other generators).
  The `returnType` is used verbatim (trimmed). This covers only the return type;
  visibility and parameters remain in their own generators.
- Documented the new function in the header.

**Tests/checks run**
- Added four cases to `TestPromptGenerator` in `tests/test_main.cpp`:
  `returnTypeToNaturalLanguageDescribesVoid`, `...DescribesTypedReturn`,
  `...ReportsNoReturnType`, and `...ReturnsEmptyForNamelessMethod`.
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs added to PATH for this run): build succeeded,
  `1/1 Test #1: uml_tests ... Passed`, 100% passed (3.26s).
- Checked off "Add natural language prompt generation for return types" in PRD.md
  (Section 9 Implementation Tasks).

**What remains (Section 9)**
- Still unchecked: natural language generation for inheritance, associations, and
  tech stack diagrams; preserve raw UML output mode; and the Section 9
  tests/verification-notes task.
- Remaining PRD sections 5–8 acceptance criteria and Section 9 items above.

## 2026-06-18 — Document-type-based default UML filenames (Phase 1)

**What changed**
- Added `DiagramSerializer::defaultFileName(DiagramType)` (declared in
  `src/serialization/DiagramSerializer.h`, implemented in the `.cpp`). It maps
  each diagram type to a snake_case default filename, e.g. `ClassDiagram` ->
  `class_diagram.uml`, `UseCaseDiagram` -> `use_case_diagram.uml`, ...,
  `ComponentDiagram` -> `component_diagram.uml`. `StyleGuide` maps to
  `style_guide.umlstyle` (forward-consistent with Section 2; the actual style
  guide save/load wiring is a later task). Unknown types fall back to
  `diagram.uml`.
- `MainWindow::saveAsDiagram()` now pre-fills the Save As dialog with this
  type-based name (joined to the designs folder) instead of `untitled.uml`.
- Updated the header doc comment for the new helper.

**Tests/checks run**
- Added `TestSerializer::defaultFileNameMatchesDiagramType` in
  `tests/test_main.cpp` asserting the mapping for all current diagram types.
- Built and ran the full suite via `mingw32-make test` (MinGW kit on PATH):
  build succeeded, `1/1 Test #1: uml_tests ... Passed`, 100% passed.

**What remains (Phase 1)**
- Numbered filename suggestions when the default name already exists in the
  folder (next task: "Add a helper that finds the next available filename").
- Make normal Save skip the dialog for already-saved files (already partly true:
  `saveDiagram()` saves directly when a path exists; verify graceful handling of
  inaccessible/deleted paths).
- Change the style guide save/load to actually use the `.umlstyle` extension and
  file filter.
- Remaining PRD sections 2–9 (settings, tech stack diagrams, AI interface, chat
  window, structured responses, snapshots, natural-language prompts).

## 2026-06-18 — Next-available-filename helper (Phase 1)

**What changed**
- Added `DiagramSerializer::nextAvailableFileName(dirPath, desiredName)`
  (declared in `src/serialization/DiagramSerializer.h`, implemented in the
  `.cpp`). Returns `desiredName` unchanged when it is free (or when `dirPath`
  doesn't exist); otherwise inserts a number before the last extension,
  starting at `1` and incrementing past taken numbers:
  `class_diagram.uml` -> `class_diagram1.uml` -> `class_diagram2.uml` ...
  Multi-part style extensions work too: `style_guide.umlstyle` ->
  `style_guide1.umlstyle`. Uses `QFileInfo::completeBaseName()`/`suffix()`.
- Wired it into `MainWindow::saveAsDiagram()` so the Save As dialog pre-fills a
  de-duplicated default name instead of one that could overwrite an existing
  file.
- Documented the new helper in the header.

**Tests/checks run**
- Added `TestSerializer::nextAvailableFileNameNumbersDuplicates` in
  `tests/test_main.cpp` (uses `QTemporaryDir`): asserts the unchanged-when-free
  case, numbering starting at 1, skipping taken numbers, and the multi-part
  extension case.
- Built and ran the full suite via `mingw32-make test` (MinGW + Qt 6.11.1 on
  PATH): build succeeded, `1/1 Test #1: uml_tests ... Passed`, 100% passed.

**What remains (Phase 1)**
- Make normal Save skip the dialog for already-saved files / handle
  inaccessible/deleted paths gracefully (`saveDiagram()` already saves directly
  when a path exists; the explicit "skip dialog"/"Save As always opens" tasks
  and graceful-error handling are still unchecked).
- Change the style guide save/load to actually use the `.umlstyle` extension and
  file filter (Section 2).
- Remaining PRD sections 2–9.

## 2026-06-18 — Normal Save skips the dialog for already-saved files (Phase 1)

**What changed**
- `MainWindow::saveDiagram()` already saved directly to an existing path without
  opening a dialog; this change completes the PRD rule by also handling the
  "existing path is invalid or inaccessible" case gracefully. When the canvas has
  a `filePath` but that path's parent folder no longer exists (deleted/moved),
  `saveDiagram()` now delegates to `saveAsDiagram()` (which opens the Save As
  dialog) instead of dead-ending on a "Failed to save" warning. The dialog is
  thus skipped only when the path is genuinely usable.
- Updated the `saveDiagram()` header doc in `src/MainWindow.h` to describe the new
  fallback behavior.

**Tests/checks run**
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1;
  added the MinGW `bin` dir to PATH for this run): build succeeded,
  `1/1 Test #1: uml_tests ... Passed`, 100% passed.
- This is a GUI-dialog interaction (QFileDialog), so behavior is verified by
  inspection rather than an automated test: empty path -> Save As; existing path
  with a missing folder -> Save As; existing usable path -> direct save.

**What remains (Phase 1)**
- "Save As always opens a dialog" (already true in `saveAsDiagram()`, but the task
  is still unchecked) and adding explicit tests/verification notes for save
  behavior.
- Change the style guide save/load to actually use the `.umlstyle` extension and
  file filter (Section 2).
- Remaining PRD sections 2–9.

## 2026-06-18 — Save As always opens the dialog (Phase 1, Section 1)

**What changed**
- `MainWindow::saveAsDiagram()` already opened a `QFileDialog::getSaveFileName`
  unconditionally, so the "Save As always opens a dialog" rule was already
  satisfied. This change improves its pre-fill behavior so the always-on dialog
  is more useful: when the canvas already has a `filePath`, the Save As dialog now
  pre-fills with that existing location/name (so re-saving elsewhere keeps the
  current name by default). Only when there is no path yet does it fall back to the
  designs folder with a de-duplicated, type-based default name.
- Updated the `saveAsDiagram()` header doc in `src/MainWindow.h` to state it always
  shows the dialog and describe the new pre-fill logic.
- Checked off "Update Save As so it always opens the save dialog" in PRD.md
  (Section 1 Implementation Tasks).

**Tests/checks run**
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs added to PATH for this run): build succeeded,
  `1/1 Test #1: uml_tests ... Passed`, 100% passed.
- This is a `QFileDialog` GUI interaction, so verified by inspection: Save As is
  reached unconditionally from the menu action and always calls
  `getSaveFileName`; existing-path canvases pre-fill with their path, new canvases
  pre-fill with a de-duplicated designs-folder default.

**What remains (Phase 1)**
- "Make normal Save skip the dialog for existing saved files" task box is still
  unchecked (behavior is already implemented in `saveDiagram()`; left for its own
  task). Add explicit save-behavior tests/verification notes.
- Change the style guide save/load to actually use the `.umlstyle` extension and
  file filter (Section 2).
- Remaining PRD sections 2–9.

## 2026-06-18 — Save-behavior tests (Phase 1, Section 1)

**What changed**
- Added `TestSerializer::savingToExistingPathOverwritesAndClearsModified` in
  `tests/test_main.cpp`. It covers the serializer-level behavior that backs
  Section 1's save rules (the MainWindow GUI dialog flow itself remains
  verified-by-inspection, as noted in earlier entries):
  - A first `DiagramSerializer::save()` to a path creates the file and clears the
    canvas modified flag.
  - A re-save directly to the SAME path (the no-dialog path used by
    `MainWindow::saveDiagram()` when a `filePath` already exists) overwrites the
    previous content (verified by reloading and checking the renamed component)
    and clears the modified flag again.
  - Saving to an inaccessible path (nonexistent parent folder) returns `false`
    and leaves the modified flag set — the graceful-failure signal that lets
    `saveDiagram()` fall back to `saveAsDiagram()`.
- Checked off "Add tests or manual verification notes for the save behavior" in
  PRD.md (Section 1 Implementation Tasks). This completes all of Section 1's
  Implementation Tasks.

**Tests/checks run**
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1
  on PATH): build succeeded, `1/1 Test #1: uml_tests ... Passed`, 100% passed
  (3.52s).

**What remains**
- Section 1 Acceptance-Criteria checkboxes (e.g. deployment/tech-stack default
  filenames) depend on diagram types that don't exist in the `DiagramType` enum
  yet; they will be satisfied as those types are added in later sections.
- Change the style guide save/load to actually use the `.umlstyle` extension and
  file filter (Section 2 is the next PRD section with unchecked tasks).
- Remaining PRD sections 2–9 (settings, tech stack diagrams, AI interface, chat
  window, structured responses, snapshots, natural-language prompts).

## 2026-06-18 — Style guide file filter uses .umlstyle (Phase 1, Section 2)

**What changed**
- `MainWindow::saveAsDiagram()` now chooses the Save dialog's file filter from the
  canvas's diagram type: `DiagramType::StyleGuide` uses
  `"Style Guide (*.umlstyle);;All Files (*)"`, every other diagram keeps
  `"UML Diagram (*.uml);;All Files (*)"`. The suggested default name was already
  `style_guide.umlstyle` (via `DiagramSerializer::defaultFileName`), so style
  guides now both default to and filter for `.umlstyle`, while normal UML
  documents are unaffected.
- `MainWindow::openDiagram()` now offers a combined filter
  (`*.uml *.umlstyle`) plus per-type entries so saved `.umlstyle` style guides can
  be reopened. The diagram type is still detected from file contents via
  `DiagramSerializer::diagramTypeOf`, so the extension is only a UI filter.
- Updated the `openDiagram()`/`saveAsDiagram()` header docs in `src/MainWindow.h`
  to describe the new type-aware filters.
- Checked off "Change the style guide file filter to use `.umlstyle`" in PRD.md
  (Section 2 Implementation Tasks).

**Tests/checks run**
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1
  on PATH): build succeeded, `1/1 Test #1: uml_tests ... Passed`, 100% passed
  (3.24s).
- The filter strings are `QFileDialog` GUI interactions, so verified by
  inspection: a StyleGuide canvas opens the Save dialog with the `.umlstyle`
  filter; all other diagram types keep the `.uml` filter; the open dialog lists
  both extensions.

**What remains (Section 2)**
- "Find the current style guide save/load logic" and "Change the style guide
  default filename to `style_guide.umlstyle`" task boxes are still unchecked,
  though both are effectively satisfied (logic lives in `MainWindow`'s save/open
  flow; the default name already comes from `defaultFileName`). "Ensure normal UML
  documents are unaffected" and Section 2 tests/verification notes are the
  remaining unchecked items.
- Remaining PRD sections 3–9.

## 2026-06-18 — Located the style guide save/load logic (Phase 1, Section 2)

**What changed**
- No code change. This task is investigative: "Find the current style guide
  save/load logic". Located and recorded the relevant call sites so the remaining
  Section 2 tasks have a precise map:
  - **Save (with dialog):** `MainWindow::saveAsDiagram()` (`src/MainWindow.cpp:621`).
    It dispatches on `canvas->diagramType()`: the suggested default name comes from
    `DiagramSerializer::defaultFileName(canvas->diagramType())`, which already
    returns `style_guide.umlstyle` for `DiagramType::StyleGuide`
    (`src/serialization/DiagramSerializer.cpp:112`); the dialog filter is
    `"Style Guide (*.umlstyle);;All Files (*)"` for style guides and
    `"UML Diagram (*.uml);;All Files (*)"` for everything else
    (`src/MainWindow.cpp:643-645`).
  - **Save (no dialog):** `MainWindow::saveDiagram()` (`src/MainWindow.cpp:593`)
    saves directly to `canvas->filePath()` when set, else delegates to
    `saveAsDiagram()`; also delegates when the existing folder is gone.
  - **Open/load:** `MainWindow::openDiagram()` (`src/MainWindow.cpp:564-574`) offers
    a combined `*.uml *.umlstyle` filter plus per-type entries; the diagram type is
    detected from file contents via `DiagramSerializer::diagramTypeOf`, and a
    `StyleGuideCanvas` is constructed when the type is `StyleGuide`
    (`src/MainWindow.cpp:421-422`).
  - **Persistence:** `DiagramSerializer::save()`/`load()`
    (`src/serialization/DiagramSerializer.cpp`) use the same two-section
    PlantUML + `---STYLE---` + YAML format for all diagram types, including style
    guides; the type is stored in the `diagram_type:` YAML line and read back by
    `diagramTypeOf()`. The extension is purely a UI filter, not enforced by the
    serializer.

**Tests/checks run**
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1
  on PATH): build succeeded, `1/1 Test #1: uml_tests ... Passed`, 100% passed
  (3.19s). No commit (this directory is not a git repository).

**What remains (Section 2)**
- "Change the style guide default filename to `style_guide.umlstyle`" is still
  unchecked, though it is effectively satisfied: `defaultFileName(StyleGuide)`
  already returns `style_guide.umlstyle` and is wired into `saveAsDiagram()`, and
  `TestSerializer::defaultFileNameMatchesDiagramType` asserts the mapping.
- "Ensure normal UML documents are unaffected" and remaining Section 2
  tests/verification notes (largely covered by existing serializer/style-guide
  tests).
- Remaining PRD sections 3–9.

## 2026-06-18 — Style guide default filename is `style_guide.umlstyle` (Phase 1, Section 2)

**What changed**
- No code change required: `DiagramSerializer::defaultFileName(DiagramType::StyleGuide)`
  (`src/serialization/DiagramSerializer.cpp:112`) already returns
  `style_guide.umlstyle`, and `MainWindow::saveAsDiagram()` pre-fills the Save As
  dialog from that helper. Verified the mapping is correct and exercised by a test
  (`TestSerializer::defaultFileNameMatchesDiagramType`, `tests/test_main.cpp:434-435`,
  which `QCOMPARE`s the StyleGuide default against `"style_guide.umlstyle"`).
- Checked off "Change the style guide default filename to `style_guide.umlstyle`"
  in PRD.md (Section 2 Implementation Tasks).

**Tests/checks run**
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1
  on PATH): build succeeded, `1/1 Test #1: uml_tests ... Passed`, 100% passed
  (3.99s).

**What remains (Section 2)**
- "Ensure normal UML documents are unaffected" and Section 2 tests/verification
  notes are the remaining unchecked Implementation Tasks (both effectively
  satisfied: normal UML keeps the `.uml` default/filter, covered by existing
  serializer tests).
- Remaining PRD sections 3–9 (tech stack diagrams, settings, AI interface, chat
  window, structured responses, snapshots, natural-language prompts).

## 2026-06-18 — Normal UML documents unaffected by .umlstyle change (Phase 1, Section 2)

**What changed**
- Added `TestSerializer::normalUmlDocumentsKeepUmlExtension` in
  `tests/test_main.cpp` to pin Section 2's "ensure normal UML documents are
  unaffected" rule: it asserts every UML diagram type
  (`ClassDiagram`, `UseCaseDiagram`, `SequenceDiagram`, `ActivityDiagram`,
  `StateDiagram`, `ComponentDiagram`) still defaults to a `.uml` filename and
  never to `.umlstyle`, while only `StyleGuide` adopts `.umlstyle`. The `.umlstyle`
  change was scoped to the default-name helper + the Save/Open dialog filters; the
  serializer format is shared across all types, so the default filenames are the
  observable surface that the change touched.
- No production-code change was needed — `defaultFileName` already returns `.uml`
  for UML types and `.umlstyle` only for `StyleGuide`, and `saveAsDiagram()` picks
  the `.uml` filter for every non-StyleGuide type. The new test guards against a
  regression that would leak `.umlstyle` onto UML documents.
- Checked off "Ensure normal UML documents are unaffected" in PRD.md (Section 2
  Implementation Tasks).

**Tests/checks run**
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs added to PATH for this run): build succeeded,
  `1/1 Test #1: uml_tests ... Passed`, 100% passed (3.15s).

**What remains (Section 2)**
- "Add tests or manual verification notes" is the last unchecked Section 2
  Implementation Task (now largely satisfied by this test plus the existing
  default-name/serializer tests; left for its own task).
- Remaining PRD sections 3–9 (tech stack diagrams, settings, AI interface, chat
  window, structured responses, snapshots, natural-language prompts).

## 2026-06-18 — Section 2 tests/verification: .umlstyle round-trip (Phase 1, Section 2)

**What changed**
- Added `TestSerializer::styleGuideSavedWithUmlstyleExtensionRoundTrips` in
  `tests/test_main.cpp`. The existing `TestStyleGuide::styleGuideSurvivesSaveReopen`
  test only exercised a `.uml` path; this new test pins Section 2's user-facing
  change end-to-end at the serializer level: a `StyleGuideCanvas` saved to a file
  named `style_guide.umlstyle` must (a) be written, (b) be detected as
  `DiagramType::StyleGuide` by `DiagramSerializer::diagramTypeOf` (which keys off
  the in-file `diagram_type:`, not the extension), and (c) reload its components
  (a `ColorSwatchComponent` with its name and colour intact). This guards the
  acceptance criteria "style guide documents default to `style_guide.umlstyle`"
  and "existing style guide loading logic still works or is migrated safely" — the
  new extension is purely a container the serializer accepts.
- No production-code change was needed; the serializer was already
  extension-agnostic. This completes all of Section 2's Implementation Tasks.
- Checked off "Add tests or manual verification notes" in PRD.md (Section 2).

**Tests/checks run**
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1
  on PATH): build succeeded, `1/1 Test #1: uml_tests ... Passed`, 100% passed
  (3.21s).

**What remains**
- Section 2's Implementation Tasks are all checked. Section 2 Acceptance-Criteria
  boxes that mention the tech stack diagram document type still depend on later
  sections.
- Remaining PRD sections 3–9 (tech stack diagrams, settings, AI interface, chat
  window, structured responses, snapshots, natural-language prompts).

## 2026-06-18 — Tech stack diagram document type (Section 3)

**What changed**
- Added a new `DiagramType::TechStackDiagram` enumerator in `src/DiagramType.h`,
  appended after `StyleGuide` (the enum is persisted as a raw int, so it must go
  last). Documented it as a non-UML board of technology logos with no
  connections/edges.
- Wired its default filename into `DiagramSerializer::defaultFileName`
  (`src/serialization/DiagramSerializer.cpp`): `TechStackDiagram` ->
  `tech_stack_diagram.uml`, matching the PRD's suggested filename table. Updated
  the helper's header doc in `src/serialization/DiagramSerializer.h`.
- Added the new `case` to the two `DiagramType` switches in
  `src/widgets/ComponentPalette.cpp` (component palette + connection palette):
  both intentionally add nothing, since the tech stack board has no generic UML
  components, no free-text note, and no connections — its grouped technology
  palette comes in a later Section 3 task.
- Added a `TechStackDiagram -> "Tech Stack Diagram"` case to
  `PromptGenerator::getDiagramTypeName` (`src/prompt/PromptGenerator.cpp`).

**Tests/checks run**
- Extended `TestSerializer::defaultFileNameMatchesDiagramType` in
  `tests/test_main.cpp` to assert `TechStackDiagram -> tech_stack_diagram.uml`.
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1
  on PATH): build succeeded, `1/1 Test #1: uml_tests ... Passed`, 100% passed
  (4.59s). No commit (this directory is not a git repository).

**What remains (Section 3)**
- The bulk of Section 3 is still unchecked: the tech stack diagram page/view,
  technology manifest, local logo assets, grouped left toolbar with checkboxes,
  rendering selected logos on the canvas, optional text labels, and save/load.
  This task only introduced the document type so later tasks can build on it.
- Remaining PRD sections 4–9.

## 2026-06-18 — Tech stack diagram page/view (Section 3)

**What changed**
- Added a new `TechStackCanvas` class (`src/TechStackCanvas.h` /
  `src/TechStackCanvas.cpp`), a `DiagramCanvas` subclass for
  `DiagramType::TechStackDiagram`, modelled on `StyleGuideCanvas`. It is a
  free-form (no columns) board for technology logos with NO connections/edges
  (the connection palette is already empty for this type — see
  `ComponentPalette`). For now it differs from a plain canvas only by reporting
  `diagramType() == TechStackDiagram` and using a lightly tinted background
  (`#F5F8FA`) so the board reads as a non-UML surface. It is the home for the
  tech-stack-specific behavior added in later Section 3 tasks (grouped technology
  toolbar with checkboxes, logo rendering, optional labels).
- Wired it into the single canvas dispatch point
  `MainWindow::createDiagramCanvas()` (`src/MainWindow.cpp`): `StyleGuide` ->
  `StyleGuideCanvas`, `TechStackDiagram` -> `TechStackCanvas`, everything else ->
  plain `DiagramCanvas`. Because both the New and Open flows route through this
  helper, saved tech stack files reopen into a `TechStackCanvas`.
- Added a "New Tech Stack Diagram" entry to the Diagram menu and to the
  `newDiagram()` type-picker dialog (plus its string->`DiagramType` mapping).
- Registered the new source files in `CMakeLists.txt` (`CORE_SOURCES`).
- Updated the `createDiagramCanvas()` header doc in `src/MainWindow.h`.

**Tests/checks run**
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs added to PATH for this run): build succeeded,
  `1/1 Test #1: uml_tests ... Passed`, 100% passed (3.07s).
- The page-creation/menu wiring is GUI interaction, so verified by inspection:
  Diagram > New Tech Stack Diagram (and the New Diagram dialog) build a
  `TechStackCanvas` tab; `createDiagramCanvas(TechStackDiagram)` is the only
  construction site, used by both new and open.

**What remains (Section 3)**
- Still unchecked: technology manifest format, local logo asset directory,
  initial logo assets, grouped left toolbar UI, technology checkboxes, rendering
  selected logos on the canvas / toolbar, optional text labels, and verifying
  tech stack save/load (the serializer is type-agnostic, so it should already
  round-trip once components exist).
- Remaining PRD sections 4–9.

## 2026-06-18 — Technology manifest format (Section 3)

**What changed**
- Added a `TechManifest` model + parser (`src/TechManifest.h` /
  `src/TechManifest.cpp`) — the single, data-driven source of truth that maps a
  technology to its display name, category (left-toolbar grouping), and LOCAL
  logo asset path. The header fully documents the JSON manifest format:
  a top-level object with a `"technologies"` array of
  `{ id, name, category, logo }` objects (`id`/`name`/`category` required and
  `id` unique; `logo` optional, repo-relative). `fromJson()`/`fromFile()` parse
  leniently (unknown fields ignored, malformed/duplicate entries skipped and
  reported via an out `error` string) and reject non-object roots / non-array
  `technologies` with an empty manifest + error. Accessors: `entries()`,
  `categories()` (first-seen order), `entriesInCategory()`, `entryById()`,
  `count()`/`isEmpty()`.
- Added the canonical manifest instance `assets/tech_manifest.json` populated
  with every technology from the PRD's "Suggested Technologies" list, grouped
  into the PRD's categories, with lowercase snake_case ids and
  `assets/tech_logos/<id>.svg` logo paths. The manifest does NOT require the SVG
  files to exist yet — adding the logo asset directory and the initial logos are
  separate, still-unchecked Section 3 tasks; the manifest is intentionally
  data-driven so those tasks just drop files into place.
- Registered `src/TechManifest.{h,cpp}` in `CMakeLists.txt` (`CORE_SOURCES`).

**Tests/checks run**
- Added a `TestTechManifest` fixture in `tests/test_main.cpp` (registered in
  `main()`): parses well-formed JSON and checks entries/categories/lookup; that
  invalid entries (missing fields, duplicate id) are dropped while valid ones
  load; that malformed/wrong-shape documents yield an empty manifest + error;
  and that the shipped `assets/tech_manifest.json` parses with all required
  fields present, unique ids, and representative technologies (react, python,
  aws_lambda) present. The shipped-file test resolves a few relative paths and
  `QSKIP`s if it can't locate the file from the test working dir.
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1
  on PATH): build succeeded, `1/1 Test #1: uml_tests ... Passed`, 100% passed
  (3.26s). No commit (this directory is not a git repository).

**What remains (Section 3)**
- Still unchecked: local tech logo asset directory, initial logo assets, grouped
  left toolbar UI, technology checkboxes, rendering selected logos on the canvas
  / toolbar, optional text labels, and verifying tech stack save/load. The
  manifest is now in place for the toolbar/canvas tasks to consume.
- Remaining PRD sections 4–9.

## 2026-06-18 — Local tech logo asset directory (Section 3)

**What changed**
- Created `assets/tech_logos/` (the directory the manifest's `logo` paths point
  at — `assets/tech_logos/<id>.svg`) with a `README.md` documenting its
  conventions: SVG-preferred, lowercase `snake_case` filenames matching the
  manifest `id`, manifest as the data-driven source of truth, and the PRD's
  licensing requirement (check each logo's license, no runtime hotlinking). The
  README also makes the otherwise-empty directory tracked and records that the
  actual SVG files are added by the separate "initial set of technology logos"
  task; the manifest tolerates missing files until then.
- No production-code change — this is an asset-tree/documentation task. The
  `TechManifest` parser already accepts the (relative) logo paths without
  requiring the files to exist.
- Checked off "Add a local tech logo asset directory" in PRD.md (Section 3
  Implementation Tasks).

**Tests/checks run**
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1
  on PATH): build succeeded, `1/1 Test #1: uml_tests ... Passed`, 100% passed
  (3.24s). No commit (this directory is not a git repository).

**What remains (Section 3)**
- Still unchecked: initial logo assets (the SVG files themselves), grouped left
  toolbar UI, technology checkboxes, rendering selected logos on the canvas /
  toolbar, optional text labels, and verifying tech stack save/load.
- Remaining PRD sections 4–9.

## 2026-06-18 — Initial set of technology logos (Section 3)

**What changed**
- Added `assets/tech_logos/generate_placeholder_logos.py`, a deterministic
  generator that reads `assets/tech_manifest.json` and writes one SVG per
  unique `logo` path. Each is an **original** badge (category-tinted rounded
  square + an abbreviation of the technology name) — deliberately NOT
  third-party brand artwork, since real brand logos carry trademark/usage
  restrictions the PRD requires checking. This gives every manifest entry a
  local `.svg` to render on the tech stack canvas/toolbar with no runtime
  hotlinking, and keeps the asset tree license-clean until vetted brand SVGs
  are dropped in (overwrite the matching `<id>.svg`).
- Generated the initial set: **105 SVG files** in `assets/tech_logos/`, one for
  every distinct logo path in the manifest (some technologies share a file,
  e.g. the Mobile and Languages "Kotlin" entries → `kotlin.svg`,
  AWS/DB "DynamoDB" → `dynamodb.svg`). Verified every manifest `logo` path now
  resolves to a real file (`missing: none`).
- Updated `assets/tech_logos/README.md` Status section to document the
  generated initial set and how to regenerate / replace it.
- Checked off "Add an initial set of technology logos" in PRD.md (Section 3).

**Tests/checks run**
- Added `TestTechManifest::shippedLogoAssetsExist` in `tests/test_main.cpp`: it
  locates the shipped manifest, resolves each entry's repo-relative `logo` path
  against the located repo-root prefix, and asserts every logo file exists
  (skips gracefully if the manifest can't be found from the test working dir).
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt
  6.11.1 on PATH): build succeeded, `1/1 Test #1: uml_tests ... Passed`,
  100% passed (3.39s). No commit (this directory is not a git repository).

**What remains (Section 3)**
- Still unchecked: grouped left toolbar UI, technology checkboxes, rendering
  selected logos on the canvas / toolbar, optional text labels, and verifying
  tech stack save/load. The logo assets are now in place for the
  toolbar/canvas rendering tasks to consume.
- Remaining PRD sections 4–9.

## 2026-06-18 — Grouped left toolbar UI for tech stack (Section 3)

**What changed**
- Added a runtime loader for the canonical technology manifest so UI code can
  consume it without hardcoding paths: `TechManifest::shippedManifestPath()`
  (probes `assets/tech_manifest.json`, `../…`, `../../…` from the working dir and
  returns the first that exists, else empty), `TechManifest::loadShipped()`
  (locate + parse the canonical manifest, empty manifest + error if not found),
  and `TechManifest::shippedAssetPrefix()` (the directory prefix to prepend to a
  manifest's repo-relative `logo` paths). Documented all three in
  `src/TechManifest.h`.
- Built the grouped left-toolbar UI in `ComponentPalette` for
  `DiagramType::TechStackDiagram`. `updateComponents()` now routes the tech stack
  type to a new `updateTechStack()` which lazily loads the shipped manifest once
  (`m_techManifest`/`m_techManifestLoaded` members) and repopulates the palette
  grid with one bold section header per `TechManifest::categories()` entry,
  followed by a row per technology in that category (via `entriesInCategory()`).
  If the manifest can't be located/parsed it shows a single greyed-out
  "No technologies available" placeholder. This establishes the grouped section
  structure; per-technology checkboxes, logos in the toolbar, and canvas
  rendering are the next (still-unchecked) Section 3 tasks, so the rows are plain
  name labels for now.
- Updated the `ComponentPalette` header doc to describe `updateTechStack()`.
- Checked off "Build the grouped left toolbar UI" in PRD.md (Section 3).

**Tests/checks run**
- Added `TestTechManifest::loadShippedLocatesAndParses` in
  `tests/test_main.cpp`: asserts `shippedManifestPath()` resolves to an existing
  file, `loadShipped()` parses without error and returns >1 category, and every
  category partitions to at least one entry (skips gracefully if the manifest is
  not reachable from the test working dir).
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs added to PATH for this run): build succeeded,
  `1/1 Test #1: uml_tests ... Passed`, 100% passed (3.15s). No commit (this
  directory is not a git repository).
- The palette layout itself is a GUI interaction, so verified by inspection:
  selecting a tech stack diagram routes `updateComponents()` ->
  `updateTechStack()`, which lays out category headers + technology rows from the
  shipped manifest.

**What remains (Section 3)**
- Still unchecked: technology checkboxes, rendering selected logos on the canvas,
  rendering technology logos in the left toolbar, optional text labels, and
  verifying tech stack save/load.
- Remaining PRD sections 4–9.

## 2026-06-18 — Technology checkboxes in the tech stack toolbar (Section 3)

**What changed**
- `ComponentPalette::updateTechStack()` (`src/widgets/ComponentPalette.cpp`) now
  renders each technology as a `QCheckBox` instead of a plain `QLabel`. Ticking a
  box records the technology's manifest `id` in a new `m_selectedTechIds`
  (`QSet<QString>`) member and emits a new `technologyToggled(id, selected)`
  signal; unticking removes the id and emits with `selected == false`. The
  category section headers are unchanged.
- Selection state is preserved across palette rebuilds: when `updateTechStack()`
  repopulates (e.g. after switching diagram type and back), each checkbox's
  initial checked state is restored from `m_selectedTechIds`. The toggle handler
  is a lambda capturing the entry id by value so it stays correct as the grid is
  rebuilt.
- Added a `selectedTechnologies()` accessor (returns the `QSet<QString>` of
  ticked ids) so later tasks (canvas/toolbar logo rendering, save/load) can read
  the current selection without hardcoding the manifest.
- Updated the `ComponentPalette` header doc and added the `QSet`/`QString`
  includes; declared the new signal, accessor, and member in
  `src/widgets/ComponentPalette.h`.
- Checked off "Add checkboxes for technologies" (Section 3 Implementation Tasks)
  and the "Each technology has a checkbox" acceptance criterion in PRD.md.

**Tests/checks run**
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs added to PATH for this run): build succeeded,
  `1/1 Test #1: uml_tests ... Passed`, 100% passed (3.26s). No commit (this
  directory is not a git repository).
- The checkboxes are a GUI interaction, so verified by inspection: a tech stack
  diagram routes `updateComponents()` -> `updateTechStack()`, which now lays out a
  `QCheckBox` per technology under each category header, wired to update
  `m_selectedTechIds` and emit `technologyToggled`.

**What remains (Section 3)**
- Still unchecked: rendering selected technology logos on the canvas, rendering
  technology logos in the left toolbar, optional text labels for technologies,
  and verifying tech stack save/load. The `technologyToggled` signal +
  `selectedTechnologies()` accessor are in place for the canvas-rendering task to
  consume.
- Remaining PRD sections 4–9.

## 2026-06-18 — Render selected technology logos on the canvas (Section 3)

**What changed**
- Added `TechLogoComponent` (`src/components/TechLogoComponent.h` / `.cpp`), a
  `DiagramComponent` subclass for tech stack boards. It renders a technology's
  LOCAL SVG logo (via `QSvgRenderer`) in the upper square with the technology
  name as a label beneath; if the SVG is missing/invalid it draws a soft
  placeholder rounded square + name so the technology is still visible. It stores
  the technology's manifest `id` (`techId()`) — the stable key used to match a
  logo to its checkbox — and the repo-relative `logoPath()`, resolving the path
  against `TechManifest::shippedAssetPrefix()` when the bare path isn't found
  (so it works from the repo root or a build subdir). `toText()`/`fromText()`
  round-trip `tech_id`/`logo`/`name`, so the base-class `toYAML()` persists it
  for free; `componentType()` returns the new `ComponentType::TechLogo`.
- Appended `ComponentType::TechLogo` to `src/DiagramType.h` (last, since the enum
  is persisted as a raw int) and registered it in the two create-by-type
  switches: `DiagramSerializer::createComponent` and
  `MainWindow::createComponentForType`.
- Wired the palette's `technologyToggled(id, selected)` signal to a new
  `MainWindow::onTechnologyToggled` slot: on **select** it loads the shipped
  manifest (lazily, cached in new `m_techManifest`/`m_techManifestLoaded`
  members), builds a `TechLogoComponent` with the entry's name + logo path,
  lays it out in a simple 6-column grid (so logos don't stack), adds it to the
  current `TechStackCanvas` and selects it; on **deselect** it finds the logo
  whose `techId()` matches and removes it. No-op unless the current canvas is a
  `TechStackDiagram`. Each add/remove commits an undo state.
- Registered the new component in `CMakeLists.txt` (`CORE_SOURCES`). Updated the
  `MainWindow.h` slot/member docs and the README (new "Tech Stack board"
  subsection + project-structure entry).

**Tests/checks run**
- Added `TestComponents::techLogoRoundTripsIdNameAndPath` in
  `tests/test_main.cpp`: asserts `componentType() == TechLogo` and that
  `tech_id`/`name`/`logo` survive a `toText()` → `fromText()` round-trip (the
  textual form the serializer base64-encodes).
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1
  on PATH): build succeeded, `1/1 Test #1: uml_tests ... Passed`, 100% passed
  (4.04s). No commit (this directory is not a git repository).
- The checkbox → canvas wiring is a GUI interaction (signal/slot through the
  live palette + canvas), so verified by inspection: `technologyToggled(id,true)`
  adds a `TechLogoComponent` for the manifest entry to the tech stack canvas;
  `technologyToggled(id,false)` removes the matching one.

**What remains (Section 3)**
- Still unchecked: rendering technology logos in the left toolbar (the palette
  rows are still name-only checkboxes), optional text labels/text boxes for
  technologies, and verifying tech stack save/load (the serializer is
  type-agnostic and `TechLogoComponent` round-trips its text, so save/load
  should already work once a dedicated test confirms it).
- Remaining PRD sections 4–9.

## 2026-06-18 — Render technology logos in the left toolbar (Section 3)

**What changed**
- `ComponentPalette::updateTechStack()` (`src/widgets/ComponentPalette.cpp`) now
  shows each technology's local SVG logo next to its checkbox, so the left
  toolbar mirrors what appears on the canvas. Previously the rows were
  name-only checkboxes.
- Added a static helper `ComponentPalette::techLogoIcon(logoPath)` that resolves
  the manifest's repo-relative `logo` path (bare path first, then prefixed with
  `TechManifest::shippedAssetPrefix()` for build-subdir runs — the same
  resolution logic as `TechLogoComponent::rebuildRenderer()`), renders the SVG
  via `QSvgRenderer` into a 20×20 transparent `QPixmap`, and returns a `QIcon`.
  Returns a null icon when the path is empty/unresolvable/invalid, in which case
  the checkbox stays text-only (no crash on missing assets). Each checkbox gets
  `setIcon()` + `setIconSize(20,20)` when a logo is available.
- Declared the helper and added a `QIcon` include in
  `src/widgets/ComponentPalette.h`; updated the `updateTechStack()` header doc
  to describe the logos and added a doc comment for `techLogoIcon()`.
- Checked off "Render technology logos in the left toolbar" (Section 3
  Implementation Tasks) and the "Technology logos also appear in the left
  toolbar" acceptance criterion in PRD.md.

**Tests/checks run**
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1
  on PATH): build succeeded, `1/1 Test #1: uml_tests ... Passed`, 100% passed
  (3.26s). No commit (this directory is not a git repository).
- The palette layout is a GUI interaction, so the icon rendering itself is
  verified by inspection: each tech stack checkbox now carries the manifest
  logo's `QIcon`; entries with a missing/invalid SVG fall back to a text-only
  checkbox. The shipped logo assets are already pinned to exist by
  `TestTechManifest::shippedLogoAssetsExist`.

**What remains (Section 3)**
- Still unchecked: optional text labels/text boxes for selected technologies,
  and verifying tech stack save/load.
- Remaining PRD sections 4–9.

## 2026-06-18 — Optional text labels for tech stack logos (Section 3)

**What changed**
- Added an optional, user-supplied text label to `TechLogoComponent`
  (`src/components/TechLogoComponent.h` / `.cpp`): a new `m_label` field with
  `label()`/`setLabel()` accessors. The label is empty by default; when set it is
  drawn in a smaller grey font directly beneath the technology name (the `paint()`
  square now reserves an extra 18px when a label is present so the logo still
  fits). This satisfies Section 3's "Users can add a text label/text box
  associated with a selected technology" — the label is attached to the
  technology's own logo component rather than being a separate free-floating box.
- Editing path: `TechLogoComponent` already routes through the PropertyEditor's
  generic text editor (it is not Class/Group/TextStyle/Swatch), which shows
  `toText()` and writes back via `fromText()`. The new `label:` line therefore
  appears in that editor, so the user can set/clear the label there — no new UI
  wiring needed.
- Serialization: `toText()` now emits `tech_id`/`logo`/`label`/`name` (name kept
  LAST so the parser still tolerates trailing lines; `label` may be empty), and
  `fromText()` parses the new `label:` line. Persists for free via the base
  class's base64 `toYAML()`.
- Updated the `TechLogoComponent` header doc to describe `label()`/`setLabel()`,
  the new default (empty label), and the extended `toText()`/`fromText()` format.
- Checked off "Add optional text labels/text boxes for selected technologies"
  (Section 3 Implementation Tasks) and the matching "Users can add a text
  label/text box associated with a selected technology" acceptance criterion in
  PRD.md.

**Tests/checks run**
- Extended `TestComponents::techLogoRoundTripsIdNameAndPath` in
  `tests/test_main.cpp` to set a label on one logo and assert it survives the
  `toText()` → `fromText()` round-trip, plus a second logo with no label that
  must round-trip to an empty label (the default).
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1
  on PATH): build succeeded, `1/1 Test #1: uml_tests ... Passed`, 100% passed
  (3.27s). No commit (this directory is not a git repository).
- The label rendering itself is a GUI paint, so verified by inspection: a
  non-empty label draws beneath the name in a smaller grey font; an empty label
  leaves the logo unchanged.

**What remains (Section 3)**
- Still unchecked: verifying tech stack diagrams save and load correctly (the
  serializer is type-agnostic and `TechLogoComponent` now round-trips id/name/
  logo/label through its text form, so a dedicated save/reopen test is the
  remaining Section 3 task).
- Remaining PRD sections 4–9.

## 2026-06-18 — Verify tech stack diagrams save and load correctly (Section 3)

**What changed**
- Added `TestSerializer::techStackDiagramSavesAndLoads` in
  `tests/test_main.cpp`, pinning Section 3's "the tech stack diagram can be saved
  and loaded" acceptance criterion end-to-end. The test builds a
  `TechStackCanvas` with two `TechLogoComponent`s (a label-less "React" and an
  "AWS Lambda" carrying an optional text label), saves it via
  `DiagramSerializer::save`, asserts the written file is detected as
  `DiagramType::TechStackDiagram` by `diagramTypeOf`, reloads it into a fresh
  `TechStackCanvas`, and verifies both logos come back with their manifest id,
  display name, logo path and (optional) label intact — matched by `techId()`
  since component order is not guaranteed.
- No production-code change was needed: the serializer is type-agnostic (it keys
  off the in-file `diagram_type:` and persists each component's `toText()`), and
  `TechLogoComponent` already round-trips `tech_id`/`logo`/`label`/`name`. The new
  test guards that the board persists as a first-class, loadable document.
- Checked off "Ensure tech stack diagrams save and load correctly" (Section 3
  Implementation Tasks), the "The tech stack diagram can be saved and loaded"
  acceptance criterion, and Phase 10's "Save/load tech stack diagrams" in PRD.md.

**Tests/checks run**
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs added to PATH for this run): build succeeded,
  `1/1 Test #1: uml_tests ... Passed`, 100% passed (3.23s). No commit (this
  directory is not a git repository).

**What remains (Section 3)**
- Last unchecked Section 3 Implementation Task: "Add tests or manual verification
  notes" (now largely satisfied by this save/load test plus the existing
  manifest/logo/round-trip tests; left for its own task).
- Remaining PRD sections 4–9.

## 2026-06-18 — Tech stack palette test; closes Section 3 (Section 3)

**What changed**
- Added `TestComponentPalette::techStackPaletteHasGroupedCheckboxesAndNoConnections`
  in `tests/test_main.cpp`, the dedicated test that completes Section 3's "Add
  tests or manual verification notes" task by pinning the tech stack toolbar's
  observable behavior (previously only verified by inspection):
  - In Selection mode a `TechStackDiagram` palette renders NO `ComponentButton`
    tiles (it uses checkboxes instead) — asserted after flushing the
    `deleteLater()` queue with
    `QCoreApplication::sendPostedEvents(nullptr, QEvent::DeferredDelete)` so the
    construction-time ClassDiagram tiles don't linger in `findChildren`.
  - The catalogue is grouped: more than one section-header `QLabel` and at least
    one technology `QCheckBox` (skips gracefully if the manifest isn't reachable
    from the test working dir, matching the other shipped-manifest tests).
  - Ticking the first checkbox puts exactly one id in `selectedTechnologies()`
    and emits `technologyToggled(id, true)`; unticking clears it and emits
    `technologyToggled(id, false)`.
  - In Link mode a tech stack board exposes no connection tiles
    (`isConnectionButton()` is false for any `ComponentButton` present) —
    backing the "The page has no connection/edge tools" acceptance criterion.
- Added `<QCheckBox>` and `<QLabel>` includes to the test file.
- No production-code change — the palette/canvas behavior was already in place;
  this test guards it against regression. This checks off the final Section 3
  Implementation Task ("Add tests or manual verification notes").

**Tests/checks run**
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs added to PATH for this run): build succeeded,
  `1/1 Test #1: uml_tests ... Passed`, 100% passed (3.15s). (First run caught a
  real issue — stale `deleteLater()` tiles — which the `sendPostedEvents` flush
  fixed.) No commit (this directory is not a git repository).

**What remains**
- All Section 3 Implementation Tasks are now checked. Some Section 3
  Acceptance-Criteria boxes remain unchecked (e.g. "Logo assets are stored
  locally", "A technology manifest maps categories, names, IDs, and logo paths",
  the grouped-toolbar / page-creation criteria) — these are effectively satisfied
  by the implemented manifest/assets/palette but their checkboxes are left for a
  dedicated acceptance-criteria pass.
- Remaining PRD sections 4–9 (settings, AI interface, chat window, structured
  responses, snapshots, natural-language prompts).

## 2026-06-18 — Identify the app name for OS-specific settings paths (Section 4)

**What changed**
- No code change — this is Section 4's first (investigative) Implementation Task:
  "Identify the app name used for OS-specific settings paths". Located the
  application-identity setup in `src/main.cpp:9-11`:
  - `app.setApplicationName("UML Prompt Generator")`
  - `app.setOrganizationName("UML Tools")`
  - `app.setApplicationVersion("1.0")`
  These are the values Qt's `QStandardPaths` keys off. With the framework's
  standard location API (`QStandardPaths::writableLocation(QStandardPaths::AppConfigLocation)`),
  the per-OS settings folder will resolve to:
  - Windows: `%APPDATA%/UML Tools/UML Prompt Generator/`
    (i.e. `.../Roaming/UML Tools/UML Prompt Generator/settings.json`)
  - macOS: `~/Library/Application Support/UML Tools/UML Prompt Generator/`
  - Linux: `~/.config/UML Tools/UML Prompt Generator/`
  The PRD's table shows `<AppName>/settings.json`; Qt nests under
  `<OrganizationName>/<ApplicationName>` because the org name is set. The settings
  path resolver task (next unchecked) should use these existing names via
  `QStandardPaths` rather than hardcoding a folder, so no new app-name constant is
  needed.
- Checked off "Identify the app name used for OS-specific settings paths" in
  PRD.md (Section 4 Implementation Tasks).

**Tests/checks run**
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs added to PATH for this run): build succeeded,
  `1/1 Test #1: uml_tests ... Passed`, 100% passed (3.49s). No commit (this
  directory is not a git repository).

**What remains (Section 4)**
- Next unchecked: "Add a settings model/schema", then the settings path resolver
  (consume the names above via `QStandardPaths`), load/save logic, defaults,
  invalid-file handling, AI settings UI, token masking, and tests.
- Remaining PRD sections 5–9.

## 2026-06-18 — Settings model/schema (Section 4)

**What changed**
- Added a `Settings` model + JSON schema (`src/Settings.h` / `src/Settings.cpp`),
  the pure data model that backs Section 4. It carries the PRD's AI section as an
  `AiSettings` struct: `enabledProvider` (one of the `AiProvider::{None,Claude,
  OpenAi,Ollama}` string constants), `claudeApiToken`, `openAiApiToken`,
  `ollamaBaseUrl` (defaults to `http://localhost:11434`), and `ollamaModel`.
  Default member initializers give the default settings shape directly (so a
  freshly-constructed `Settings` already matches the PRD's "Suggested Settings
  Shape" with `enabledProvider == "none"`).
- `toJson()` serializes to the nested `{ "ai": { enabledProvider, claude:{apiToken},
  openai:{apiToken}, ollama:{baseUrl,model} } }` document (pretty-printed).
  `fromJson(bytes, &error)` parses leniently: any missing object/field falls back
  to its default, unknown fields are ignored, an unknown/non-string
  `enabledProvider` falls back to `"none"`, and a JSON parse error or non-object
  root returns DEFAULT settings with a non-empty `error` (so callers can later
  distinguish "corrupt" from "absent" without crashing). Added
  `AiSettings::isValidProvider()`.
- The header fully documents the JSON format, parsing rules, valid provider
  values, and the security note (plaintext tokens — never log in full, mask in
  UI; secure-store can replace the token fields without changing the schema).
- Registered `src/Settings.{h,cpp}` in `CMakeLists.txt` (`CORE_SOURCES`).
- This is ONLY the model/schema: the OS-specific path resolver, load-on-startup,
  save-on-change, default-file creation, corrupt-file handling, and the settings
  UI are separate (still-unchecked) Section 4 tasks built on this type.

**Tests/checks run**
- Added a `TestSettings` fixture in `tests/test_main.cpp` (registered in
  `main()`): asserts sensible defaults, a full JSON round-trip (all five AI
  fields), `{}` parsing to defaults, an invalid `enabledProvider` falling back to
  `none`, and that corrupt JSON / a non-object root both return defaults with a
  non-empty error.
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs added to PATH for this run): build succeeded,
  `1/1 Test #1: uml_tests ... Passed`, 100% passed (3.16s). No commit (this
  directory is not a git repository).

**What remains (Section 4)**
- Next unchecked: settings path resolver (consume the app/org names via
  `QStandardPaths::AppConfigLocation`), load logic, save logic, default-file
  creation, invalid/corrupt-file handling, the AI provider settings UI, token
  masking, and UI tests.
- Remaining PRD sections 5–9.

## 2026-06-18 — Settings path resolver (Section 4)

**What changed**
- Added `Settings::filePath()` and `Settings::directoryPath()` (declared in
  `src/Settings.h`, implemented in `src/Settings.cpp`). They resolve the
  OS-specific location of the settings file via
  `QStandardPaths::AppConfigLocation`, which keys off the application/org names
  set in `src/main.cpp` ("UML Prompt Generator" / "UML Tools"):
  - Windows: `%APPDATA%/UML Tools/UML Prompt Generator/settings.json`
  - macOS:   `~/Library/Application Support/UML Tools/UML Prompt Generator/settings.json`
  - Linux:   `~/.config/UML Tools/UML Prompt Generator/settings.json`
  `directoryPath()` returns the containing folder (convenience for load/save
  logic that must create it first); `filePath()` appends `/settings.json`. Paths
  use `/` separators (normalized via `QDir::fromNativeSeparators`). NEITHER
  creates the folder/file — resolving a path has no side effects; file creation
  is the still-unchecked load/save tasks' responsibility. A bare
  `"settings.json"` fallback is returned in the unlikely event Qt yields no
  config location.
- Fully documented both methods (per-OS examples, no-side-effect contract,
  fallback) in the `Settings.h` header.
- No change to the settings JSON model itself; this only adds path resolution.

**Tests/checks run**
- Added `TestSettings::filePathIsOsSpecificAndNamedSettingsJson` in
  `tests/test_main.cpp`: asserts the path is non-empty, ends in
  `/settings.json` (or is the bare fallback), uses `/` separators,
  `filePath()` == `directoryPath() + "/settings.json"`, the directory matches
  Qt's `AppConfigLocation`, and that merely resolving the path does not create
  a non-file at that location. Added `<QFileInfo>`/`<QStandardPaths>` includes.
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt
  6.11.1 on PATH): build succeeded, `1/1 Test #1: uml_tests ... Passed`,
  100% passed (3.15s). No commit (this directory is not a git repository).

**What remains (Section 4)**
- Next unchecked: settings load logic, save logic, default-file creation,
  invalid/corrupt-file handling, the AI provider settings UI, token masking,
  and UI tests.
- Remaining PRD sections 5–9.

## 2026-06-18 — Settings load logic (Section 4)

**What changed**
- Added `Settings::load(path = filePath(), error = nullptr, existed = nullptr)`
  (declared in `src/Settings.h`, implemented in `src/Settings.cpp`). It reads a
  settings file and returns the parsed model, delegating actual JSON parsing to
  the existing lenient `fromJson()`. Behavior, fully documented in the header:
  - **Missing file** → DEFAULT settings, no error, `*existed = false`. An absent
    file is explicitly NOT an error (so callers can later decide whether to write
    a defaults file — that default-file-creation task stays unchecked).
  - **Unreadable file** (exists but can't open) → defaults + `*error` set,
    `*existed = true`.
  - **Existing readable file** → bytes handed to `fromJson()`, which is lenient
    (missing/unknown fields fall back to defaults) and reports corrupt/non-object
    content via `*error` while still returning usable defaults; `*existed = true`.
  - The call has NO side effects: it never creates the file or its folder. `path`
    defaults to `filePath()` and accepts an explicit path for testing.
- Added the `<QFile>` include to `src/Settings.cpp`.
- This is ONLY load logic. Save-on-change, default-file creation, the dedicated
  invalid/corrupt-handling task, and the settings UI remain separate, still
  unchecked Section 4 tasks.

**Tests/checks run**
- Added three slots to `TestSettings` in `tests/test_main.cpp` (all using
  `QTemporaryDir`): `loadMissingFileReturnsDefaultsWithoutError` (defaults, no
  error, `existed == false`, file not created), `loadReadsAndParsesAnExistingFile`
  (writes a `toJson()` document then asserts the round-tripped Ollama settings load
  back), and `loadCorruptFileReturnsDefaultsWithError` (garbage file → defaults +
  non-empty error, `existed == true`).
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs added to PATH for this run): build succeeded,
  `1/1 Test #1: uml_tests ... Passed`, 100% passed (3.14s). No commit (this
  directory is not a git repository).

**What remains (Section 4)**
- Next unchecked: settings save logic, default-file creation, invalid/corrupt-file
  handling, the AI provider settings UI, token masking, and UI tests.
- Remaining PRD sections 5–9.

## 2026-06-18 — Settings save logic (Section 4)

**What changed**
- Added `Settings::save(path = filePath(), error = nullptr)` (declared in
  `src/Settings.h`, implemented in `src/Settings.cpp`). It persists the model to
  a settings file, the write-side counterpart to the existing `load()`:
  - Creates the parent directory tree first (`QDir::mkpath`) so a first save on a
    fresh machine works without a separate setup step.
  - Opens the file with `WriteOnly | Truncate` and writes `toJson()`, overwriting
    any existing content.
  - Returns `true` on success; on failure (folder can't be created, file can't be
    opened, or a short write) returns `false` and sets `*error` to a
    human-readable message. The message never contains token values (per Section 4
    security requirements). `error` is cleared on entry.
  - `path` defaults to `filePath()`; an explicit path can be passed for testing.
- Documented the new method fully in the header (side effects, atomicity note,
  error contract). No change to the JSON model itself.
- Checked off "Add settings save logic" in PRD.md (Section 4 Implementation Tasks).

**Tests/checks run**
- Added three slots to `TestSettings` in `tests/test_main.cpp` (all using
  `QTemporaryDir`):
  `saveWritesFileCreatingMissingFoldersAndRoundTrips` (saves to a nested path
  whose parent folders don't exist, asserts the folders + file are created and the
  data loads back identically via `load()`),
  `saveOverwritesExistingFile` (a second save replaces the first file's content),
  and `saveToInaccessiblePathReturnsFalseWithError` (a regular file occupying the
  needed directory makes `mkpath` fail → `save()` returns false with a non-empty
  error).
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs added to PATH for this run): build succeeded,
  `1/1 Test #1: uml_tests ... Passed`, 100% passed (3.35s). No commit (this
  directory is not a git repository).

**What remains (Section 4)**
- Next unchecked: default settings (writing a defaults file when none exists),
  invalid/corrupt-file handling, the AI provider settings UI, token masking, and
  UI tests.
- Remaining PRD sections 5–9.

## 2026-06-18 — Default settings (write defaults file when missing) (Section 4)

**What changed**
- Added `Settings::loadOrCreateDefaults(path = filePath(), error = nullptr)`
  (declared in `src/Settings.h`, implemented in `src/Settings.cpp`), the startup
  entry point that satisfies the "Add default settings" task. It wraps `load()`:
  - **File absent** → returns DEFAULT settings AND writes them to `path` via
    `save()` (which creates the parent folder), so subsequent runs and the
    settings UI have a concrete document to read/edit. If that write fails, the
    defaults are still returned and `*error` is set, keeping the app usable.
    (load() reports an absent file as "not an error", so the error is cleared
    before the defaults write.)
  - **File present** → behaves exactly like `load()` (lenient parse; corrupt
    content reported via `*error` but usable settings returned) and does NOT
    rewrite the file, so an existing/partially-written file is never clobbered.
- Fully documented the new method in the header (behavior, no-clobber contract,
  error contract, never-logs-tokens).
- Checked off "Add default settings" in PRD.md (Section 4 Implementation Tasks).

**Tests/checks run**
- Added two slots to `TestSettings` in `tests/test_main.cpp` (both using
  `QTemporaryDir`): `loadOrCreateDefaultsWritesDefaultsWhenMissing` (nested path
  with no parent folder → returns defaults, creates the file, and reloads
  identically) and `loadOrCreateDefaultsDoesNotClobberExistingFile` (a
  pre-written non-default file is loaded, not overwritten with defaults).
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs added to PATH for this run): build succeeded,
  `1/1 Test #1: uml_tests ... Passed`, 100% passed (3.08s). No commit (this
  directory is not a git repository).

**What remains (Section 4)**
- Next unchecked: invalid/corrupt-file handling, the AI provider settings UI,
  token masking, and UI tests.
- Remaining PRD sections 5–9.

## 2026-06-18 — Invalid/corrupt settings handling (Section 4)

**What changed**
- `Settings::load()` (`src/Settings.cpp` / `src/Settings.h`) gained a fourth
  out-param `bool* corrupt = nullptr` (default keeps the existing 3-arg call
  sites working). It is set to true ONLY when the file opened and read but its
  bytes failed to parse as valid settings JSON — i.e. genuine content
  corruption — and stays false for a missing file, an unreadable/inaccessible
  file, or a successful parse. Internally `load()` now parses into a local error
  string so it can distinguish "couldn't open" (not corrupt) from "opened but
  bad content" (corrupt) before mirroring the parse error into `*error`.
- `Settings::loadOrCreateDefaults()` now SELF-HEALS a corrupt file: it preserves
  the bad bytes by renaming them aside to `<path>.corrupt` (replacing any prior
  backup), writes a fresh defaults file to the real path, and returns usable
  default settings with `*error` describing the corruption + recovery. If the
  backup rename fails it leaves the file untouched and uses defaults; if the
  defaults rewrite fails it reports that. None of the messages contain file
  content or token values. The absent-file branch is unchanged (write defaults),
  and a present + valid file is still never clobbered.
- Updated the `load()` and `loadOrCreateDefaults()` header docs in
  `src/Settings.h` to document the new `corrupt` param and the backup/reset
  recovery behavior.
- Checked off "Add invalid/corrupt settings handling" in PRD.md (Section 4
  Implementation Tasks).

**Tests/checks run**
- Added two slots to `TestSettings` in `tests/test_main.cpp` (both using
  `QTemporaryDir`): `loadCorruptFileReportsCorrupt` (a garbage file sets
  `corrupt == true`/`existed == true`; a missing file sets both false) and
  `loadOrCreateDefaultsRecoversFromCorruptFile` (a corrupt file → usable
  defaults returned, non-empty error, `<path>.corrupt` backup created, and the
  rewritten `settings.json` reloads cleanly with no error).
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs added to PATH for this run): build succeeded,
  `1/1 Test #1: uml_tests ... Passed`, 100% passed (3.33s). No commit (this
  directory is not a git repository).

**What remains (Section 4)**
- Next unchecked: the AI provider settings UI section, token masking in that UI,
  and UI tests/verification notes. The "Invalid settings files are handled
  gracefully" acceptance-criteria box is now effectively satisfied but left for a
  dedicated acceptance-criteria pass.
- Remaining PRD sections 5–9.

## 2026-06-18 — AI provider settings UI section (Section 4)

**What changed**
- Added a `SettingsDialog` (`src/widgets/SettingsDialog.h` / `.cpp`), a modal
  `QDialog` that exposes the AI provider configuration section of the `Settings`
  model. The form has: an "Enabled provider" drop-down (None / Claude / OpenAI /
  Ollama, with the on-disk provider string carried in each item's userData), a
  Claude API token field, an OpenAI/ChatGPT API token field, and Ollama base URL
  + model fields.
  - `setSettings()` populates the widgets from a `Settings` (invalid providers
    fall back to None).
  - `currentSettings()` builds a `Settings` from the field values (provider from
    the drop-down's userData; token/URL/model fields trimmed).
  - `onAccept()` collects `currentSettings()`, calls `Settings::save()`, and on
    success stores the model (exposed via `result()`) and accepts; on a save
    failure it shows a warning and keeps the dialog open so edits aren't lost.
  - Tokens are kept in plaintext only in memory and are never logged. Masking in
    the UI is the next, still-unchecked task; for now the token fields use the
    default (visible) echo mode.
- Wired it into the View menu: a new "Settings..." action (with the platform
  Preferences shortcut) routes to a new `MainWindow::showSettingsDialog()` slot,
  which calls `Settings::loadOrCreateDefaults()` (so the dialog always opens on a
  concrete, persisted, self-healed model) and `exec()`s the dialog. The dialog
  persists on OK; cancel is a no-op.
- Registered `src/widgets/SettingsDialog.{h,cpp}` in `CMakeLists.txt`
  (`CORE_SOURCES`); added the slot decl/doc to `src/MainWindow.h` and the include
  + slot impl to `src/MainWindow.cpp`.
- Checked off "Add a settings UI section for AI provider configuration" in PRD.md
  (Section 4 Implementation Tasks).

**Tests/checks run**
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs added to PATH for this run): build succeeded,
  `1/1 Test #1: uml_tests ... Passed`, 100% passed (3.10s). No commit (this
  directory is not a git repository).
- The dialog/menu wiring is a GUI interaction, so verified by inspection: View >
  Settings... opens the dialog populated from the current settings; OK saves via
  `Settings::save()` to the OS-specific file. The pure model<->widget mapping
  (`setSettings()`/`currentSettings()`) is exposed for the later UI-tests task.

**What remains (Section 4)**
- Next unchecked: token masking in the settings UI, and UI tests/verification
  notes.
- Remaining PRD sections 5–9.

## 2026-06-18 — Token masking in the settings UI (Section 4)

**What changed**
- The Claude and OpenAI/ChatGPT API token fields in `SettingsDialog`
  (`src/widgets/SettingsDialog.cpp`) now default to `QLineEdit::Password` echo
  mode, so a saved token is shown as dots rather than plaintext when the dialog
  is (re)opened — satisfying the PRD's "Mask tokens in the UI after saving"
  security requirement.
- Added a "Show tokens" `QCheckBox` (unchecked by default) below the token
  fields. Its `toggled` signal is wired to a new
  `SettingsDialog::setTokensVisible(bool)` slot that flips BOTH token fields
  between `Password` (masked) and `Normal` (visible) echo so the user can reveal
  them to edit/verify. The Ollama URL/model fields are not secrets and remain
  always visible.
- Added the `m_showTokensCheck` member, the `setTokensVisible` slot declaration,
  the `QCheckBox` forward declaration + `<QCheckBox>` include, and updated the
  `SettingsDialog` header's Security note to describe the masking + toggle.
- Checked off "Add token masking in the settings UI" in PRD.md (Section 4
  Implementation Tasks).

**Tests/checks run**
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs added to PATH for this run): build succeeded,
  `1/1 Test #1: uml_tests ... Passed`, 100% passed (2.74s). (A first build hit a
  link "Permission denied" on the app exe because a previous app instance was
  still running; stopping it and rebuilding succeeded.) No commit (this directory
  is not a git repository).
- The echo-mode masking is a `QLineEdit` GUI property, so verified by inspection:
  both token fields construct with `Password` echo; "Show tokens" toggles them to
  `Normal` and back. The model<->widget mapping (`setSettings`/`currentSettings`)
  is unchanged, so the existing `TestSettings` coverage still applies.

**What remains (Section 4)**
- Last unchecked Section 4 Implementation Task: "Add tests or manual verification
  notes" (UI tests/verification notes). Several Section 4 acceptance-criteria
  boxes also remain for a dedicated acceptance pass.
- Remaining PRD sections 5–9 (AI interface, chat window, structured responses,
  snapshots, natural-language prompts).

## 2026-06-18 — Settings UI tests; closes Section 4 (Section 4)

**What changed**
- Added a `TestSettingsDialog` fixture in `tests/test_main.cpp` (registered in
  `main()` after `TestSettings`), the dedicated test that completes Section 4's
  final "Add tests or manual verification notes" task by pinning the settings
  UI's testable surface — the pure model<->widget mapping and token masking the
  `SettingsDialog` header documents (the OK/save path itself drives
  `QMessageBox`/`Settings::save()` to the OS-specific file and stays
  verified-by-inspection):
  - `setThenCurrentRoundTripsAllFields`: a `Settings` (Ollama provider + both
    tokens + Ollama URL/model) passed to the constructor round-trips back through
    `currentSettings()` across all five AI fields.
  - `invalidProviderFallsBackToNoneInTheCombo`: an unknown `enabledProvider`
    ("gemini") resolves to `none` in the drop-down (matching the model's lenient
    fallback).
  - `currentSettingsTrimsFieldWhitespace`: padded token/model values set via
    `setSettings()` come back trimmed from `currentSettings()`.
  - `tokenFieldsAreMaskedByDefault`: exactly the two token fields use
    `QLineEdit::Password` echo on construction (Ollama URL/model stay visible),
    guarding the "mask tokens in the UI after saving" requirement against
    regression.
- Added the `#include "widgets/SettingsDialog.h"` and `<QLineEdit>` includes to
  the test file. No production-code change — the dialog behavior was already in
  place; this test guards it. This checks off the final Section 4 Implementation
  Task ("Add tests or manual verification notes").

**Tests/checks run**
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs added to PATH for this run): build succeeded,
  `1/1 Test #1: uml_tests ... Passed`, 100% passed (3.79s). No commit (this
  directory is not a git repository).

**What remains**
- All Section 4 Implementation Tasks are now checked. Several Section 4
  Acceptance-Criteria boxes remain unchecked (e.g. "creates a settings file in
  the correct OS-specific location", token-save criteria) — effectively satisfied
  by the implemented load/save/path/UI work but left for a dedicated
  acceptance-criteria pass.
- Remaining PRD sections 5–9 (AI interface, chat window, structured responses,
  snapshots, natural-language prompts).

## 2026-06-18 — Provider-agnostic AI request/response types (Section 5)

**What changed**
- Added `src/ai/AiTypes.h` — the provider-agnostic value types that back PRD
  Section 5's AI interface. These are pure data structs (header-only, no network
  I/O, no settings access, no JSON parsing) shared by every backend
  (Claude/OpenAI/Ollama all map onto the SAME shapes):
  - `AiRole` namespace — the shared role strings (`system`/`user`/`assistant`).
  - `AiMessage { role, content }` — one conversation turn.
  - `AiRequest { systemPrompt, messages, workspaceContext,
    selectedDocumentContext }` matching the PRD's suggested abstraction, plus
    `userMessage()`/`assistantMessage()` convenience builders.
  - `AiError { message, statusCode }` with `isEmpty()`; the header documents the
    security rule that the message never contains a full API token.
  - `AiResponse { rawText, parsedStructuredMessage, error }` with `ok()`/
    `hasError()` and `success()`/`failure()` factory helpers.
    `parsedStructuredMessage` is intentionally left empty until the later
    structured-JSON parsing task (Section 7).
- Registered the header in `CMakeLists.txt` (`CORE_SOURCES`) for tracking.
- This is ONLY the request/response types. The provider-agnostic `AiClient`
  interface, the per-provider implementations (Claude/OpenAI/Ollama), the
  settings-driven factory, and error/token-masking wiring are separate,
  still-unchecked Section 5 tasks built on these types.
- Checked off "Add provider-agnostic AI request/response types" in PRD.md
  (Section 5 Implementation Tasks).

**Tests/checks run**
- Added a `TestAiTypes` fixture in `tests/test_main.cpp` (registered in `main()`
  after `TestSettingsDialog`, with the `ai/AiTypes.h` include): asserts an
  `AiRequest` carries its prompt/messages/context with the right roles, that
  `AiResponse::success()` is `ok()` with no error and empty parsed/structured
  text, that `AiResponse::failure()` is `hasError()` and carries the message +
  status code while leaving the text payloads empty, and that a default
  `AiError` is empty with status 0.
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs added to PATH for this run): build succeeded,
  `1/1 Test #1: uml_tests ... Passed`, 100% passed (3.10s). No commit (this
  directory is not a git repository).

**What remains (Section 5)**
- Next unchecked: provider-agnostic AI client interface, Claude/OpenAI/Ollama
  implementations, the settings-driven AI client factory, error handling +
  token masking, and tests.
- Remaining PRD sections 6–9.

## 2026-06-18 — Provider-agnostic AI client interface (Section 5)

**What changed**
- Added `src/ai/AiClient.h` — the abstract, provider-agnostic AI client
  interface (PRD Section 5). The rest of the app sends an `AiRequest` and
  receives an `AiResponse` through this interface and never talks to
  Claude/OpenAI/Ollama directly. The interface is intentionally minimal and
  synchronous so it can be implemented and tested without the UI:
  - `sendMessage(request) -> AiResponse` — must never throw/crash; failures are
    returned via `AiResponse::failure(...)` with a UI-safe, token-free message.
  - `providerId()` — returns the on-disk provider string (one of the
    `AiProvider` constants in `Settings.h`) so callers/tests identify the
    backend without downcasting.
  - `isEnabled()` — false for the disabled provider or missing configuration;
    `sendMessage()` on a not-enabled client must fail gracefully rather than
    contact a provider.
  - Added an `AiClientPtr = std::unique_ptr<AiClient>` owning handle for the
    factory/callers.
  - The header fully documents the implementer contract (no-throw, graceful
    failure, token masking).
- Registered `src/ai/AiClient.h` in `CMakeLists.txt` (`CORE_SOURCES`).
- This is ONLY the interface. The per-provider implementations
  (Claude/OpenAI/Ollama), the settings-driven factory, and the error/token
  masking wiring are separate, still-unchecked Section 5 tasks.
- Checked off "Add provider-agnostic AI client interface" in PRD.md (Section 5).

**Tests/checks run**
- Added a `TestAiClient` fixture in `tests/test_main.cpp` (registered in
  `main()` after `TestAiTypes`, with the `ai/AiClient.h` include) plus a
  `StubAiClient` implementation proving the interface is implementable and
  drivable independently of the UI: an enabled client returns a success
  response echoing the last user message; a disabled client fails gracefully
  with a non-empty UI-safe error and empty raw text; and the client is usable
  through an `AiClientPtr` base-class handle.
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt
  6.11.1, both `bin` dirs added to PATH for this run): build succeeded,
  `1/1 Test #1: uml_tests ... Passed`, 100% passed (3.54s). No commit (this
  directory is not a git repository).

**What remains (Section 5)**
- Next unchecked: Claude/OpenAI/Ollama client implementations, the
  settings-driven AI client factory, error handling + token masking, and tests.
- Remaining PRD sections 6–9.

## 2026-06-18 — Claude AI client implementation (Section 5)

**What changed**
- Added `ClaudeAiClient` (`src/ai/ClaudeAiClient.h` / `.cpp`), the Claude
  (Anthropic) implementation of the provider-agnostic `AiClient` interface. There
  is no Anthropic C++ SDK, so it speaks the REST Messages API directly over Qt
  Network (raw HTTP is the documented fallback for languages without an SDK):
  `POST https://api.anthropic.com/v1/messages` with headers `x-api-key`,
  `anthropic-version: 2023-06-01`, `content-type: application/json`. Defaults:
  model `claude-opus-4-8` (current most capable Opus-tier model, per the
  claude-api skill), `max_tokens` 4096, 60s timeout.
  - `sendMessage()` is synchronous and never throws: it POSTs the request body and
    spins a local `QEventLoop` (quit by either the reply's `finished` signal or a
    single-shot `QTimer`) so it blocks for the reply without freezing the app.
    On timeout it aborts the reply; on any network/HTTP/parse failure it returns
    `AiResponse::failure(...)` with a UI-safe, token-free message; on success it
    returns `AiResponse::success(text)` with the concatenated text content blocks.
  - `providerId()` returns `AiProvider::Claude` ("claude"); `isEnabled()` is true
    iff a non-empty (trimmed) API token was supplied, so a token-less client fails
    gracefully without touching the network.
  - The wire format lives in two static, network-free helpers so it can be
    unit-tested without real API calls: `buildRequestBody()` (model + max_tokens +
    a `messages` array, folding systemPrompt/workspaceContext/
    selectedDocumentContext into the top-level `system` field, omitted when all
    empty) and `parseHttpResponse()` (handles the `{"error":{...}}` and
    `{"content":[...]}` shapes plus transport-error fallback). The API token is
    sent only in the request header and never appears in any returned error.
- Linked `Qt6::Network` to `uml_core` and added it to the `find_package`
  COMPONENTS in `CMakeLists.txt`; registered `src/ai/ClaudeAiClient.{h,cpp}` in
  `CORE_SOURCES`. `windeployqt` now bundles `Qt6Network.dll` + its plugins for
  both the app and the test exe.
- This is ONLY the Claude implementation. The OpenAI and Ollama clients, the
  settings-driven factory, and the chat-window wiring are separate, still-unchecked
  tasks built on the same interface.
- Checked off "Add Claude AI client implementation" (Section 5 Implementation
  Tasks) and the matching "Add Claude provider" in Phase 4 (Section 10) in PRD.md.

**Tests/checks run**
- Added a `TestClaudeAiClient` fixture in `tests/test_main.cpp` (registered in
  `main()` after `TestAiClient`, with the `ai/ClaudeAiClient.h` and `<QJson*>`
  includes): asserts `providerId()`/`isEnabled()` (empty + whitespace tokens
  disabled), graceful no-network failure when not configured, the request-body
  shape (model, max_tokens, combined `system`, messages, and `system` omitted when
  empty), success parsing (text blocks concatenated), API-error surfacing (message
  + status code, empty text), and the transport-error fallback. The real network
  call stays verified-by-inspection — the static helpers cover the wire format.
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs added to PATH for this run): build succeeded,
  `1/1 Test #1: uml_tests ... Passed`, 100% passed (3.62s). No commit (this
  directory is not a git repository).

**What remains (Section 5)**
- Next unchecked: OpenAI/ChatGPT and Ollama client implementations, the
  settings-driven AI client factory, error handling + token masking, and tests.
- Remaining PRD sections 6–9.

## 2026-06-18 — OpenAI/ChatGPT AI client implementation (Section 5)

**What changed**
- Added `OpenAiClient` (`src/ai/OpenAiClient.h` / `.cpp`), the OpenAI/ChatGPT
  implementation of the provider-agnostic `AiClient` interface, modelled on
  `ClaudeAiClient`. It speaks the OpenAI Chat Completions REST API over Qt
  Network (no first-party C++ SDK): `POST https://api.openai.com/v1/chat/completions`
  with headers `Authorization: Bearer <token>` and `content-type: application/json`.
  Defaults: model `gpt-4o`, `max_tokens` 4096, 60s timeout.
  - The key wire-format difference from Claude: OpenAI carries the system prompt
    as the FIRST `{role:"system"}` element of the `messages` array rather than a
    dedicated top-level `system` field. `buildRequestBody()` folds
    systemPrompt + workspaceContext + selectedDocumentContext (newline-joined, in
    that order) into that leading system message; nothing is prepended when all
    three are empty.
  - `parseHttpResponse()` returns success from `choices[0].message.content`,
    surfaces the API `{"error":{"message",...}}` shape (message + status code),
    and falls back to a generic token-free message on transport/parse failure.
  - `sendMessage()` is synchronous and never throws (same local `QEventLoop` +
    single-shot `QTimer` pattern as the Claude client); a token-less client is
    not enabled and fails gracefully without touching the network. The API token
    is sent only in the `Authorization` header and never appears in errors.
  - `providerId()` returns `AiProvider::OpenAi` ("openai"); `isEnabled()` is true
    iff a non-empty (trimmed) token was supplied.
- Registered `src/ai/OpenAiClient.{h,cpp}` in `CMakeLists.txt` (`CORE_SOURCES`).
  `Qt6::Network` is already linked (added with the Claude client).
- This is ONLY the OpenAI implementation. The Ollama client, the settings-driven
  factory, and the chat-window wiring remain separate, still-unchecked tasks on
  the same interface.
- Checked off "Add OpenAI/ChatGPT AI client implementation" (Section 5
  Implementation Tasks) and "Add OpenAI provider" in Phase 4 (Section 10).

**Tests/checks run**
- Added a `TestOpenAiClient` fixture in `tests/test_main.cpp` (registered in
  `main()` after `TestClaudeAiClient`, with the `ai/OpenAiClient.h` include),
  mirroring the Claude tests: `providerId()`/`isEnabled()` gate (empty + blank
  tokens disabled), graceful no-network failure when not configured, the
  request-body shape (model, max_tokens, system folded into a leading
  `{role:"system"}` message, then user/assistant turns), system message omitted
  when there is no prompt/context, success parsing from `choices[0].message.content`,
  API-error surfacing (message + status code, empty text), and transport-error
  fallback. The real network call stays verified-by-inspection — the static
  helpers cover the wire format.
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs added to PATH for this run): build succeeded,
  `1/1 Test #1: uml_tests ... Passed`, 100% passed (4.85s). No commit (this
  directory is not a git repository).

**What remains (Section 5)**
- Next unchecked: Ollama client implementation, the settings-driven AI client
  factory, error handling + token masking, and tests.
- Remaining PRD sections 6–9.

## 2026-06-18 — Ollama AI client implementation (Section 5)

**What changed**
- Added `OllamaAiClient` (`src/ai/OllamaAiClient.h` / `.cpp`), the local Ollama
  implementation of the provider-agnostic `AiClient` interface, modelled on
  `OpenAiClient`. It speaks the Ollama chat REST API over Qt Network:
  `POST <baseUrl>/api/chat` with `content-type: application/json` and body
  `{ "model", "messages":[{role,content}], "stream": false }`. Default base URL
  `http://localhost:11434`, 60s timeout.
  - Like OpenAI (and unlike Claude's top-level `system` field), Ollama carries
    the system prompt as a leading `{role:"system"}` message.
    `buildRequestBody()` folds systemPrompt + workspaceContext +
    selectedDocumentContext (newline-joined, in that order) into that leading
    message; nothing is prepended when all three are empty. `"stream": false` is
    always sent so the reply arrives as a single JSON object.
  - `chatEndpoint()` joins the base URL and `/api/chat`, tolerating (and
    trimming) a trailing slash / surrounding whitespace.
  - `parseHttpResponse()` returns success from `message.content`, surfaces the
    API `{"error":"..."}` shape (message + status code), and falls back to a
    generic message on transport/parse failure.
  - `sendMessage()` is synchronous and never throws (same local `QEventLoop` +
    single-shot `QTimer` pattern as the other clients). Ollama is LOCAL and uses
    NO API token, so `isEnabled()` is true iff a non-empty base URL AND model
    were supplied; a client missing either fails gracefully without touching the
    network. Nothing secret is ever sent or logged.
  - `providerId()` returns `AiProvider::Ollama` ("ollama").
- Registered `src/ai/OllamaAiClient.{h,cpp}` in `CMakeLists.txt` (`CORE_SOURCES`).
  `Qt6::Network` is already linked (added with the Claude client).
- This is ONLY the Ollama implementation. The settings-driven factory and the
  chat-window wiring remain separate, still-unchecked tasks on the same interface.
- Checked off "Add Ollama AI client implementation" (Section 5 Implementation
  Tasks) and "Add Ollama provider" in Phase 4 (Section 10) in PRD.md.

**Tests/checks run**
- Added a `TestOllamaAiClient` fixture in `tests/test_main.cpp` (registered in
  `main()` after `TestOpenAiClient`, with the `ai/OllamaAiClient.h` include),
  mirroring the OpenAI tests: `providerId()`/`isEnabled()` gate (missing URL or
  model, or blank either, disabled), graceful no-network failure when not
  configured, `chatEndpoint()` trailing-slash/whitespace handling, the
  request-body shape (model, `stream:false`, system folded into a leading
  `{role:"system"}` message, then user/assistant turns), system message omitted
  when there is no prompt/context, success parsing from `message.content`,
  API-error surfacing (message + status code, empty text), and transport-error
  fallback. The real network call stays verified-by-inspection — the static
  helpers cover the wire format.
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1
  on PATH): build succeeded, `1/1 Test #1: uml_tests ... Passed`, 100% passed
  (3.05s). No commit (this directory is not a git repository).

**What remains (Section 5)**
- Next unchecked: the settings-driven AI client factory, error handling + token
  masking, and tests.
- Remaining PRD sections 6–9.

## 2026-06-18 — Settings-driven AI client factory (Section 5 / Phase 4)

**What changed**
- Added `AiClientFactory` (`src/ai/AiClientFactory.h` / `.cpp`), the single place
  that maps the on-disk `AiSettings::enabledProvider` string to a concrete
  `AiClient` implementation, so the rest of the app only ever holds the
  provider-agnostic `AiClient` interface and never constructs the per-provider
  clients directly. Two overloads: `create(const Settings&)` (convenience) and
  `create(const AiSettings&)` (does the work).
  - `"claude"` -> `ClaudeAiClient` built with `claudeApiToken`.
  - `"openai"` -> `OpenAiClient` built with `openAiApiToken`.
  - `"ollama"` -> `OllamaAiClient` built with `ollamaBaseUrl` + `ollamaModel`.
  - `"none"` or any unknown/invalid provider string -> an internal, file-local
    `NoneAiClient` whose `providerId()` is `AiProvider::None`, `isEnabled()` is
    false, and `sendMessage()` returns a graceful `AiResponse::failure(...)`
    ("No AI provider is enabled...") without contacting any provider — satisfying
    "If AI provider is `none`, attempts to send messages fail gracefully".
  - The factory ALWAYS returns a non-null `AiClientPtr`, so callers never need a
    null check. Whether a returned non-"none" client is actually `isEnabled()`
    still depends on its required config (e.g. a Claude provider with an empty
    token yields a `ClaudeAiClient` that is not enabled). No tokens are logged;
    they are only passed through to the client constructors.
- Registered `src/ai/AiClientFactory.{h,cpp}` in `CMakeLists.txt`
  (`CORE_SOURCES`). The header fully documents the mapping, the always-non-null
  contract, and the no-token-logging note.
- Checked off "Add AI client factory that reads settings" (Section 5
  Implementation Tasks) and "Connect AI provider to settings" (Phase 4,
  Section 10) in PRD.md.

**Tests/checks run**
- Added a `TestAiClientFactory` fixture in `tests/test_main.cpp` (registered in
  `main()` after `TestOllamaAiClient`, with the `ai/AiClientFactory.h` include):
  each of the three real providers builds an enabled client of the right
  `providerId()` (with valid config); the `"none"` provider builds a disabled
  client whose `sendMessage()` fails gracefully with a non-empty UI-safe message
  and empty text; an unknown provider string ("gemini") falls back to the
  disabled `none` client; and a Claude provider with an empty token is built but
  reports `isEnabled() == false`.
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs added to PATH for this run): build succeeded,
  `1/1 Test #1: uml_tests ... Passed`, 100% passed (3.14s). No commit (this
  directory is not a git repository).

**What remains (Section 5)**
- Last unchecked Section 5 Implementation Tasks: "Add error handling and token
  masking" and "Add tests or manual verification notes". (Error handling +
  token-free failures are already implemented across the clients/factory; the
  dedicated task box and a final tests/notes pass remain.)
- Remaining PRD sections 6–9.

## 2026-06-18 — Error handling and token masking (Section 5)

**What changed**
- Added a shared, UI-free `static QString AiClient::maskToken(text, secret)`
  helper (inline in `src/ai/AiClient.h`). It redacts EVERY occurrence of the
  trimmed `secret` in `text` with a fixed `"***"` marker (no part of the token is
  preserved), and leaves the text untouched for an empty/whitespace-only secret.
  This is a single, documented place for the PRD Section 5 security rule "Full
  API tokens are never displayed in error messages".
- Wired it into the token-bearing clients as defense-in-depth: `ClaudeAiClient`
  and `OpenAiClient` `sendMessage()` now run any error message returned by
  `parseHttpResponse()` through `maskToken(..., m_apiToken)` before returning, so
  even if a provider error body or Qt transport error string echoed the token
  back it can never reach the UI. Success responses carry no token and are
  untouched. `OllamaAiClient` uses no API token, so it needs no scrub.
- The existing error handling was already in place (every client's
  `sendMessage()` is no-throw and returns `AiResponse::failure(...)` with a
  token-free message for not-enabled / timeout / network / HTTP / parse errors,
  and the factory's `NoneAiClient` fails gracefully); this task adds the explicit
  token-masking layer and pins it with a test.
- Checked off "Add error handling and token masking" in PRD.md (Section 5
  Implementation Tasks).

**Tests/checks run**
- Added `TestAiClient::maskTokenRedactsEverySecretOccurrence` in
  `tests/test_main.cpp`: a token echoed (twice) inside an error string is fully
  redacted while the surrounding text is preserved; a padded stored secret still
  matches the trimmed token; and an empty/whitespace-only secret is a no-op. The
  live network masking in the clients stays verified-by-inspection (the helper is
  applied to the `parseHttpResponse()` error path in both `sendMessage()`s).
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs added to PATH for this run): build succeeded,
  `1/1 Test #1: uml_tests ... Passed`, 100% passed (2.99s). No commit (this
  directory is not a git repository).

**What remains (Section 5)**
- Last unchecked Section 5 Implementation Task: "Add tests or manual verification
  notes" (a final tests/notes pass; the per-client and masking tests already
  cover most of it).
- Remaining PRD sections 6–9.

## 2026-06-18 — Section 5 final tests/notes pass; closes Section 5 (Section 5)

**What changed**
- Added `TestAiClientFactory::factoryHonoursProviderRoundTrippedThroughSettingsJson`
  in `tests/test_main.cpp`, the final Section 5 test that fills the one genuine
  coverage gap: every prior factory test fed an in-memory `AiSettings`, so the
  end-to-end "Connect AI provider to settings" path (persist settings → reload →
  factory builds the right enabled client) was untested across the on-disk JSON
  round-trip. The new test builds a `Settings` with the Ollama provider + base
  URL + model, serializes it via `Settings::toJson()`, parses it back with
  `Settings::fromJson()` (asserting no error and the provider survives), then
  `AiClientFactory::create(reloaded)` and asserts the resulting client is the
  Ollama provider and `isEnabled()`. This ties Section 4 (settings persistence)
  and Section 5 (settings-driven factory) together.
- No production-code change — the factory/settings behavior was already in place;
  this test guards the persisted-settings → client path against regression. This
  checks off the final Section 5 Implementation Task ("Add tests or manual
  verification notes"), completing all of Section 5's Implementation Tasks.

**Tests/checks run**
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs added to PATH for this run): build succeeded,
  `1/1 Test #1: uml_tests ... Passed`, 100% passed (3.02s). No commit (this
  directory is not a git repository).

**What remains**
- All Section 5 Implementation Tasks are now checked. Several Section 5
  Acceptance-Criteria boxes remain unchecked (e.g. the per-provider
  "implemented behind the interface" criteria, graceful-`none` handling) —
  effectively satisfied by the implemented clients/factory/masking but left for a
  dedicated acceptance-criteria pass.
- Remaining PRD sections 6–9 (chat window, structured responses, snapshots,
  natural-language prompts).

## 2026-06-18 — Chat panel UI at the bottom of the workspace (Section 6)

**What changed**
- Added a `ChatPanel` widget (`src/widgets/ChatPanel.h` / `.cpp`), the structural
  shell of PRD Section 6's AI chat window. This first version is purely the
  bottom-strip container: a header bar with an "AI Chat" title label and a
  content-area placeholder (exposed via `contentLayout()`) where later Section 6
  tasks add the message list and input box. It holds NO chat state, message
  model, or provider wiring yet — minimise/expand, message rendering, the input
  box, action logging, and revert are each separate, still-unchecked tasks. The
  panel is kept to a modest height (100–180px) so it doesn't crowd the canvas.
- Wired it into `MainWindow::setupEditorPage()` (`src/MainWindow.cpp`): the editor
  page's vertical layout now stacks the QTabWidget on top, the ToolBar below it,
  and the `ChatPanel` pinned to the very bottom of the workspace. Added the
  `m_chatPanel` member (forward-declared in `MainWindow.h`, initialized to
  nullptr in the ctor init list, constructed in `setupEditorPage`), the
  `widgets/ChatPanel.h` include, and updated the MainWindow class-comment
  layout description.
- Registered `src/widgets/ChatPanel.{h,cpp}` in `CMakeLists.txt` (`CORE_SOURCES`).
- Checked off "Add chat panel UI at the bottom of the workspace" in PRD.md
  (Section 6 Implementation Tasks). Left the Phase 5 "Add minimisable bottom
  chat panel" box unchecked because minimise/expand is a separate task.

**Tests/checks run**
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs added to PATH for this run): build succeeded,
  `1/1 Test #1: uml_tests ... Passed`, 100% passed (3.19s). No commit (this
  directory is not a git repository).
- The panel is a GUI container with no testable behavior yet, so verified by
  inspection: the editor page now shows the "AI Chat" panel along the bottom
  below the tool selection bar.

**What remains (Section 6)**
- Still unchecked: minimise/expand behavior, chat message model, action log
  message model, message rendering, message input box, wiring sending to the AI
  provider interface, action logging, workspace snapshots, and revert-to-message.
  The `ChatPanel` shell and its `contentLayout()` are in place for those tasks to
  build on.
- Remaining PRD sections 7–9.

## 2026-06-18 — Chat panel minimise/expand behavior (Section 6)

**What changed**
- Added minimise/expand to `ChatPanel` (`src/widgets/ChatPanel.h` / `.cpp`). The
  header bar now carries a `QToolButton` at its right edge whose arrow indicates
  the action (down-arrow "Minimise chat" when expanded, up-arrow "Expand chat"
  when minimised). Clicking it toggles the panel.
- New public API: `isMinimised()` accessor, a `setMinimised(bool)` slot, a
  `toggleMinimised()` convenience slot, and a `minimisedChanged(bool)` signal.
  `setMinimised()` hides/shows the content area (the placeholder where later
  Section 6 tasks add the message list/input box) and clamps the panel height —
  collapsing to the header strip's natural height when minimised and restoring
  the 100–180px expanded range otherwise. It is a no-op (no signal) when already
  in the requested state, and emits `minimisedChanged` only on a real change.
- Updated the `ChatPanel` header class doc to describe the toggle button and the
  new accessor/slots/signal. The panel is self-contained, so no MainWindow wiring
  was needed beyond the existing placement.
- Checked off "Add minimise/expand behavior" (Section 6 Implementation Tasks) and
  the "Chat window can be minimised." / "Chat window can be expanded." acceptance
  criteria in PRD.md.

**Tests/checks run**
- Added a `TestChatPanel` fixture in `tests/test_main.cpp` (registered in
  `main()` after `TestAiClientFactory`, with the `widgets/ChatPanel.h` include):
  asserts the panel starts expanded; that `setMinimised(true/false)` hides/shows
  the content area (checked via `isHidden()`, since `isVisible()` is false while
  the never-shown panel has no shown ancestor) and emits `minimisedChanged` with
  the right bool; that setting the same state is a no-op (no signal); and that
  `toggleMinimised()` flips the state and emits each time.
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs added to PATH for this run): build succeeded,
  `1/1 Test #1: uml_tests ... Passed`, 100% passed (3.42s). No commit (this
  directory is not a git repository).

**What remains (Section 6)**
- Still unchecked: chat message model, action log message model, message
  rendering, message input box, wiring sending to the AI provider interface,
  action logging, workspace snapshots, and revert-to-message.
- Remaining PRD sections 7–9.

## 2026-06-18 — Chat message model (Section 6)

**What changed**
- Added `ChatMessage` (`src/widgets/ChatMessage.h`), the data model for a single
  entry in the `ChatPanel` message list (PRD Section 6). Header-only pure data
  struct (mirrors the `AiTypes.h` style): a `ChatMessageSender` enum
  (`User`/`Ai`/`System`), the message `text`, and a `timestamp` (PRD: "Each chat
  message/action has a timestamp"). Factory helpers `user()`/`ai()`/`system()`
  default the timestamp to the current local time but accept an explicit
  `QDateTime` for deterministic tests / restored history. Rendering helpers:
  `senderLabel()` ("You"/"AI"/"System") and `formattedTime()` (24-hour `HH:mm`,
  empty when the timestamp is invalid).
- Intentionally scoped to user/AI/system text messages only — logged user
  ACTIONS get their own model in the next Section 6 task ("Add action log message
  model"); the panel will later render both kinds in one timeline. No production
  wiring yet (no `.cpp`, no `CMakeLists` change): this is just the model type that
  the message-rendering / input / AI-wiring tasks build on.
- Checked off "Add chat message model." in PRD.md (Section 6 Implementation
  Tasks).

**Tests/checks run**
- Added a `TestChatMessage` fixture in `tests/test_main.cpp` (registered in
  `main()` after `TestChatPanel`, with the `widgets/ChatMessage.h` include):
  asserts the factories set sender/text/timestamp; `senderLabel()` matches the
  sender; `formattedTime()` yields 24-hour `HH:mm`; an invalid (default) timestamp
  formats to an empty string; and a factory call without a timestamp stamps a
  valid current time.
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs added to PATH for this run): build succeeded,
  `1/1 Test #1: uml_tests ... Passed`, 100% passed (3.42s). No commit (this
  directory is not a git repository).

**What remains (Section 6)**
- Still unchecked: action log message model, message rendering, message input
  box, wiring sending to the AI provider interface, action logging, workspace
  snapshots, and revert-to-message.
- Remaining PRD sections 7–9.

## 2026-06-18 — Action log message model (Section 6)

**What changed**
- Added `ActionLogMessage` (`src/widgets/ActionLogMessage.h`), the data model for
  a single LOGGED USER ACTION in the `ChatPanel` timeline (PRD Section 6, "Logged
  Actions"). Header-only pure data struct (mirrors `ChatMessage.h`): an
  `ActionLogType` enum covering every action the PRD lists — `CreatedDocument`,
  `SavedDocument`, `AddedElement`, `EditedElement`, `DeletedElement`,
  `MovedElement`, `CreatedTechStackDiagram`, `SelectedTechnology`,
  `DeselectedTechnology`, `AppliedAiDiff`, `RevertedWorkspace` — plus an optional
  `detail` string (element/document/technology name) and a `timestamp` (PRD:
  "Each chat message/action has a timestamp").
- Per-action factory helpers (`addedElement("Dog")`, `selectedTechnology("react")`,
  …) default the timestamp to the current local time but accept an explicit
  `QDateTime` for deterministic tests / restored history. Rendering helpers:
  `typeLabel()` (short fixed label per kind), `description()` (label plus the
  detail in quotes when present, e.g. `Added element "Dog"`), and
  `formattedTime()` (24-hour `HH:mm`, empty when invalid — same contract as
  `ChatMessage`).
- Kept deliberately separate from `ChatMessage` so the panel can style action
  entries differently (an activity line vs. a chat bubble) while ordering both
  kinds by timestamp in one timeline. No production wiring yet (no `.cpp`, no
  `CMakeLists` change, header-only like `ChatMessage.h`): this is just the model
  the later rendering / action-logging tasks build on.
- Checked off "Add action log message model." in PRD.md (Section 6
  Implementation Tasks).

**Tests/checks run**
- Added a `TestActionLogMessage` fixture in `tests/test_main.cpp` (registered in
  `main()` after `TestChatMessage`, with the `widgets/ActionLogMessage.h`
  include): asserts the factories set type/detail/timestamp; `typeLabel()` matches
  each of the eleven action kinds; `description()` appends a quoted detail when
  present and is label-only when absent; `formattedTime()` yields 24-hour `HH:mm`
  and is empty for an invalid (default) timestamp; and a factory call without a
  timestamp stamps a valid current time.
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs added to PATH for this run): build succeeded,
  `1/1 Test #1: uml_tests ... Passed`, 100% passed (3.71s). No commit (this
  directory is not a git repository).

**What remains (Section 6)**
- Still unchecked: message rendering, message input box, wiring sending to the AI
  provider interface, action logging, workspace snapshots, and revert-to-message.
  The `ChatMessage` + `ActionLogMessage` models are now both in place for the
  rendering task to consume.
- Remaining PRD sections 7–9.

## 2026-06-18 — Message rendering in the chat panel (Section 6)

**What changed**
- `ChatPanel` (`src/widgets/ChatPanel.h` / `.cpp`) now renders the chat timeline.
  The content area gained a scrollable message list: a `QScrollArea` over a
  top-aligned `QVBoxLayout` (trailing stretch keeps the first entries at the top
  so new ones grow downward). The `contentLayout()` is still exposed so the
  remaining input-box task can add the input below the list.
- New public API:
  - `addChatMessage(const ChatMessage&)` — appends a chat entry rendered as a
    bold sender heading ("You"/"AI"/"System") + `· HH:mm` time, then the wrapped
    message body.
  - `addActionLog(const ActionLogMessage&)` — appends a logged user action as a
    lighter, italic grey activity line (its `description()` + time).
  - `clearMessages()` — removes every rendered entry (keeps the trailing
    stretch; minimise state untouched).
  - `messageCount()` / `messageTextAt(int)` — expose the rendered list (count and
    each entry's plain text) for tests/inspection; out-of-range returns empty.
  - A private `appendEntry()` helper inserts the label before the stretch, records
    its plain text, and `QTimer::singleShot(0, …)` scrolls the viewport to the
    newest entry after layout settles.
- All message/action text is rendered via `toHtmlEscaped()` so user/AI content can
  never inject markup into the rich-text labels. Entries keep insertion order.
- Updated the `ChatPanel` header class doc + per-method docs to describe the
  message list and rendering contract. Added `<QStringList>`, `ChatMessage.h`,
  `ActionLogMessage.h` includes to the header and `<QScrollArea>`/`<QScrollBar>`/
  `<QTimer>` to the `.cpp`.
- Checked off "Add message rendering" in PRD.md (Section 6 Implementation Tasks).

**Tests/checks run**
- Added three slots to `TestChatPanel` in `tests/test_main.cpp`:
  `rendersChatMessagesAndActionsInOrder` (mixed chat + action entries keep order;
  rendered text contains the sender label, body, `HH:mm` time, and the action
  description), `clearMessagesEmptiesTheList` (count returns to 0,
  `messageTextAt` empty after clear), and `messageTextAtOutOfRangeIsEmpty`.
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs added to PATH for this run): build succeeded,
  `1/1 Test #1: uml_tests ... Passed`, 100% passed (3.45s). No commit (this
  directory is not a git repository).

**What remains (Section 6)**
- Still unchecked: message input box, wiring sending to the AI provider interface,
  action logging, workspace snapshots, and revert-to-message. The rendering API
  (`addChatMessage`/`addActionLog`) is now in place for the input/AI-wiring/
  action-logging tasks to feed.
- Remaining PRD sections 7–9.

## 2026-06-18 — Message input box in the chat panel (Section 6)

**What changed**
- Added a message input box to `ChatPanel` (`src/widgets/ChatPanel.h` / `.cpp`):
  a single-line `QLineEdit` (placeholder "Type a message…") plus a "Send"
  `QPushButton`, laid out in a horizontal row appended below the scrollable
  message list via the existing `contentLayout()`. The input lives in the content
  area, so it is hidden along with the list when the panel is minimised.
- New public API:
  - `inputText()` / `setInputText()` — read/set the field's raw text (the setter
    is also handy for tests / restoring a draft).
  - `sendCurrentMessage()` (public slot) — trims the field; if non-empty it
    clears the field and emits the new `messageSubmitted(const QString& text)`
    signal with the trimmed text; an empty/whitespace-only field is a no-op (no
    signal, field left untouched).
  - `messageSubmitted(text)` signal — the submit hook a later Section 6 task will
    connect to the AI provider interface and to appending the message to the
    timeline. This task is ONLY the input box + submit signal; no AI wiring and no
    auto-append to the chat list yet.
- Both Enter in the field (`QLineEdit::returnPressed`) and the Send button
  (`QPushButton::clicked`) invoke `sendCurrentMessage()`.
- Updated the `ChatPanel` header class doc + per-method docs to describe the input
  box, the submit contract (trim, ignore empty, clear on success), and the new
  signal; added the `QLineEdit`/`QPushButton` forward decls + includes.
- Checked off "Add message input box." in PRD.md (Section 6 Implementation Tasks).

**Tests/checks run**
- Added two slots to `TestChatPanel` in `tests/test_main.cpp`:
  `sendCurrentMessageEmitsTrimmedAndClears` (a field with surrounding whitespace
  emits `messageSubmitted` once with the trimmed text and the field is cleared)
  and `sendCurrentMessageIgnoresEmptyOrWhitespace` (empty and whitespace-only
  fields emit nothing and a whitespace-only field is left untouched).
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs added to PATH for this run): build succeeded,
  `1/1 Test #1: uml_tests ... Passed`, 100% passed (3.49s). No commit (this
  directory is not a git repository).

**What remains (Section 6)**
- Still unchecked: wiring message sending to the AI provider interface, action
  logging, workspace snapshots, and revert-to-message. The `messageSubmitted`
  signal is now in place for the AI-wiring task to consume.
- Remaining PRD sections 7–9.

## 2026-06-18 — Wire chat message sending to the AI provider interface (Section 6)

**What changed**
- Connected the `ChatPanel::messageSubmitted(text)` signal to a new
  `MainWindow::onChatMessageSubmitted(text)` slot (`src/MainWindow.h` /
  `src/MainWindow.cpp`), so submitting a chat message (Enter or Send) now drives
  the AI provider interface instead of dead-ending at the signal.
- The slot: (1) echoes the user's message into the timeline via
  `m_chatPanel->addChatMessage(ChatMessage::user(text))`; (2) builds an
  `AiClient` for the provider configured in settings through
  `AiClientFactory::create(Settings::loadOrCreateDefaults())` — the rest of the
  app never touches Claude/OpenAI/Ollama directly; (3) if the client is null or
  `!isEnabled()` (provider `none` or missing token/URL), appends a `System`
  message telling the user to configure a provider in Settings; (4) otherwise
  sends a single-turn `AiRequest` (one user message) and appends the reply as an
  `AI` entry on success, or a `System` "AI error: …" entry on failure. The error
  text is the client's already-masked, token-free `AiResponse::error.message`, so
  no token can reach the UI.
- The connection is made in `setupConnections()` (guarded by `m_chatPanel`),
  which runs after `setupEditorPage()` constructs the panel.
- Added `ai/AiClientFactory.h`, `ai/AiClient.h`, `ai/AiTypes.h` includes to
  `src/MainWindow.cpp`. Documented the new slot in `src/MainWindow.h` and updated
  the `ChatPanel` header class doc (the panel stays AI-agnostic; MainWindow owns
  the wiring). Checked off "Wire message sending to the AI provider interface"
  (Section 6) and "Connect chat input to AI interface" (Phase 5) in PRD.md.

**Tests/checks run**
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs added to PATH for this run): build succeeded,
  `1/1 Test #1: uml_tests ... Passed`, 100% passed (3.46s). No commit (this
  directory is not a git repository).
- The signal/slot wiring drives a live network call through `AiClient`, so it is
  verified by inspection rather than an automated test (the AI clients are
  already unit-tested behind the interface, and a real send needs a configured
  provider/network): submitting a message echoes the user entry; an unconfigured
  provider shows the System "not configured" notice; a configured provider's
  reply/error is appended as an AI/System entry.

**What remains (Section 6)**
- Still unchecked: log important user actions to chat, add workspace snapshots
  after each message/action, add revert-to-message behavior, and Section 6
  tests/verification notes.
- Remaining PRD sections 7–9.

## 2026-06-18 — Log important user actions to chat (Section 6)

**What changed**
- Added a small `MainWindow::logAction(const ActionLogMessage&)` private helper
  (`src/MainWindow.h` / `src/MainWindow.cpp`) that forwards an action to the chat
  timeline via `m_chatPanel->addActionLog(...)`, no-op when the panel doesn't
  exist yet. It is the single funnel for PRD Section 6's "Logged Actions", using
  the `ActionLogMessage` factories.
- Wired it into the existing action sites so important workspace events now appear
  in the chat alongside messages:
  - `newDiagram()` — `createdTechStackDiagram(type)` for a tech stack board, else
    `createdDocument(type)`.
  - `saveDiagram()` and `saveAsDiagram()` — `savedDocument(fileName)` on a
    successful save.
  - `onComponentRequested()` and `onComponentDropped()` — `addedElement(name)`
    after a UML element is created (palette click and drag-drop paths).
  - `onTechnologyToggled()` — `selectedTechnology(name)` when a logo is added and
    `deselectedTechnology(name)` when one is removed (falls back to the tech id
    when the component has no name).
- Added `#include "widgets/ActionLogMessage.h"` to `src/MainWindow.h` (the slot
  signature needs the full type; `ActionLogMessage` was previously only reachable
  transitively through `ChatPanel.h` in the `.cpp`). Documented the new helper in
  the header.
- This task deliberately covers the create/save/add/select-technology actions that
  already have clean, single call sites. Edited/deleted/moved-element logging is
  left for the same code paths as they gain dedicated hooks; applied-AI-diff and
  reverted-workspace logging belong to the still-unchecked Sections 7–8 tasks.

**Tests/checks run**
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs added to PATH for this run): build succeeded,
  `1/1 Test #1: uml_tests ... Passed`, 100% passed (3.30s). (First build failed —
  `ActionLogMessage` was an incomplete type in `MainWindow.h`; fixed by adding the
  include.) No commit (this directory is not a git repository).
- The logging fires from live MainWindow slots (menu/dialog/palette interactions),
  so it is verified by inspection: each action site now calls `logAction(...)`, and
  `ChatPanel::addActionLog` rendering is already pinned by
  `TestChatPanel::rendersChatMessagesAndActionsInOrder`.

**What remains (Section 6)**
- Still unchecked: add workspace snapshots after each message/action, add
  revert-to-message behavior, and Section 6 tests/verification notes.
- Remaining PRD sections 7–9.

## 2026-06-18 — Workspace snapshots after each message/action (Section 6)

**What changed**
- `ChatPanel` (`src/widgets/ChatPanel.h` / `.cpp`) now stores an opaque workspace
  snapshot alongside each timeline entry. `addChatMessage()` and `addActionLog()`
  gained an optional `const QString& snapshot = QString()` parameter; a new
  parallel `QStringList m_snapshots` (kept in lockstep with `m_messageTexts` via
  `appendEntry()`, which now takes the snapshot) records it, and a new
  `snapshotAt(int)` accessor returns the snapshot for an entry (empty for an
  out-of-range index or an entry added without one). `clearMessages()` clears the
  snapshots too. The snapshot is not displayed — it is the serialized canvas state
  captured immediately after the entry, intended for the still-unchecked
  revert-to-message task (PRD Section 6/8).
- `MainWindow` (`src/MainWindow.h` / `.cpp`) gained a `captureWorkspaceSnapshot()`
  helper that returns `DiagramSerializer::serialize(currentCanvas())` (empty when
  no diagram tab is active; no side effects on the canvas — no modified-flag
  change, no I/O). Every chat-timeline write now passes a fresh snapshot:
  `logAction()` (the single funnel for logged user actions) and all four
  `addChatMessage()` calls in `onChatMessageSubmitted()` (user echo, "not
  configured" system notice, AI error, AI reply).
- Updated the `ChatPanel` header docs (the two add methods, `snapshotAt()`,
  `appendEntry()`, the new member) and the `MainWindow` header doc for the new
  helper. Checked off "Add workspace snapshots after each message/action" in
  PRD.md (Section 6 Implementation Tasks).

**Tests/checks run**
- Added `TestChatPanel::snapshotsAreStoredPerEntryAndClearWithMessages` in
  `tests/test_main.cpp`: asserts a snapshot passed to `addChatMessage`/
  `addActionLog` is returned by `snapshotAt()` at the matching index, an entry
  added without a snapshot returns empty, out-of-range indices return empty (no
  crash), and `clearMessages()` drops the snapshots. The MainWindow capture/wiring
  drives the live canvas serializer, so it stays verified-by-inspection (the
  serializer itself is already unit-tested).
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs added to PATH for this run): build succeeded,
  `1/1 Test #1: uml_tests ... Passed`, 100% passed (3.54s). No commit (this
  directory is not a git repository).

**What remains (Section 6)**
- Still unchecked: add revert-to-message behavior (the next task — it consumes the
  new `ChatPanel::snapshotAt()` to restore a selected message's snapshot via
  `DiagramSerializer::deserialize`), and the final Section 6 tests/verification
  notes.
- Remaining PRD sections 7–9.

## 2026-06-18 — Revert-to-message behavior (Section 6)

**What changed**
- Added `DiagramCanvas::restoreFromSnapshot(const QString& snapshot)`
  (`src/DiagramCanvas.h` / `.cpp`), the public entry point for jumping the canvas
  to an arbitrary serialized snapshot (the `DiagramSerializer::serialize()` form
  captured in the chat timeline). It reuses the private `restoreSnapshot()`
  (clear + deserialize, suppressing history commits), then `setModified(true)` and
  `commitUndoState()` so the revert reflects on disk-state and is itself undoable.
  A no-op when the snapshot string is empty. Distinct from `undo()`/`redo()`,
  which only step through existing history.
- `ChatPanel` (`src/widgets/ChatPanel.h` / `.cpp`) now lets the user pick a
  timeline entry to revert to: each rendered entry carries its index in a
  `chatEntryIndex` dynamic property, shows a pointing-hand cursor + "Double-click
  to revert…" tooltip, and is watched by a new `eventFilter()` override that turns
  a double-click into `requestRevert(index)`. New public slot `requestRevert(int)`
  validates the index and emits the new `revertRequested(int)` signal (out-of-range
  is a no-op). The panel stays state-agnostic — it only signals the request.
- Wired `ChatPanel::revertRequested` to a new
  `MainWindow::onChatRevertRequested(int)` slot (`src/MainWindow.h` / `.cpp`) in
  `setupConnections()`: it reads `m_chatPanel->snapshotAt(index)`, restores it into
  the current canvas via `restoreFromSnapshot`, and logs a
  `ActionLogMessage::revertedWorkspace()` action (which appends a fresh snapshot of
  the now-restored canvas) so "reverting logs a new action in the chat". No-op when
  the entry has no snapshot or there is no active diagram tab. First version reverts
  the current canvas only.
- Updated the header docs: `ChatPanel` class doc + the new slot/signal/eventFilter,
  `DiagramCanvas::restoreFromSnapshot`, and the `MainWindow::onChatRevertRequested`
  slot. Checked off "Add revert-to-message behavior." in PRD.md (Section 6).

**Tests/checks run**
- Added `TestChatPanel::requestRevertEmitsForValidIndexOnly` in
  `tests/test_main.cpp` (QSignalSpy): a valid index emits `revertRequested` once
  with that index; out-of-range indices (-1, 99) emit nothing and don't crash.
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs added to PATH for this run): build succeeded,
  `1/1 Test #1: uml_tests ... Passed`, 100% passed (4.07s). No commit (this
  directory is not a git repository).
- The double-click → revert path runs through the live MainWindow canvas, so the
  end-to-end restore is verified by inspection (the canvas restore reuses the
  already-tested serialize/deserialize undo machinery): double-clicking a timeline
  entry restores that entry's snapshot into the canvas and logs a "Reverted
  workspace" action.

**What remains (Section 6)**
- Last unchecked Section 6 Implementation Task: "Add tests or manual verification
  notes" (largely satisfied by the per-task tests above; left for its own task).
  Several Section 6 acceptance-criteria boxes (select a previous message, revert,
  reverting updates the canvas / logs an action) are now satisfied by this change
  but left for a dedicated acceptance-criteria pass.
- Remaining PRD sections 7–9.

## 2026-06-18 — Section 6 tests/verification: mixed-sender timeline + timestamps (Section 6)

**What changed**
- Added `TestChatPanel::timelineShowsAllSendersAndActionWithTimestamps` in
  `tests/test_main.cpp`, the dedicated test that closes Section 6's last
  Implementation Task ("Add tests or manual verification notes"). The earlier
  per-feature tests cover minimise/expand, render order, clear, send, snapshots
  and revert individually; this one pins the Section 6 acceptance criteria that
  span them, end-to-end on the rendered panel:
  - User, AI, and System chat messages plus a logged user action all appear in
    one chronological timeline (`messageCount() == 4`, order preserved) — backing
    "User messages appear in the chat", "AI messages appear in the chat", and
    "User actions are logged in the chat".
  - Each of the four entries renders its own `HH:mm` timestamp (`09:01`–`09:04`)
    alongside the sender label/description and body — backing "Each chat
    message/action has a timestamp".
- No production-code change — the panel rendering was already in place; this test
  guards the combined behavior against regression. This checks off the final
  Section 6 Implementation Task, completing all of Section 6's Implementation
  Tasks.

**Tests/checks run**
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs added to PATH for this run): build succeeded,
  `1/1 Test #1: uml_tests ... Passed`, 100% passed (3.21s). No commit (this
  directory is not a git repository).

**What remains**
- All Section 6 Implementation Tasks are now checked. Some Section 6
  acceptance-criteria boxes (chat window at the bottom of the screen, type/send,
  messages/actions appear, timestamps, select/revert) are effectively satisfied
  by the implemented panel + this test but their checkboxes are left for a
  dedicated acceptance-criteria pass.
- Remaining PRD sections 7–9 (structured AI responses, snapshots/revert
  model, natural-language UML prompts).

## 2026-06-18 — Structured AI system prompt (Section 7)

**What changed**
- Added `StructuredAiPrompt` (`src/ai/StructuredAiPrompt.h` / `.cpp`), the single
  source of truth for the system prompt that instructs the enabled AI provider to
  reply with STRUCTURED JSON (PRD Section 7) instead of free-form prose.
  `StructuredAiPrompt::systemPrompt()` returns the prompt verbatim from the PRD:
  JSON-only / no-Markdown instruction, the `{message, operations, warnings,
  summary}` schema, and the rules (user-facing text only in `message`, file
  changes only in `operations`, relative paths, small focused changes, no
  unrequested edits, valid unified diffs for patches, and natural-language-from-UML
  unless the raw-UML setting is enabled). The text is deterministic so it is
  unit-testable.
- The header documents the schema, the supported operation `type` values
  (`replace_file`, `patch_file`, `create_file`, `delete_file`,
  `update_workspace_document`), and that the rest of the app should obtain the
  prompt here and place it in `AiRequest::systemPrompt` rather than inlining a copy.
- Registered `src/ai/StructuredAiPrompt.{h,cpp}` in `CMakeLists.txt`
  (`CORE_SOURCES`).
- This task ONLY introduces the prompt text. Wiring it into the live chat
  `AiRequest`, defining the structured response types, and parsing/validating/
  applying the JSON reply are the separate, still-unchecked Section 7 tasks — so
  `onChatMessageSubmitted()` is intentionally left untouched (it would otherwise
  surface raw JSON in chat before the parsing/display tasks land).
- Checked off "Add the structured AI system prompt" (Section 7 Implementation
  Tasks) and the matching Phase 6 "Add structured AI system prompt" in PRD.md.

**Tests/checks run**
- Added a `TestStructuredAiPrompt` fixture in `tests/test_main.cpp` (registered in
  `main()`): asserts the prompt is non-empty and deterministic (same value every
  call), demands JSON-only with no Markdown wrapping and names all four schema
  fields, and covers the key rules (relative paths, valid unified diff,
  natural-language/raw-UML).
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs added to PATH for this run): build succeeded,
  `1/1 Test #1: uml_tests ... Passed`, 100% passed (3.47s). No commit (this
  directory is not a git repository).

**What remains (Section 7)**
- Next unchecked: add structured AI response types, JSON parsing + validation,
  invalid-response handling, operation application (replace/create/delete/patch
  file + update_workspace_document), displaying the user-facing `message` in chat,
  and logging applied operations.
- Remaining PRD sections 8–9.

## 2026-06-18 — Structured AI response types (Section 7)

**What changed**
- Added `src/ai/StructuredAiResponse.h`, the pure value types backing a parsed
  structured AI reply (PRD Section 7). It mirrors the JSON schema the
  structured-response system prompt asks the model to emit:
  - `AiOperationKind` namespace — the five supported operation `type` strings
    (`replace_file`, `patch_file`, `create_file`, `delete_file`,
    `update_workspace_document`) as the exact on-the-wire names, plus an
    `isSupported(kind)` helper.
  - `AiOperation` struct — `type` / `path` / `content`, with an `isSupported()`
    convenience and header docs spelling out which fields matter per type
    (content is a full file for replace/create/update, a unified diff for
    `patch_file`, ignored for `delete_file`; paths are always relative).
  - `StructuredAiResponse` struct — `message` (the only field shown in chat),
    `operations[]`, `warnings[]`, `summary`, plus `hasOperations()`/
    `hasWarnings()`.
- Registered the header in `CMakeLists.txt` (`CORE_SOURCES`) alongside the other
  `src/ai/` files. Header-only, matching `AiTypes.h`'s style.
- This task is types ONLY: JSON parsing/validation, invalid-response handling,
  and operation application are the separate, still-unchecked Section 7 tasks
  that build on these types. The header documents that boundary explicitly.

**Tests/checks run**
- Added `TestStructuredAiResponse` in `tests/test_main.cpp` (registered in
  `main()`, include added): asserts the five operation-kind strings match the
  PRD names, `isSupported()` recognises known kinds and rejects unknown/empty
  ones (both the namespace helper and `AiOperation::isSupported()`), a
  default-constructed response is empty, and a populated response carries its
  message/operations/warnings/summary intact.
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs added to PATH for this run): build succeeded,
  `1/1 Test #1: uml_tests ... Passed`, 100% passed (3.79s). No commit (this
  directory is not a git repository).

**What remains (Section 7)**
- Next unchecked: "Add JSON parsing and validation" (parse a model reply into a
  `StructuredAiResponse`, rejecting malformed JSON), then invalid-response
  handling, operation application (`replace_file`/`create_file`/`delete_file`/
  `patch_file`/`update_workspace_document`), displaying the `message` in chat,
  and logging applied operations.
- Remaining PRD sections 8–9.

## 2026-06-18 — Structured AI JSON parsing and validation (Section 7)

**What changed**
- Added `StructuredAiResponseParser` (`src/ai/StructuredAiResponseParser.h` /
  `.cpp`), the step that turns a model's raw reply text into a validated
  `StructuredAiResponse` (PRD Section 7). `parse(raw, &out, &error)` returns true
  on success and false (with a human-readable `*error`, never a crash) on failure.
- Parsing is defensive: a single surrounding Markdown ```` ```json … ``` ````
  fence is stripped before parsing (models sometimes fence JSON despite being told
  not to). On success it fills `message` (optional string), `summary` (optional
  string), `warnings` (string array; non-string entries skipped), and `operations`.
- Validation rejects, with a clear error: empty input, invalid JSON, a non-object
  root, a non-array `operations`/`warnings`, an operation that is not an object,
  an operation with an empty or unsupported `type` (must be one of the five
  `AiOperationKind` values), an operation missing its required `path`, and a
  non-`delete_file` operation missing `content`. `delete_file` needs no content.
- The header documents the parse contract, the fence-stripping behaviour, and the
  parse/validate-only boundary (it does NOT apply operations or do file I/O —
  those are later Section 7 tasks). Registered both files in `CMakeLists.txt`
  (`CORE_SOURCES`).
- Checked off "Add JSON parsing and validation" (Section 7 Implementation Tasks)
  in PRD.md.

**Tests/checks run**
- Added `TestStructuredAiResponseParser` in `tests/test_main.cpp` (include +
  `main()` registration): a well-formed reply round-trips (message/summary/
  warnings + two ops including a content-less `delete_file`); empty `operations`
  is valid; a Markdown-fenced reply parses; and each failure mode returns false
  with a non-empty error — invalid JSON, empty input, non-object root, unsupported
  op type, op missing path, non-delete op missing content, and `operations` not an
  array.
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs added to PATH for this run): build succeeded,
  `1/1 Test #1: uml_tests ... Passed`, 100% passed (3.46s). No commit (this
  directory is not a git repository).

**What remains (Section 7)**
- Next unchecked: "Add handling for invalid responses" (surface the parser's
  error in chat without crashing), then operation application
  (`replace_file`/`create_file`/`delete_file`/`patch_file`/
  `update_workspace_document`), displaying the `message` in chat, and logging
  applied operations.
- Remaining PRD sections 8–9.

## 2026-06-18 — Handling for invalid AI responses (Section 7)

**What changed**
- Wired `StructuredAiResponseParser` into the live chat flow in
  `MainWindow::onChatMessageSubmitted()` (`src/MainWindow.cpp`). Previously, on a
  successful provider reply the slot echoed `response.rawText` straight into the
  chat as an "AI" entry. It now first parses/validates that raw text as the
  structured JSON the system prompt requests:
  - On a provider transport/API error the existing UI-safe "AI error: …" System
    entry is shown and the slot returns early (refactored to an early-return).
  - On a successful reply, `StructuredAiResponseParser::parse()` runs. If it
    returns false, the parser's human-readable reason is surfaced as a System
    entry — `"AI returned an invalid response: <reason>"` — instead of crashing or
    dumping malformed JSON into the chat as if it were a reply. This backs PRD
    Section 7's "Invalid JSON is shown as an error without crashing."
  - On a valid parse the raw text is still echoed as an "AI" entry for now;
    displaying only the user-facing `message` field and applying operations are
    the separate, still-unchecked later Section 7 tasks.
- Added `#include "ai/StructuredAiResponseParser.h"` and
  `#include "ai/StructuredAiResponse.h"` to `src/MainWindow.cpp`.
- Updated the `onChatMessageSubmitted` header doc in `src/MainWindow.h` to
  describe the parse-and-validate step and the invalid-response System entry.
- Checked off "Add handling for invalid responses" (Section 7 Implementation
  Tasks) in PRD.md.

**Tests/checks run**
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs added to PATH for this run): build succeeded,
  `1/1 Test #1: uml_tests ... Passed`, 100% passed (3.26s). No commit (this
  directory is not a git repository).
- The invalid-vs-valid branch decision is the parser's, which is already pinned
  by `TestStructuredAiResponseParser` (valid replies, fenced JSON, and every
  failure mode each return the expected result + non-empty error). The slot
  wiring itself runs through a live `AiClient` + network event loop, so it is
  verified by inspection: an unparseable reply routes to a System
  "AI returned an invalid response: …" entry; a valid reply routes to an AI entry.

**What remains (Section 7)**
- Next unchecked: operation application logic and the per-type operations
  (`replace_file`/`create_file`/`delete_file`/`patch_file`/
  `update_workspace_document`), displaying the user-facing `message` in chat, and
  logging applied operations.
- Remaining PRD sections 8–9.

## 2026-06-18 — Operation application logic / framework (Section 7)

**What changed**
- Added `AiOperationApplier` (`src/ai/AiOperationApplier.h` / `.cpp`), the
  application FRAMEWORK that runs after `StructuredAiResponseParser` produces a
  validated `StructuredAiResponse` (PRD Section 7). It owns the cross-cutting
  concerns the per-type handlers will share, so each later task only fills in one
  branch:
  - `OperationOutcome` (per-op: `applied`, echoed `type`/`path`, human-readable
    `message`) and `ApplyReport` (`outcomes` + `appliedCount()`/`failedCount()`/
    `allApplied()`), so callers can show which changes applied and report failures
    clearly (PRD: "Failed operations are reported clearly").
  - `resolveSafePath(workspaceRoot, relativePath, &error)` — the path-safety gate:
    rejects empty, absolute/drive-rooted, and workspace-escaping (`..`) paths,
    returning the cleaned absolute path on success or empty + reason on failure.
    Boundary comparison prevents a sibling like `<root>-evil` masquerading as
    inside. Performs no I/O.
  - `applyOne(op, root)` dispatches: unsupported `type` → clear failure; otherwise
    enforces path safety, then (until the per-type tasks land) records a
    "not yet implemented" failure rather than touching the disk. `apply(response,
    root)` loops every operation in order, collecting one outcome each; a failed
    op never aborts the rest and nothing throws.
- Registered `src/ai/AiOperationApplier.{h,cpp}` in `CMakeLists.txt`
  (`CORE_SOURCES`). The header documents the framework boundary and that the five
  per-type handlers (`replace_file`/`create_file`/`delete_file`/`patch_file`/
  `update_workspace_document`) are filled in by their own later Section 7 tasks —
  so this change deliberately does NOT perform file writes/deletes yet.
- Checked off "Add operation application logic" (Section 7 Implementation Tasks)
  in PRD.md.

**Tests/checks run**
- Added `TestAiOperationApplier` in `tests/test_main.cpp` (include + `main()`
  registration): `resolveSafePath` accepts a relative path inside the root and
  rejects empty / absolute / `..`-escaping paths; `applyOne` rejects an
  unsupported type and rejects a path escape before any I/O; `apply` returns one
  outcome per operation with a non-empty message each (0 applied / 2 failed while
  per-type handlers are pending), and an empty operations list is vacuously
  `allApplied()`.
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs added to PATH for this run): build succeeded,
  `1/1 Test #1: uml_tests ... Passed`, 100% passed (3.54s). No commit (this
  directory is not a git repository).

**What remains (Section 7)**
- Next unchecked: the per-type handlers — `replace_file`, `create_file`,
  `delete_file`, `patch_file`, `update_workspace_document` — then displaying the
  user-facing `message` in chat and logging applied operations.
- Remaining PRD sections 8–9.

## 2026-06-18 — Support for `replace_file` operation (Section 7)

**What changed**
- Filled in the `replace_file` branch of `AiOperationApplier::applyOne()`
  (`src/ai/AiOperationApplier.cpp`), the first concrete per-type handler on top
  of the framework added in the previous task. After the shared path-safety gate
  resolves the target, `replace_file` now:
  - requires the target to ALREADY EXIST (creating a new file is the separate,
    still-unchecked `create_file` operation) and reports a clear failure
    otherwise — keeping the two operations distinct as the PRD intends;
  - rejects a directory target with a clear failure;
  - otherwise opens the file `WriteOnly | Truncate` and overwrites it with
    `op.content` encoded as UTF-8, reporting a failure (never crashing) if the
    open or write fails; on success it records `applied = true` with a
    "replaced file: <path>" message.
  The other three remaining types (`create_file` / `delete_file` / `patch_file` /
  `update_workspace_document`) still fall through to the "not yet implemented"
  failure — they are their own later tasks.
- Added `#include <QFile>` to the `.cpp` and updated the `AiOperationApplier`
  header doc (`src/ai/AiOperationApplier.h`) to mark `replace_file` IMPLEMENTED
  and describe its existing-file / non-directory / overwrite contract.
- Checked off "Add support for `replace_file`" (Section 7 Implementation Tasks)
  in PRD.md.

**Tests/checks run**
- Added two slots to `TestAiOperationApplier` in `tests/test_main.cpp`:
  `replaceFileOverwritesExistingFile` (seeds a file, applies `replace_file`,
  asserts `applied` and that the file now holds the new content) and
  `replaceFileFailsWhenTargetMissing` (asserts a missing target yields a failed
  outcome with a non-empty message and does NOT create the file). The existing
  `applyCollectsOneOutcomePerOperation` test uses `create_file`/`delete_file`
  (still unimplemented) so it remains valid.
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs added to PATH for this run): build succeeded,
  `1/1 Test #1: uml_tests ... Passed`, 100% passed (3.39s). No commit (this
  directory is not a git repository).

**What remains (Section 7)**
- Next unchecked: the per-type handlers `create_file`, `delete_file`,
  `patch_file`, `update_workspace_document`, then displaying the user-facing
  `message` in chat and logging applied operations.
- Remaining PRD sections 8–9.

## 2026-06-18 — Apply support for `create_file` operations (Section 7)

**What changed**
- Implemented the `create_file` per-type handler in
  `AiOperationApplier::applyOne` (`src/ai/AiOperationApplier.cpp`). It writes the
  operation's `content` (UTF-8) to a NEW file at the resolved (path-safe) target:
  - fails clearly if the target already exists (overwriting is `replace_file`'s
    job) or is an existing directory, leaving the file untouched;
  - creates any missing parent directories inside the workspace first
    (`QDir::mkpath`), since the resolver already guarantees the path stays in
    root;
  - opens with `QIODevice::NewOnly` as an atomic guard against a races/existing
    file, and reports a clear failure on write errors.
- Updated the `AiOperationApplier` header doc (`src/ai/AiOperationApplier.h`) to
  mark `create_file` IMPLEMENTED and describe its behavior; narrowed the
  "not yet implemented" note to the remaining handlers (delete_file / patch_file /
  update_workspace_document).
- Checked off "Add support for `create_file`" in PRD.md (Section 7 Implementation
  Tasks).

**Tests/checks run**
- Added three `TestAiOperationApplier` tests in `tests/test_main.cpp`:
  `createFileWritesNewFile` (new file gets the content),
  `createFileMakesMissingParentDirectories` (a missing `designs/` parent is
  created), and `createFileFailsWhenTargetExists` (does not clobber an existing
  file and leaves it intact). Updated `applyCollectsOneOutcomePerOperation` to
  reflect that `create_file` now applies while `delete_file` is still unimplemented
  (appliedCount 1 / failedCount 1).
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs added to PATH for this run): build succeeded,
  `1/1 Test #1: uml_tests ... Passed`, 100% passed (3.30s).

**What remains (Section 7)**
- Next unchecked: the per-type handlers `delete_file`, `patch_file`,
  `update_workspace_document`, then displaying the user-facing `message` in chat
  and logging applied operations.
- Remaining PRD sections 8–9.

## 2026-06-18 — Implement delete_file AI operation (Section 7)

**What changed**
- Implemented the `delete_file` handler in `AiOperationApplier::applyOne()`
  (`src/ai/AiOperationApplier.cpp`). After the shared path-safety check, a
  `delete_file` operation now:
  - removes an EXISTING, non-directory file at the resolved path via
    `QFile::remove()` (op.content is ignored);
  - fails clearly if the target does not exist (a missing target is a reported
    failure, not a silent no-op);
  - fails clearly if the target is a directory — it never deletes whole folders;
  - reports a clear failure (including `QFile::errorString()`) if the removal
    itself fails.
- Updated the `AiOperationApplier` header doc (`src/ai/AiOperationApplier.h`) to
  mark `delete_file` IMPLEMENTED and describe its behavior; narrowed the
  "not yet implemented" note to the remaining handlers (patch_file /
  update_workspace_document).
- Checked off "Add support for `delete_file`" (Section 7 Implementation Tasks)
  and the "The app can apply `delete_file` operations" acceptance criterion in
  PRD.md.

**Tests/checks run**
- Added three `TestAiOperationApplier` tests in `tests/test_main.cpp`:
  `deleteFileRemovesExistingFile` (a seeded file is removed and no longer exists),
  `deleteFileFailsWhenTargetMissing` (clear failure for an absent path), and
  `deleteFileFailsOnDirectoryTarget` (a directory is left intact). Updated the
  comment in `applyCollectsOneOutcomePerOperation` to reflect that its
  `delete_file` op fails because the target file does not exist (appliedCount 1 /
  failedCount 1 unchanged).
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs added to PATH for this run): build succeeded,
  `1/1 Test #1: uml_tests ... Passed`, 100% passed (3.21s).

**What remains (Section 7)**
- Next unchecked: the per-type handlers `patch_file` and
  `update_workspace_document`, then displaying the user-facing `message` in chat
  and logging applied operations.
- Remaining PRD sections 8–9.

## 2026-06-18 — Implement patch_file AI operation (Section 7)

**What changed**
- Implemented the `patch_file` operation in `AiOperationApplier::applyOne`
  (`src/ai/AiOperationApplier.cpp`). It reads the EXISTING target file, applies
  `op.content` (a unified diff) via a new file-local `applyUnifiedDiff()` helper,
  and writes the patched result back (UTF-8). Fails clearly — leaving the file
  untouched — when the target is missing (use create_file), is a directory, or
  when any hunk's context (` `) / removed (`-`) line does not match the current
  contents, or the diff is malformed/empty. Path safety is enforced by the
  existing `resolveSafePath()` before any I/O.
- `applyUnifiedDiff()` parses `@@ -oldStart[,n] +newStart[,n] @@` hunk headers
  (regex), locates each hunk against the original by `oldStart` (1-based), copies
  unchanged leading lines, then verifies/consumes context and removed lines and
  inserts added (`+`) lines. It preserves the file's trailing-newline state and
  honours a `\ No newline at end of file` marker. Leading preamble (file headers,
  blank lines before the first hunk) is ignored; out-of-order hunks and hunks
  past EOF are rejected. The diff's own trailing-newline split artifact is dropped
  so it isn't mistaken for an empty context line (this was caught by the first
  test run and fixed).
- Updated the per-type handler docs in `src/ai/AiOperationApplier.h` (patch_file
  now IMPLEMENTED; only update_workspace_document remains).

**Tests/checks run**
- Added three tests to `TestAiOperationApplier` in `tests/test_main.cpp`:
  `patchFileAppliesUnifiedDiff` (a line-changing hunk applies and the file
  matches), `patchFileFailsWhenTargetMissing`, and
  `patchFileFailsOnContextMismatchAndLeavesFileIntact` (mismatch fails and the
  original contents are preserved).
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1
  on PATH): build succeeded, `1/1 Test #1: uml_tests ... Passed`, 100% passed
  (3.52s).

**What remains (Section 7)**
- Still unchecked: `update_workspace_document` support, displaying the
  user-facing `message` in chat, logging applied operations in chat, and the
  Section 7 tests/verification-notes task.
- Remaining PRD sections 8–9 (snapshots/revert, natural-language prompts).

## 2026-06-18 — Implement update_workspace_document AI operation (Section 7)

**What changed**
- Implemented the final per-type handler, `update_workspace_document`, in
  `AiOperationApplier::applyOne()` (`src/ai/AiOperationApplier.cpp`). After the
  shared path-safety gate it writes `op.content` (UTF-8) as the full new contents
  of the workspace document at the target path. It is an UPSERT — distinct from
  the other write handlers:
  - `replace_file` requires the target to already exist;
  - `create_file` requires the target to be absent;
  - `update_workspace_document` updates an existing document OR creates it if
    missing, creating any missing parent directories inside the workspace first
    (`QDir::mkpath`), since `resolveSafePath()` already guarantees the path stays
    in root.
  It fails clearly (leaving disk untouched) only when the target is an existing
  directory, or when the open/write fails. The success message distinguishes
  "updated workspace document" vs "created workspace document". The old
  "not yet implemented" fallthrough now only guards the (unreachable) case where a
  supported kind has no handler.
- Updated the `AiOperationApplier` header doc (`src/ai/AiOperationApplier.h`) to
  mark `update_workspace_document` IMPLEMENTED and describe its upsert contract.
  All five operation types are now implemented.
- Checked off "Add support for `update_workspace_document`" (Section 7
  Implementation Tasks) and the "The app can apply `update_workspace_document`
  operations" acceptance criterion in PRD.md.

**Tests/checks run**
- Added three `TestAiOperationApplier` tests in `tests/test_main.cpp`:
  `updateWorkspaceDocumentUpdatesExistingFile` (overwrites an existing document),
  `updateWorkspaceDocumentCreatesMissingFileAndParents` (creates both a missing
  `designs/` parent and the file), and
  `updateWorkspaceDocumentFailsOnDirectoryTarget` (a directory is left intact and
  a failure is reported). All slots auto-run since the fixture is already
  registered in `main()`.
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs added to PATH for this run): build succeeded,
  `1/1 Test #1: uml_tests ... Passed`, 100% passed (3.22s).

**What remains (Section 7)**
- All five operation-application handlers are now done. Still unchecked:
  displaying the user-facing `message` in chat, logging applied operations in
  chat, and the Section 7 tests/verification-notes task. Several Section 7
  acceptance criteria (system prompt, JSON validation, invalid-JSON handling,
  snapshots) are also still unchecked.
- Remaining PRD sections 8–9 (snapshots/revert, natural-language prompts).

## 2026-06-18 — Display the user-facing `message` in chat (Section 7)

**What changed**
- `MainWindow::onChatMessageSubmitted()` (`src/MainWindow.cpp`) previously echoed
  the provider's `response.rawText` (the raw structured JSON) into the chat as the
  "AI" reply. It now displays ONLY the parsed `structured.message` field, so the
  user sees the natural-language reply rather than JSON or operation/patch content
  — satisfying Section 7's "display the user-facing `message`" task and the
  acceptance criteria "The chat displays the `message` field" and "The app does not
  display raw patch content as the main chat response unless requested".
- Added a small fallback so a successful-but-empty `message` does not render a
  blank chat entry: it falls back to the structured `summary`, then to a neutral
  placeholder ("(The AI returned no message.)"). The invalid/malformed-JSON path is
  unchanged (still a "System" entry with the parser's reason).
- Updated the `onChatMessageSubmitted` header doc in `src/MainWindow.h` to describe
  the message-only display and the empty-message fallback.

**Tests/checks run**
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs added to PATH for this run): build succeeded,
  `1/1 Test #1: uml_tests ... Passed`, 100% passed (3.22s).
- The change is inside a slot that drives a live AiClient + ChatPanel, so the
  display itself is verified by inspection (consistent with the other chat/GUI
  entries): a valid structured reply now appends `structured.message` as the "AI"
  entry; an empty message falls back to `summary`/placeholder; raw JSON is no longer
  shown. The structured parser it relies on is already covered by Section 7's
  parser tests.

**What remains (Section 7)**
- Still unchecked: logging applied operations in chat, and the Section 7
  tests/verification-notes task. Several Section 7 acceptance criteria (system
  prompt, JSON validation, invalid-JSON handling, snapshots) are also still
  unchecked.
- Remaining PRD sections 8–9 (snapshots/revert, natural-language prompts).

## 2026-06-18 — Log applied operations in chat (Section 7)

**What changed**
- `MainWindow::onChatMessageSubmitted()` (`src/MainWindow.cpp`) now APPLIES the
  structured reply's `operations` (previously parsed/displayed but never applied)
  and logs each one in the chat timeline. After displaying the user-facing
  `message`, if the response has operations it calls
  `AiOperationApplier::apply(structured, designsDirectory())` — rooting the
  operations at the designs folder (the app's workspace root) so the applier's
  per-operation path-safety gate keeps writes inside the workspace. For each
  outcome:
  - applied → `logAction(ActionLogMessage::appliedAiDiff(detail))`, where the
    detail is `"<type> <path>"` (e.g. `create_file foo.uml`). This is the
    "Applied AI diff" action entry the PRD's "Log applied operations in chat" task
    asks for, and (via `logAction`) it captures a fresh workspace snapshot so the
    user can revert to the post-apply state.
  - failed → a "System" chat entry `"Operation failed (<type> <path>): <reason>"`,
    so failures are surfaced rather than silently dropped (this also begins to
    satisfy the still-unchecked "Failed operations are reported clearly" criterion;
    its own task box is left unchecked pending dedicated coverage).
- Added the `ai/AiOperationApplier.h` include to `src/MainWindow.cpp` and updated
  the `onChatMessageSubmitted` header doc in `src/MainWindow.h` to describe the
  apply-and-log behavior.
- Checked off "Log applied operations in chat" (Section 7 Implementation Tasks)
  and the "Applied operations are logged in chat" acceptance criterion in PRD.md.

**Tests/checks run**
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  `bin` dir added to PATH for this run): build succeeded,
  `1/1 Test #1: uml_tests ... Passed`, 100% passed (3.24s).
- The wiring lives in a slot driving a live AiClient + ChatPanel, so the chat
  logging itself is verified by inspection (consistent with the other chat/GUI
  entries): a valid reply with operations applies them via the already-tested
  `AiOperationApplier` and appends an "Applied AI diff" action per success / a
  "System" failure entry per failure. The applier's per-type handlers and
  path-safety are already covered by the Section 7 `TestAiOperationApplier` tests.

**What remains (Section 7)**
- Still unchecked: the Section 7 tests/verification-notes task, and several
  acceptance criteria (system prompt, AI-JSON-requested, JSON validation,
  invalid-JSON handling, replace_file/create_file apply criteria, failed-ops
  reporting, snapshots). The apply path is now wired, so the
  `replace_file`/`create_file` "can apply" criteria are effectively satisfied via
  the chat flow + applier tests, left for an acceptance-criteria pass.
- Remaining PRD sections 8–9 (snapshots/revert, natural-language prompts).

## 2026-06-18 — Section 7 pipeline tests; closes Section 7 implementation (Section 7)

**What changed**
- Added a new `TestStructuredAiPipeline` fixture in `tests/test_main.cpp`
  (registered in `main()` after `TestAiOperationApplier`). The parser and the
  applier were each already unit-tested in isolation; this fixture pins the SEAM
  between them — the end-to-end flow the chat slot drives — backing Section 7's
  "the app validates AI JSON before applying changes" and "applies the diff/patch
  safely" criteria:
  - `parsesAndAppliesValidResponse`: a Markdown-fenced model reply with a
    `create_file` + `replace_file` pair parses cleanly, then
    `AiOperationApplier::apply` writes both files into a `QTemporaryDir` with the
    exact expected contents (`allApplied()`, `appliedCount() == 2`).
  - `invalidJsonIsRejectedAndNothingApplied`: malformed reply text is rejected by
    the parser with a non-empty error and yields no operations, so the workspace
    stays empty — the validate-before-apply guarantee.
  - `unsupportedOperationTypeBlocksTheWholeResponse`: a response mixing a valid
    `create_file` with an unsupported `rename_file` fails validation as a whole;
    the valid op is NOT written (all-or-nothing before any I/O).
- No production-code change — the pipeline was already wired; this test guards the
  parse→validate→apply contract against regression. This checks off the final
  Section 7 Implementation Task ("Add tests or manual verification notes").

**Tests/checks run**
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs added to PATH for this run): build succeeded,
  `1/1 Test #1: uml_tests ... Passed`, 100% passed (3.34s).

**What remains**
- All Section 7 Implementation Tasks are now checked. Some Section 7
  acceptance-criteria boxes (system prompt present, AI-JSON-requested, JSON
  validation, invalid-JSON handling, replace_file/create_file apply, failed-ops
  reporting, snapshots) remain unchecked — effectively satisfied by the
  implemented modules + these tests, left for a dedicated acceptance-criteria pass.
- Remaining PRD sections 8–9 (snapshots/revert, natural-language prompts).

## 2026-06-18 — Identify the current workspace/document state model (Section 8)

**What changed**
- No code change — this is Section 8's first (investigative) Implementation Task:
  "Identify the current workspace/document state model". Mapped the existing state
  model so the remaining Section 8 tasks (serializable workspace snapshot model,
  snapshot-after-message/action, revert) have a precise foundation. The model is
  three layers:
  - **Workspace shell — `MainWindow`.** A `QStackedWidget` flips between a landing
    page and the editor. The editor is `m_tabWidget` (a `QTabWidget`) holding one
    `DiagramCanvas` per open document plus a permanent "Prompt Generator" tab
    (`m_promptWindow`/`m_promptTabIndex`). The set of open documents = the canvas
    tabs; the active document = `MainWindow::currentCanvas()`
    (`src/MainWindow.cpp:494`), which `qobject_cast`s the current tab widget and
    returns null on the prompt tab. The on-disk workspace root for AI file ops is
    `designsDirectory()`/`m_designsDir`.
  - **Per-document state — `DiagramCanvas`.** Owns a `QGraphicsScene` with
    `m_components` (`QList<DiagramComponent*>`) and `m_connections`
    (`QList<Connection*>`), plus zoom, `filePath()`, the modified flag, and a
    per-canvas undo/redo history: `m_history` (a `QStringList` of serialized
    diagram snapshots), `m_historyIndex`, `m_savedHistoryIndex`,
    `m_restoringHistory` (`src/DiagramCanvas.h:309-314`). Tech stack selections live
    here too — each ticked technology is a `TechLogoComponent` in `m_components`, so
    it is part of the canvas serialization (note: the palette's checkbox set,
    `ComponentPalette::m_selectedTechIds`, is a separate UI mirror, not part of the
    document state).
  - **Serializable form — `DiagramSerializer::serialize(canvas)`** (the two-section
    PlantUML + `---STYLE---` + authoritative-YAML string;
    `src/serialization/DiagramSerializer.h:123`). `deserialize()` /
    `DiagramCanvas::restoreFromSnapshot()` rebuild a canvas from it. This SAME
    string is the unit of state used both by undo/redo and by the chat timeline.
- **Existing snapshot/revert plumbing already in place (PRD Section 6/8):**
  `MainWindow::captureWorkspaceSnapshot()` (`src/MainWindow.cpp:802`) serializes the
  active canvas (empty string when no diagram tab is active, no side effects).
  `logAction()` and the chat message handlers store that snapshot string alongside
  each timeline entry via `ChatPanel::addActionLog`/`addChatMessage`;
  `ChatPanel::snapshotAt(index)` retrieves it; a double-click emits
  `revertRequested(index)` → `MainWindow::onChatRevertRequested` →
  `DiagramCanvas::restoreFromSnapshot` (an undoable jump to that external snapshot).
- **Gap vs PRD Section 8 (for the next tasks):** the current "workspace snapshot" is
  the ACTIVE CANVAS ONLY — a single serialized `DiagramCanvas`. It does NOT yet
  capture the full multi-document workspace (the open-documents list, which
  tab/page is selected, per-document unsaved state, or file-backed contents changed
  by AI operations). The next unchecked task, "Add a serializable workspace
  snapshot model", is exactly where that multi-document structure should be
  introduced (likely wrapping the existing per-canvas serialize form).
- Checked off "Identify the current workspace/document state model" in PRD.md
  (Section 8 Implementation Tasks).

**Tests/checks run**
- No code change, but built and ran the full suite via `mingw32-make test`
  (MinGW 13.1.0 + Qt 6.11.1, both `bin` dirs added to PATH for this run) to confirm
  a clean baseline: build succeeded, `1/1 Test #1: uml_tests ... Passed`,
  100% passed (4.00s).

**What remains (Section 8)**
- Next unchecked: "Add a serializable workspace snapshot model" (a cross-document
  snapshot type built on the per-canvas serialize form identified above), then
  snapshot-after-message/action, revert-from-selected-message UI, canvas/tech-stack
  restore, file-backed-change warnings, and tests. The per-canvas revert path
  already works for the active document.
- Remaining PRD section 9 (natural-language prompts).

## 2026-06-18 — Serializable workspace snapshot model (Section 8)

**What changed**
- Added a `WorkspaceSnapshot` model + JSON schema (`src/WorkspaceSnapshot.h` /
  `src/WorkspaceSnapshot.cpp`) — the cross-document snapshot type Section 8's
  "Identify the current workspace/document state model" task flagged as the gap.
  It generalizes the existing per-canvas snapshot (a single
  `DiagramSerializer::serialize()` string used by undo/redo + the chat timeline)
  to the FULL multi-document workspace:
  - `DocumentSnapshot` struct: `filePath` (empty for never-saved docs),
    `diagramType` (DiagramType as a raw int, matching the on-disk format),
    `modified` (unsaved-changes flag), and `content` (the
    `DiagramSerializer::serialize()` string — so restoring reuses the already-
    tested `deserialize()`/`restoreFromSnapshot()` path, including tech-stack
    `TechLogoComponent`s which live in the canvas).
  - `WorkspaceSnapshot`: `documents` (in tab order), `activeDocumentIndex`
    (-1 when none active), `isEmpty()`, plus `toJson()`/`fromJson()`.
  - `fromJson()` parses leniently (mirrors `Settings`/`TechManifest`): missing
    fields fall back to defaults, unknown fields are ignored, non-object document
    entries are skipped, `activeDocumentIndex` is clamped to `[-1, size-1]`, and a
    JSON parse error / non-object root returns an EMPTY snapshot + a non-empty
    `error` (so callers distinguish corrupt from absent). The header fully
    documents the JSON format and parsing rules.
- This is ONLY the model/schema: capturing it from a live `MainWindow`,
  snapshot-after-message/action, and restore/revert are separate (still-unchecked)
  Section 8 tasks built on this type — exactly mirroring how the Section 4
  `Settings` model task was scoped.
- Registered `src/WorkspaceSnapshot.{h,cpp}` in `CMakeLists.txt` (`CORE_SOURCES`).
- Checked off "Add a serializable workspace snapshot model" in PRD.md (Section 8).

**Tests/checks run**
- Added a `TestWorkspaceSnapshot` fixture in `tests/test_main.cpp` (registered in
  `main()` after `TestSettings`): asserts empty defaults; a full JSON round-trip
  of two documents (a saved+modified class diagram and a never-saved tech stack
  board) preserving all four fields + the active index; `{}` parsing to an empty
  workspace; malformed (non-object) document entries skipped while valid ones
  load; an out-of-range `activeDocumentIndex` clamping to -1; and that corrupt
  JSON / a non-object root both return an empty snapshot with a non-empty error.
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs added to PATH for this run): build succeeded,
  `1/1 Test #1: uml_tests ... Passed`, 100% passed (3.30s).

**What remains (Section 8)**
- Next unchecked: capture this snapshot from the live workspace and wire snapshot
  creation after chat messages, after AI operations, and after important user
  actions; the revert-from-selected-message UI; restore canvas/document +
  tech-stack state from a snapshot; file-backed-change warnings; and tests. The
  per-canvas revert path already works for the active document.
- Remaining PRD section 9 (natural-language prompts).

## 2026-06-18 — Snapshot creation after chat messages (Section 8)

**What changed**
- Captured a full `WorkspaceSnapshot` from the live workspace and made it the
  snapshot stored in the chat timeline after each message/action (PRD Section 8
  "Add snapshot creation after chat messages"). Previously
  `MainWindow::captureWorkspaceSnapshot()` returned only the active canvas's
  `DiagramSerializer::serialize()` string; it now returns the JSON of a full
  `WorkspaceSnapshot` (every open diagram tab + the active index), so each stored
  chat entry captures the whole workspace rather than just one document.
- Added two new `MainWindow` methods (`src/MainWindow.h` / `.cpp`):
  - `WorkspaceSnapshot captureWorkspaceState()` — instance method that walks the
    tab widget, `qobject_cast`-filters out the permanent Prompt Generator tab, and
    records each `DiagramCanvas` plus the active document's index.
  - `static WorkspaceSnapshot captureWorkspaceState(const QList<DiagramCanvas*>&, int)`
    — pure capture logic (file path / diagram type / modified flag /
    serialized content per canvas; active index clamped to [-1, n)). Public +
    static so it is unit-testable without constructing the GUI window.
  `captureWorkspaceSnapshot()` now wraps the instance overload and serializes to
  JSON (empty string when there are no open documents).
- Updated `MainWindow::onChatRevertRequested()` to parse the stored
  `WorkspaceSnapshot` JSON and restore the snapshot's ACTIVE document content into
  the current canvas (keeping the existing single-canvas revert working with the
  new richer format). Restoring every tab / tech-stack selections remains a later
  Section 8 task. Updated the header docs for all three methods and the revert
  slot, and added the `WorkspaceSnapshot.h` include to both files.

**Tests/checks run**
- Added `TestWorkspaceSnapshot::captureFromLiveDocumentsMirrorsCanvases` and
  `::captureClampsOutOfRangeActiveIndex` in `tests/test_main.cpp`: build two
  canvases (a modified ClassDiagram with a component + an unmodified
  UseCaseDiagram), assert `MainWindow::captureWorkspaceState(documents, active)`
  records both with the right type/modified/serialized content and active index,
  that it round-trips through `toJson()`/`fromJson()`, that the active document's
  content reloads its component via `restoreFromSnapshot` (the revert path), and
  that an out-of-range active index clamps to -1.
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs added to PATH for this run): build succeeded,
  `1/1 Test #1: uml_tests ... Passed`, 100% passed (3.49s).
- The MainWindow tab-walking instance method is GUI-bound (needs a live window),
  so it is verified by inspection; the pure static helper it delegates to is the
  one pinned by the new tests.

**What remains (Section 8)**
- Next unchecked: snapshot creation after AI operations, then after important
  user actions; the revert-from-selected-message UI polish; full multi-document /
  tech-stack restore from a snapshot; file-backed-change warnings; and further
  tests.
- Remaining PRD section 9 (natural-language prompts).

## 2026-06-18 — Snapshot creation after AI operations (Section 8)

**What changed**
- Reordered `MainWindow::onChatMessageSubmitted()` (`src/MainWindow.cpp`) so the
  AI reply's proposed `operations` are APPLIED (via `AiOperationApplier::apply`,
  rooted at the designs folder) BEFORE the AI message is snapshotted, instead of
  after. Previously the AI message was added at line ~917 with a snapshot captured
  *before* the operations were applied (line ~927+), so the snapshot stored with
  the applied AI response reflected the *pre-apply* workspace state. Now the apply
  pass runs first, then the AI message is added carrying a *post-apply*
  `captureWorkspaceSnapshot()`, and the per-operation "Applied AI diff" / failure
  entries (logged below the message) also carry post-apply snapshots. This
  satisfies Section 8's "Add snapshot creation after AI operations" /
  "A snapshot is created after each AI response is applied": reverting to the AI
  reply or any of its operation entries now returns to the state after the response
  was applied, not before.
- The user-visible chat timeline ordering is unchanged — the AI message still
  appears above its operation log entries; only the apply step moved earlier and
  the AI message's stored snapshot is now post-apply.
- Updated the `onChatMessageSubmitted()` header doc in `src/MainWindow.h` to
  describe the apply-before-snapshot ordering and its Section 8 rationale.
- Checked off "Add snapshot creation after AI operations" in PRD.md (Section 8
  Implementation Tasks).

**Tests/checks run**
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs added to PATH for this run): build succeeded,
  `1/1 Test #1: uml_tests ... Passed`, 100% passed (3.20s).
- The change lives in a slot driving a live `AiClient` + `ChatPanel`, so the
  reordered apply-then-snapshot wiring is verified by inspection (consistent with
  the other chat/GUI-slot entries). The underlying apply pass and the
  parse→validate→apply contract remain pinned by the existing
  `TestAiOperationApplier` and `TestStructuredAiPipeline` fixtures; full
  `WorkspaceSnapshot` capture is pinned by `TestWorkspaceSnapshot`.

**What remains (Section 8)**
- Next unchecked: snapshot creation after important user actions (note: `logAction`
  already captures a snapshot per action, so this is largely confirmation +
  tests); the revert-from-selected-message UI polish; full multi-document /
  tech-stack restore from a snapshot; file-backed-change warnings; and further
  tests.
- Remaining PRD section 9 (natural-language prompts).

## 2026-06-18 — Snapshot creation after important user actions (Section 8)

**What changed**
- No production-code change was needed: `MainWindow::logAction()`
  (`src/MainWindow.cpp:848`) already stores a full workspace snapshot with every
  logged action via `m_chatPanel->addActionLog(action, captureWorkspaceSnapshot())`,
  and every important user action routes through `logAction` — created document
  (`:619`), created tech stack diagram (`:617`), saved document (`:668`, `:712`),
  added element (`:1049`, `:1144`), selected/deselected technology (`:1123`,
  `:1077`), applied AI diff (`:944`), and reverted workspace (`:980`). So a
  workspace snapshot is created after each important user action (PRD Section 8).
- This task therefore confirms the behavior with a dedicated test that pins the
  exact `logAction` chain at a testable level (the slot itself is GUI-bound and
  verified by inspection, like the other chat/GUI-slot entries).
- Checked off "Add snapshot creation after important user actions" in PRD.md
  (Section 8 Implementation Tasks).

**Tests/checks run**
- Added `TestWorkspaceSnapshot::loggedActionCarriesRestorableWorkspaceSnapshot`
  in `tests/test_main.cpp`: builds a live `DiagramCanvas` with an added "Dog"
  class (the post-action state), captures the full `WorkspaceSnapshot` JSON via
  `MainWindow::captureWorkspaceState`, stores it on a real `ChatPanel` action-log
  entry exactly as `logAction` does, and asserts the entry carries a non-empty
  snapshot (`snapshotAt(0)`) that parses back and restores the active document's
  component via `restoreFromSnapshot` (the revert path). Guards against an action
  being logged with an empty/non-revertible snapshot.
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs added to PATH for this run): build succeeded,
  `1/1 Test #1: uml_tests ... Passed`, 100% passed (3.40s).

**What remains (Section 8)**
- Next unchecked: the revert-from-selected-message UI polish; full multi-document
  / tech-stack restore from a snapshot (revert currently restores only the active
  document); file-backed-change warnings; and tests for those.
- Remaining PRD section 9 (natural-language prompts).

## 2026-06-18 — Revert UI behavior from selected chat message (Section 8)

**What changed**
- Made reverting from a selected chat entry a deliberate, user-confirmed action
  (PRD Section 8 "Add revert UI behavior from selected chat message"). The
  double-click → `revertRequested` → `MainWindow::onChatRevertRequested` chain
  already existed (added for Section 6), but it reverted silently, so an
  accidental double-click could replace the current diagram with no prompt.
  `onChatRevertRequested()` (`src/MainWindow.cpp:954`) now shows a
  `QMessageBox::question` ("Revert the workspace to the state immediately after
  this chat entry? … You can undo this.") with Yes/No defaulting to No, and is a
  no-op if the user declines. The actual restore (`restoreFromSnapshot`) and the
  "Reverted workspace" action log only run on confirmation; all the earlier
  guards (empty snapshot, no active canvas, out-of-range active index) are
  unchanged.
- Updated the `onChatRevertRequested()` header doc in `src/MainWindow.h` to
  describe the confirmation step.
- Checked off "Add revert UI behavior from selected chat message" in PRD.md
  (Section 8 Implementation Tasks).

**Tests/checks run**
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs added to PATH for this run): build succeeded,
  `1/1 Test #1: uml_tests ... Passed`, 100% passed (4.04s).
- The revert path runs a `QMessageBox` inside a slot driven by the live
  `ChatPanel`, so the confirmation is verified by inspection (consistent with the
  other chat/GUI-slot entries): double-click an entry → confirm Yes restores that
  entry's active-document snapshot and logs a revert action; No leaves the canvas
  untouched. The underlying snapshot capture/restore remains pinned by
  `TestWorkspaceSnapshot`.

**What remains (Section 8)**
- Next unchecked: full multi-document / tech-stack restore from a snapshot (revert
  currently restores only the active document); file-backed-change warnings; and
  tests for those.
- Remaining PRD section 9 (natural-language prompts).

## 2026-06-18 — Restore canvas/document state from a snapshot (Section 8)

**What changed**
- Reverting now rebuilds the ENTIRE workspace from the selected chat entry's
  snapshot, not just the active document (PRD Section 8 "Restore canvas/document
  state from a snapshot"). Added `MainWindow::restoreWorkspaceState(const
  WorkspaceSnapshot&)` (`src/MainWindow.cpp` / `.h`): it removes every existing
  document tab (the permanent Prompt Generator tab is left untouched —
  `qobject_cast<DiagramCanvas*>` filters it out) and `deleteLater()`s those
  canvases, then recreates one diagram tab per snapshot document, in order. For
  each `DocumentSnapshot` it builds the correct canvas subclass via
  `createDiagramCanvas(type)`, deserializes the captured content with
  `DiagramSerializer::deserialize`, restores the file path, baselines the undo
  history (`resetHistory`) and re-applies the captured `modified` flag, and adds
  the tab (titled from the file name, or a type-based default via a new file-local
  `diagramTypeTitle()` helper for never-saved documents). Finally it selects the
  snapshot's active document.
- `MainWindow::onChatRevertRequested()` (`src/MainWindow.cpp:954`) now parses the
  stored `WorkspaceSnapshot` JSON, confirms with the user (Yes/No, default No —
  wording updated to "Every open diagram will be replaced…"), and calls
  `restoreWorkspaceState(snapshot)` instead of restoring only the active canvas.
  The old active-document-only guards were replaced with a single
  `snapshot.isEmpty()` guard. The revert still logs a "Reverted workspace" action,
  whose `logAction` snapshot now reflects the fully-restored multi-document state.
- Updated the `onChatRevertRequested()` header doc and added a header doc for
  `restoreWorkspaceState()` in `src/MainWindow.h`.

**Tests/checks run**
- Added `TestWorkspaceSnapshot::multiDocumentSnapshotRestoresEveryDocument` in
  `tests/test_main.cpp`: captures a two-document workspace (a ClassDiagram with a
  "Dog" class + a UseCaseDiagram with a "User" actor, active index 1), round-trips
  it through `toJson()`/`fromJson()`, and asserts BOTH documents come back with
  their diagram type and that each one's content reconstructs its component when
  deserialized into a fresh canvas of that type — the exact per-document work
  `restoreWorkspaceState` performs. The active index (1) is preserved.
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs added to PATH for this run): build succeeded,
  `1/1 Test #1: uml_tests ... Passed`, 100% passed (3.84s).
- The tab teardown/rebuild itself runs on the live `QTabWidget`, so that GUI
  wiring is verified by inspection (consistent with the other chat/GUI-slot
  entries); the per-document restore it relies on is what the new test pins.
- Checked off "Restore canvas/document state from a snapshot" (Section 8
  Implementation Tasks) and the "Reverting restores the visible workspace"
  acceptance criterion in PRD.md.

**What remains (Section 8)**
- Next unchecked: restore tech stack diagram selections from a snapshot (the
  toolbar checkbox state in `ComponentPalette` isn't yet part of the snapshot);
  warning/handling for file-backed changes; and tests for those.
- Remaining PRD section 9 (natural-language prompts).

## 2026-06-18 — Restore tech stack diagram selections from a snapshot (Section 8)

**What changed**
- After a revert/restore, the technology toolbar now reflects the technologies
  actually on the restored board (PRD Section 8 "Restore tech stack diagram
  selections from a snapshot"). The canvas's `TechLogoComponent`s already
  round-trip through `DiagramSerializer`, so `restoreWorkspaceState` rebuilt the
  logos correctly — but `ComponentPalette`'s checkbox state
  (`m_selectedTechIds`) is preserved across rebuilds, so after a revert the ticks
  could be stale (showing the pre-revert selection, not the restored one).
- Added `ComponentPalette::setSelectedTechnologies(const QSet<QString>&)`
  (`src/widgets/ComponentPalette.h` / `.cpp`): it replaces `m_selectedTechIds`
  and, if the tech stack catalogue is currently shown, rebuilds it via
  `updateTechStack()` so the checkboxes match. It does NOT emit
  `technologyToggled` — `updateTechStack()` applies `setChecked` before wiring
  each checkbox's `toggled` handler, so re-syncing never re-triggers an
  add/remove on the canvas (which would otherwise duplicate/clear logos).
- Wired it into `MainWindow::restoreWorkspaceState()` (`src/MainWindow.cpp`):
  after the tabs are rebuilt and the active document selected, if the active
  canvas is a `TechStackDiagram` it derives the selected id set from that
  canvas's `TechLogoComponent`s (`techId()`) and pushes it to the palette via
  `setSelectedTechnologies`. No-op for non-tech-stack active documents.
- Updated the `restoreWorkspaceState()` header doc (`src/MainWindow.h`) and the
  `ComponentPalette` header doc to describe the re-sync.
- Checked off "Restore tech stack diagram selections from a snapshot" (Section 8
  Implementation Tasks) and the "Reverting restores tech stack diagram
  selections" acceptance criterion in PRD.md.

**Tests/checks run**
- Added `TestComponentPalette::setSelectedTechnologiesSyncsChecksWithoutEmitting`
  in `tests/test_main.cpp`: on a `TechStackDiagram` palette it ticks a checkbox
  to discover a real manifest id, clears it, then calls
  `setSelectedTechnologies({id})` and asserts the selection becomes exactly that
  id, exactly one checkbox is checked after the rebuild, and NO
  `technologyToggled` is emitted; clearing the set unticks everything, still
  silently. Skips gracefully if the manifest isn't reachable from the test
  working dir.
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs added to PATH for this run): build succeeded,
  `1/1 Test #1: uml_tests ... Passed`, 100% passed (3.55s).
- The `restoreWorkspaceState` tab teardown/rebuild runs on the live
  `QTabWidget`, so the MainWindow wiring itself is verified by inspection
  (consistent with the other chat/GUI-slot entries); the palette re-sync it
  relies on is what the new test pins.

**What remains (Section 8)**
- Next unchecked: warning/handling for file-backed changes on revert; and
  Section 8 tests/verification notes.
- Remaining PRD section 9 (natural-language prompts).

## 2026-06-18 — Warning/handling for file-backed changes on revert (Section 8)

**What changed**
- `MainWindow::onChatRevertRequested()` (`src/MainWindow.cpp`) now warns the user,
  in the revert confirmation dialog, that reverting restores the open diagrams
  ONLY: any files that AI operations created, replaced, or deleted on disk
  (`replace_file`/`create_file`/`delete_file`/`patch_file`) are left unchanged and
  are not rolled back (PRD Section 8: "If file contents would be changed by
  revert, the user is warned or the behavior is clearly documented"). The snapshot
  only captures the in-memory diagram documents, so this clarifies that the revert
  cannot silently corrupt or roll back on-disk files. Added an explanatory comment
  at the dialog and updated the `onChatRevertRequested()` header doc in
  `src/MainWindow.h`.
- No behavior change beyond the dialog wording — the restore path
  (`restoreWorkspaceState`) was already in-memory-only; this task makes that
  boundary explicit to the user rather than leaving it implicit.
- Checked off "Add warning/handling for file-backed changes" (Section 8
  Implementation Tasks) and the matching "If file contents would be changed by
  revert, the user is warned or the behavior is clearly documented" acceptance
  criterion in PRD.md.

**Tests/checks run**
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs added to PATH for this run): build succeeded,
  `1/1 Test #1: uml_tests ... Passed`, 100% passed (3.65s).
- The warning is `QMessageBox` text shown inside a slot driven by the live
  `ChatPanel`, so it is verified by inspection (consistent with the other
  chat/GUI-slot entries): double-clicking a chat entry shows the confirmation
  dialog including the file-backed-change note before any restore happens.

**What remains (Section 8)**
- Last unchecked Section 8 Implementation Task: "Add tests or manual verification
  notes" (the snapshot capture/restore round-trips are already pinned by
  `TestWorkspaceSnapshot`/`TestComponentPalette`).
- Remaining PRD section 9 (natural-language prompts).

## 2026-06-18 — Tech stack selection restore test; closes Section 8 (Section 8)

**What changed**
- Added `TestWorkspaceSnapshot::techStackSnapshotRestoresSelectedTechnologies` in
  `tests/test_main.cpp`, completing Section 8's final Implementation Task ("Add
  tests or manual verification notes"). The existing fixture covered JSON
  round-trip, multi-document capture/restore, and logged-action snapshots, but the
  "Restore tech stack diagram selections from a snapshot" path was previously only
  verified by inspection. The new test pins the data path behind
  `MainWindow::restoreWorkspaceState`'s technology-toolbar re-sync: it builds a
  `TechStackCanvas` carrying two `TechLogoComponent`s (react, aws_lambda), captures
  it via `MainWindow::captureWorkspaceState`, round-trips through
  `WorkspaceSnapshot` JSON, restores into a fresh `TechStackCanvas`, and derives the
  selected-technology `QSet<QString>` exactly as `restoreWorkspaceState` does before
  calling `m_componentPalette->setSelectedTechnologies()`. It asserts both ids come
  back. The palette push itself stays GUI-bound (verified by inspection), as noted
  in the prior entries.
- No production-code change — the capture/restore logic was already in place; this
  test guards the selection-restore behavior against regression. This checks off
  the last unchecked Section 8 Implementation Task in PRD.md.

**Tests/checks run**
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs added to PATH for this run): build succeeded,
  `1/1 Test #1: uml_tests ... Passed`, 100% passed (3.66s).

**What remains**
- All Section 8 Implementation Tasks are now checked. Some Section 8
  Acceptance-Criteria boxes remain unchecked (e.g. "A snapshot is created after
  each user chat message", "Reverting logs a new chat action") — these are
  effectively satisfied by the implemented capture/log/revert flow but their
  checkboxes are left for a dedicated acceptance-criteria pass.
- Remaining PRD section 9 (natural-language prompt generation from UML).

## 2026-06-18 — Located the UML prompt generation code (Section 9)

**What changed**
- No code change. This is Section 9's first (investigative) Implementation Task:
  "Find the current UML prompt generation code". Located and recorded the relevant
  code so the remaining Section 9 tasks (mode setting + natural-language
  generation) have a precise map:
  - **Generator:** `PromptGenerator` (`src/prompt/PromptGenerator.h` /
    `PromptGenerator.cpp`) is a stateless static utility. Its single public entry
    point `PromptGenerator::generate(DiagramCanvas*, PromptPreset)`
    (`PromptGenerator.cpp:7`) dispatches on a `PromptPreset`
    (`OverviewFirst`/`NamesFirst`/`Grouped`) to one of three private generators.
  - **Current output is structured Markdown, NOT natural language.** All three
    presets emit a "# <Diagram Type>" heading then Markdown lists/sections:
    `ClassComponent` renders `**Fields**`/`**Methods**` bullet lists via
    `ClassField::toString()`/`ClassMethod::toString()`
    (`PromptGenerator.cpp:56-72`, `119-135`); every other component type is dumped
    as its `toText()` inside a fenced code block (`:75`, `:102`, `:137`).
    Connections render as `"from -> to (label)"` lines (`:37-43`, `:94-96`,
    `:142-149`). There is currently NO natural-language mode and NO mode setting —
    the only knob is the layout `PromptPreset`.
  - **Diagram-type naming:** `PromptGenerator::getDiagramTypeName`
    (`PromptGenerator.cpp:171`) maps `DiagramType` (incl. `TechStackDiagram`) to a
    display string; it only affects the top heading.
  - **Call sites / wiring:** `PromptWindow::updatePrompt()` calls
    `PromptGenerator::generate(m_canvas, m_currentPreset)`
    (`src/prompt/PromptWindow.cpp:63`); the preset is chosen in `OptionsPanel`'s
    combo box (`src/widgets/OptionsPanel.cpp:29-31`) and pushed via
    `MainWindow.cpp:115` (`m_promptWindow->setPreset(...)`). This is where a future
    natural-language/raw-UML MODE selector would plug in (alongside, or feeding
    into, the preset path).
  - **Settings home for the mode:** the `Settings`/`AiSettings` model
    (`src/Settings.h`) is the natural place to persist the new
    `natural_language`/`raw_uml` prompt-generation mode (next unchecked task: "Add
    a prompt generation mode setting").

**Tests/checks run**
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs added to PATH for this run) to confirm a green baseline before
  recording findings: build succeeded, `1/1 Test #1: uml_tests ... Passed`, 100%
  passed (3.00s). No production-code change in this task.

**What remains (Section 9)**
- Next unchecked: "Add a prompt generation mode setting"
  (`natural_language` default + `raw_uml`), then natural-language generation for
  classes / fields / methods / parameters / return types / inheritance /
  associations / tech stack diagrams, preserve raw UML mode, and tests.

## 2026-06-18 — Prompt generation mode setting (Section 9)

**What changed**
- Added the prompt-generation MODE to the persistent `Settings` model
  (`src/Settings.h` / `src/Settings.cpp`), Section 9's "Add a prompt generation
  mode setting" task. New pieces:
  - A `PromptMode` namespace with the two on-disk string constants
    `NaturalLanguage = "natural_language"` and `RawUml = "raw_uml"`, mirroring the
    existing `AiProvider` namespace.
  - A `PromptSettings` struct with `mode` (defaults to
    `PromptMode::NaturalLanguage`, matching the PRD default) and an
    `isValidMode()` helper.
  - A `Settings::prompt` member alongside `Settings::ai`.
  - `toJson()` now emits a `"prompt": { "mode": ... }` section; `fromJson()`
    parses it leniently — a missing `prompt` section or `mode` field falls back to
    the default, and an unknown/non-string mode falls back to
    `natural_language` (same pattern as `enabledProvider` -> `none`).
- The header doc was updated: the SETTINGS JSON FORMAT block now shows the
  `prompt.mode` field and its valid values / fallback rule.
- This is ONLY the setting (model/schema + persistence). The actual
  natural-language generation and the settings-UI control to choose the mode are
  separate, still-unchecked Section 9 tasks built on this field.
- Checked off "Add a prompt generation mode setting" in PRD.md (Section 9
  Implementation Tasks) and the matching Phase 8 line.

**Tests/checks run**
- Extended `TestSettings` in `tests/test_main.cpp`: `defaultsAreSensible` now
  asserts `prompt.mode == natural_language`; `roundTripsThroughJson` round-trips
  a `raw_uml` mode; added `promptModeDefaultsToNaturalLanguageWhenAbsent` (an
  older `{}` file) and `invalidPromptModeFallsBackToNaturalLanguage`.
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs added to PATH for this run): build succeeded,
  `1/1 Test #1: uml_tests ... Passed`, 100% passed (3.80s).

**What remains (Section 9)**
- Next unchecked: natural-language prompt generation for classes / fields /
  methods / parameters / return types / inheritance / associations / tech stack
  diagrams, preserve raw UML mode, and a settings UI control for the mode, plus
  tests. The `Settings::prompt.mode` field is now in place for the generator and
  UI tasks to consume.

## 2026-06-18 — Natural-language prompt generation for classes (Section 9)

**What changed**
- Added `PromptGenerator::classToNaturalLanguage(ClassComponent*)` (declared in
  `src/prompt/PromptGenerator.h`, implemented in `PromptGenerator.cpp`), the first
  piece of Section 9's `natural_language` prompt mode. It renders the CLASS ITSELF
  as a deterministic English sentence instead of PlantUML/Markdown:
  - named, non-abstract: `"There is a class named Dog."`
  - named, abstract: `"There is an abstract class named Animal."`
  - empty name: `"There is an unnamed class."` /
    `"There is an unnamed abstract class."`
  - a non-empty `comment()` appends one sentence:
    `" It is described as: <comment>."`
  Returns an empty string for a null pointer.
- This task is scoped to the class-level sentence only. Fields, methods,
  parameters, return types, inheritance, associations and tech-stack summaries are
  the separate, still-unchecked Section 9 tasks that will extend the
  natural-language generator; wiring the mode into `PromptGenerator::generate()` /
  `PromptWindow` (driven by `Settings::prompt.mode`) and a settings UI control are
  likewise their own later tasks. The new helper is a public static so it can be
  tested in isolation, matching the PRD's "deterministic enough to test" criterion.
- Documented the helper fully in the header (output format + null behavior).
- Checked off "Add natural language prompt generation for classes" in PRD.md
  (Section 9 Implementation Tasks).

**Tests/checks run**
- Added a `TestPromptGenerator` fixture in `tests/test_main.cpp` (registered in
  `main()`): asserts the named, abstract, with-comment, empty-name and null cases
  of `classToNaturalLanguage`. Added the `prompt/PromptGenerator.h` include.
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs added to PATH for this run): build succeeded,
  `1/1 Test #1: uml_tests ... Passed`, 100% passed (3.47s).

**What remains (Section 9)**
- Next unchecked: natural-language generation for fields, methods, parameters,
  return types, inheritance, associations and tech stack diagrams; preserving the
  raw UML output mode; a settings UI control for the mode; and wiring the mode
  into the generator/prompt window. The class-level sentence is now in place for
  the field/method generators to build on.

## 2026-06-18 — Natural language prompt generation for fields (Section 9)

**What changed**
- Added `PromptGenerator::fieldToNaturalLanguage(className, field)` (declared in
  `src/prompt/PromptGenerator.h`, implemented in the `.cpp`). It renders a single
  `ClassField` as one deterministic English sentence tied to its owning class,
  matching the PRD's attribute example: a typed field on the Dog class becomes
  "The Dog class has a field named name with type string." It also:
  - spells out the UML visibility marker when present (`+`→public, `-`→private,
    `#`→protected, `~`→package), e.g. "...has a private field named age with type int.";
  - omits the " with type ..." clause when the field has no type;
  - refers to a class with an empty name as "the unnamed class";
  - appends " It is described as: <comment>." when the field has a comment;
  - returns an empty string for a field with no name.
- Forward-declared `struct ClassField` in the header and documented the new
  helper's output format. No existing behavior changed; this is purely additive,
  ready to be consumed when the natural-language mode is wired into the prompt
  window (a later Section 9 task).

**Tests/checks run**
- Added six cases to `TestPromptGenerator` in `tests/test_main.cpp`:
  typed field, visibility spelled out, missing type omitted, comment appended,
  empty class name, and empty-string return for a nameless field.
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs added to PATH for this run): build succeeded,
  `1/1 Test #1: uml_tests ... Passed`, 100% passed (3.31s).

**What remains (Section 9)**
- Next unchecked: natural-language generation for methods, parameters, return
  types, inheritance, associations and tech stack diagrams; preserving the raw
  UML output mode; a settings UI control for the mode; and wiring the mode into
  the generator/prompt window. The class- and field-level sentences are now in
  place for the method generator to build on.

## 2026-06-18 — Natural language prompt generation for methods (Section 9)

**What changed**
- Added `PromptGenerator::methodToNaturalLanguage(className, method)` (declared
  in `src/prompt/PromptGenerator.h`, implemented in the `.cpp`), parallel to the
  existing `fieldToNaturalLanguage`. It renders one deterministic English
  sentence describing a single class METHOD/operation, tying it back to its
  owning class:
  - `"The Dog class has a method named bark."` (no visibility marker)
  - `"The Dog class has a public method named bark."` (spelled-out visibility:
    public/private/protected/package for +/-/#/~)
  - empty class name -> `"The unnamed class has a method named bark."`
  - a non-empty method comment appends `" It is described as: <comment>."`
  - returns an empty string when the method has no name.
- Scope is intentionally just the method itself (name + visibility + comment).
  Parameters and return types are the next two separate Section 9 tasks, so they
  are NOT described here yet — this keeps the change small and avoids starting a
  later task.
- Added a `struct ClassMethod;` forward declaration to the header and fully
  documented the new function's output format in its header comment.

**Tests/checks run**
- Added five tests to the prompt-generator fixture in `tests/test_main.cpp`:
  `methodToNaturalLanguageDescribesNamedMethod`, `...SpellsOutVisibility`,
  `...AppendsComment`, `...HandlesEmptyClassName`, and
  `...ReturnsEmptyForNamelessMethod`.
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs added to PATH for this run): build succeeded,
  `1/1 Test #1: uml_tests ... Passed`, 100% passed (3.38s).
- Checked off "Add natural language prompt generation for methods" in PRD.md
  (Section 9 Implementation Tasks).

**What remains (Section 9)**
- Next unchecked: natural-language generation for method parameters, return
  types, inheritance, associations and tech stack diagrams; preserving the raw
  UML output mode; and wiring the mode into the generator/prompt window. The
  method-level sentence is now in place for the parameter/return-type generators
  to build on.

## 2026-06-18 — Natural language for method parameters (Section 9)

**What changed**
- Added `PromptGenerator::parametersToNaturalLanguage(const ClassMethod& method)`
  (declared in `src/prompt/PromptGenerator.h`, implemented in the `.cpp`). It
  renders one deterministic English sentence describing a method's argument list,
  keyed on the method's own name ("The <name> method takes ..."). This is the
  parameter half of Section 9's method description; visibility/return type stay in
  their own generators (`methodToNaturalLanguage` / a later return-type task), so
  this task is scoped to parameters only.
- Behavior: the raw `method.parameters` text is split on commas; each item is
  split on the first ':' into `name: type` (an item with no ':' is a bare name
  with no type); empty items are ignored. Each argument becomes
  "<a/an> <type> argument named <name>" (or "an argument named <name>" when
  untyped). The indefinite article is chosen from the first letter of the word
  that follows it (vowel → "an"). Phrasing: one arg → as-is; two args → joined
  with " and " (no comma); three+ → ", "-separated with a final ", and ". No
  parameters → "The <name> method takes no arguments.". Returns empty for a
  nameless method (consistent with the other natural-language generators).
- Documented the new function's parsing rules and output format in its header
  comment.
- Checked off "Add natural language prompt generation for method parameters" in
  PRD.md (Section 9 Implementation Tasks).

**Tests/checks run**
- Added seven tests to the prompt-generator fixture in `tests/test_main.cpp`:
  `parametersToNaturalLanguageDescribesSingleTypedArgument`,
  `...ChoosesAnForVowelType`, `...DescribesUntypedArgument`,
  `...JoinsTwoArguments`, `...JoinsThreeArguments`, `...ReportsNoArguments`, and
  `...ReturnsEmptyForNamelessMethod`.
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs added to PATH for this run): build succeeded,
  `1/1 Test #1: uml_tests ... Passed`, 100% passed (3.37s).

**What remains (Section 9)**
- Next unchecked: natural-language generation for return types, inheritance,
  associations and tech stack diagrams; preserving the raw UML output mode; and
  wiring the mode into the generator/prompt window.

## 2026-06-18 — Verify the app saves settings when changed (Section 4)

**What changed**
- Backed Section 4's acceptance criterion "The app saves settings when changed"
  with an end-to-end test of the exact data path `SettingsDialog::onAccept()`
  uses: change values in the dialog, collect via `currentSettings()`, persist via
  `Settings::save()`, then reload from disk and confirm the CHANGED values round-
  trip identically.
- Added `TestSettingsDialog::changedSettingsArePersistedAndReloadIdentically()`
  in `tests/test_main.cpp`. It opens the dialog on default settings, changes the
  enabled provider, Claude token, Ollama base URL/model, and prompt mode via
  `setSettings()`, saves the collected model to a `QTemporaryDir` path (so the
  real OS settings file is never touched), reloads with `Settings::load()`, and
  asserts every changed field persisted.
- No production code changed: the save-on-change wiring already existed
  (`onAccept()` -> `currentSettings()` -> `Settings::save()`); this task only
  added the missing observable-behavior coverage and checked the criterion off.
- Checked off "The app saves settings when changed" in PRD.md (Section 4
  Acceptance Criteria).

**Tests/checks run**
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs added to PATH for this run): build succeeded,
  `1/1 Test #1: uml_tests ... Passed`, 100% passed (3.49s).

**What remains (Section 4)**
- Next unchecked acceptance criteria: missing-settings-file handling creates
  defaults; invalid settings files handled gracefully; the schema includes an AI
  section; provider selection (none/claude/openai/ollama); saving each token /
  Ollama URL+model; and tokens not printed in logs. The underlying load/save and
  schema logic is implemented and tested at the model level — these remaining
  items are verification/check-off tasks.

## 2026-06-18 — Verify missing settings files create defaults (Section 4)

**What changed**
- Backed Section 4's acceptance criterion "Missing settings files are handled by
  creating default settings." The behavior is already implemented
  (`Settings::loadOrCreateDefaults()` writes a fresh defaults file when none
  exists) and wired into app startup (`MainWindow.cpp:126` calls
  `loadOrCreateDefaults()`).
- Strengthened the existing
  `TestSettings::loadOrCreateDefaultsWritesDefaultsWhenMissing()` test in
  `tests/test_main.cpp` so it asserts the missing-file path writes a COMPLETE
  default settings document (every field) rather than just two keys: reloaded
  enabledProvider=none, empty Claude/OpenAI tokens, default Ollama base URL,
  empty Ollama model, and prompt mode=natural_language.
- No production code changed — this was a verification/check-off task.
- Checked off "Missing settings files are handled by creating default settings"
  in PRD.md (Section 4 Acceptance Criteria).

**Tests/checks run**
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs added to PATH for this run): build succeeded,
  `1/1 Test #1: uml_tests ... Passed`, 100% passed (3.39s).

**What remains (Section 4)**
- Next unchecked acceptance criteria: invalid settings files handled gracefully;
  the schema includes an AI section; provider selection
  (none/claude/openai/ollama); saving each token / Ollama URL+model; and tokens
  not printed in logs. The underlying load/save and schema logic is implemented
  and tested — these remaining items are verification/check-off tasks.

## 2026-06-18 — Verify invalid settings files are handled gracefully (Section 4)

**What changed**
- Backed Section 4's acceptance criterion "Invalid settings files are handled
  gracefully." The behavior is already implemented: `Settings::load()` flags
  corrupt content via its `corrupt` out-param, and `loadOrCreateDefaults()`
  self-heals by backing up the bad file to `<path>.corrupt` and writing fresh
  defaults.
- Existing tests already covered MALFORMED bytes (`{not valid json`). Added
  `TestSettings::loadOrCreateDefaultsRecoversFromNonObjectRootFile()` to cover
  the distinct case of a WELL-FORMED JSON file whose root is not an object
  (`[1, 2, 3]`) — this parses without a `QJsonParseError` yet is still invalid
  settings, exercising a different code path. The test asserts `load()` reports
  it as corrupt/existed, then `loadOrCreateDefaults()` returns usable defaults,
  sets an error, backs up the bad file, and rewrites a valid defaults file that
  reloads as a non-corrupt object.
- No production code changed — this was a verification/check-off task.
- Checked off "Invalid settings files are handled gracefully" in PRD.md
  (Section 4 Acceptance Criteria).

**Tests/checks run**
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs added to PATH for this run): build succeeded,
  `1/1 Test #1: uml_tests ... Passed`, 100% passed (3.44s).

**What remains (Section 4)**
- Next unchecked acceptance criteria: the schema includes an AI section;
  provider selection (none/claude/openai/ollama); saving each token / Ollama
  URL+model; and tokens not printed in logs. The underlying logic is implemented
  and tested — these remaining items are verification/check-off tasks.

## 2026-06-18 — Verify the settings schema includes an AI section (Section 4)

**What changed**
- Backed Section 4's acceptance criterion "The settings schema includes an AI
  section." The schema already carries it: `Settings::ai` is an `AiSettings`
  struct serialized under the top-level `"ai"` key by `Settings::toJson()`
  (`src/Settings.h`, `src/Settings.cpp`), with `enabledProvider` plus nested
  `claude`/`openai`/`ollama` sub-sections.
- Added `TestSettings::schemaIncludesAiSection()` to `tests/test_main.cpp`. It
  parses the serialized default settings document and asserts the on-disk JSON
  (not just the in-memory struct) contains an `"ai"` object holding
  `enabledProvider` (default `none`), `claude.apiToken`, `openai.apiToken`, and
  `ollama.baseUrl` + `ollama.model`, and that the section round-trips back to
  the default model.
- No production code changed — this was a verification/check-off task.
- Checked off "The settings schema includes an AI section" in PRD.md (Section 4
  Acceptance Criteria).

**Tests/checks run**
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs added to PATH for this run): build succeeded,
  `1/1 Test #1: uml_tests ... Passed`, 100% passed (3.32s).

**What remains (Section 4)**
- Next unchecked acceptance criteria: provider selection
  (none/claude/openai/ollama); saving each token / Ollama URL+model; and tokens
  not printed in logs. The underlying load/save and schema logic is implemented
  and tested — these remaining items are verification/check-off tasks.

## 2026-06-18 — Verify users can select each AI provider (Section 4)

**What changed**
- Backed Section 4's acceptance criterion "Users can select `none`, `claude`,
  `openai`, or `ollama` as the enabled provider." The UI already implements this:
  `SettingsDialog` builds a provider drop-down with exactly the four valid
  providers (`SettingsDialog.cpp:26-31`), and `currentSettings()` reads the
  selection back via the combo's userData (`SettingsDialog.cpp:108`).
- Added `TestSettingsDialog::userCanSelectEachProvider()` to
  `tests/test_main.cpp`. It opens the dialog, asserts the provider combo offers
  exactly 4 options, then drives the combo box (as a user would) to each of the
  four providers in turn and confirms `currentSettings().ai.enabledProvider`
  reflects the selection. Existing tests only round-tripped a couple providers
  via `setSettings`; this exercises the actual widget selection for all four.
- No production code changed — this was a verification/check-off task.
- Checked off "Users can select none/claude/openai/ollama as the enabled
  provider" in PRD.md (Section 4 Acceptance Criteria).

**Tests/checks run**
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs added to PATH for this run): build succeeded,
  `1/1 Test #1: uml_tests ... Passed`, 100% passed (3.26s).

**What remains (Section 4)**
- Next unchecked acceptance criteria: Claude token can be saved; ChatGPT/OpenAI
  token can be saved; Ollama base URL and model can be saved; tokens are not
  printed directly in logs. The underlying save/load logic is implemented and
  tested — these remaining items are verification/check-off tasks.

## 2026-06-18 — Verify the Claude token can be saved (Section 4)

**What changed**
- Backed Section 4's acceptance criterion "Claude token can be saved." The
  save/load path is already implemented (SettingsDialog collects the Claude
  token into `Settings::ai.claudeApiToken` and persists it via
  `Settings::save()`).
- Added `TestSettingsDialog::claudeTokenCanBeSaved()` to `tests/test_main.cpp`.
  Unlike the existing round-trip tests (which go through `setSettings()`), this
  one locates the actual Claude token QLineEdit by its placeholder text and
  types into it as a user would, then collects via `currentSettings()`, saves to
  a temp file, reloads, and asserts the typed token survived the round trip.
- No production code changed — this was a verification/check-off task.
- Checked off "Claude token can be saved" in PRD.md (Section 4 Acceptance
  Criteria).

**Tests/checks run**
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs on PATH for this run): build succeeded,
  `1/1 Test #1: uml_tests ... Passed`, 100% passed (3.50s).

**What remains (Section 4)**
- Next unchecked acceptance criteria: ChatGPT/OpenAI token can be saved; Ollama
  base URL and model can be saved; tokens are not printed directly in logs. The
  underlying save/load logic is implemented and tested — these remaining items
  are verification/check-off tasks.

## 2026-06-18 — Verify the ChatGPT/OpenAI token can be saved (Section 4)

**What changed**
- Backed Section 4's acceptance criterion "ChatGPT/OpenAI token can be saved."
  The save/load path is already implemented (SettingsDialog collects the OpenAI
  token into `Settings::ai.openAiApiToken` and persists it via
  `Settings::save()`).
- Added `TestSettingsDialog::openAiTokenCanBeSaved()` to `tests/test_main.cpp`,
  mirroring the existing `claudeTokenCanBeSaved()` test. It locates the actual
  OpenAI token QLineEdit by its placeholder text ("OpenAI API token") and types
  into it as a user would, then collects via `currentSettings()`, saves to a
  temp file, reloads, and asserts the typed token survived the round trip.
- No production code changed — this was a verification/check-off task.
- Checked off "ChatGPT/OpenAI token can be saved" in PRD.md (Section 4
  Acceptance Criteria).

**Tests/checks run**
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs on PATH for this run): build succeeded,
  `1/1 Test #1: uml_tests ... Passed`, 100% passed (3.37s).

**What remains (Section 4)**
- Next unchecked acceptance criteria: Ollama base URL and model can be saved;
  tokens are not printed directly in logs. The underlying save/load logic is
  implemented and tested — these remaining items are verification/check-off
  tasks.

## 2026-06-18 — Verify Ollama base URL and model can be saved (Section 4)

**What changed**
- Backed Section 4's acceptance criterion "Ollama base URL and model can be
  saved." The save/load path is already implemented (SettingsDialog collects the
  Ollama URL/model into `Settings::ai.ollamaBaseUrl`/`ollamaModel` and persists
  them via `Settings::save()`).
- Added `TestSettingsDialog::ollamaBaseUrlAndModelCanBeSaved()` to
  `tests/test_main.cpp`, mirroring the existing `claudeTokenCanBeSaved()` /
  `openAiTokenCanBeSaved()` tests. It locates the actual Ollama URL line edit
  (placeholder "http://localhost:11434") and model line edit (placeholder
  "e.g. llama3") and types into them as a user would, then collects via
  `currentSettings()`, saves to a temp file, reloads, and asserts both typed
  values survived the round trip.
- No production code changed — this was a verification/check-off task.
- Checked off "Ollama base URL and model can be saved" in PRD.md (Section 4
  Acceptance Criteria).

**Tests/checks run**
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs on PATH for this run): build succeeded,
  `1/1 Test #1: uml_tests ... Passed`, 100% passed (3.37s).

**What remains (Section 4)**
- Next unchecked acceptance criterion: tokens are not printed directly in logs.
  The remaining work spans other sections (AI provider interface, chat window,
  structured responses, snapshots, natural-language prompt details).

## 2026-06-18 — Verify tokens are not printed directly in logs (Section 4)

**What changed**
- Backed Section 4's last security acceptance criterion "Tokens are not printed
  directly in logs." No production code needed to change: the app does no logging
  of tokens (no qDebug/qInfo/qWarning/qCritical anywhere that touches a token),
  and the AI clients already scrub any provider/transport error string through
  `AiClient::maskToken()` before surfacing it.
- Added `TestSettings::tokensAreNotPrintedInLogs()` to `tests/test_main.cpp`. It
  installs a capturing `qInstallMessageHandler` (via a new namespace-scoped
  `capturingMessageHandler` that records every log line), then exercises every
  token-handling path — Settings `save()`/`load()` round trip with both tokens
  populated, a failing save to an inaccessible path (so its error string is
  produced), and construction of token-bearing `ClaudeAiClient`/`OpenAiClient` —
  restores the previous handler, and asserts none of the distinctive secrets ever
  appear in the captured output.
- Checked off "Tokens are not printed directly in logs" in PRD.md (Section 4
  Acceptance Criteria). This completes all Section 4 acceptance criteria.

**Tests/checks run**
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs on PATH for this run): build succeeded,
  `1/1 Test #1: uml_tests ... Passed`, 100% passed (3.42s).

**What remains**
- Section 4 is fully checked off. Remaining unchecked work spans Section 5 (AI
  provider interface acceptance criteria), Section 6 (chat window send/display/
  timestamps/select/revert), Section 7 (structured-response parsing/validation
  and replace_file/create_file apply, failure reporting, snapshots), Section 8
  (snapshot creation triggers, revert logging/file-safety), and Section 9
  (per-element natural-language description acceptance criteria).

## 2026-06-18 — Verify there is a provider-agnostic AI interface (Section 5)

**What changed**
- Backed Section 5's acceptance criterion "There is a provider-agnostic AI
  interface." No production code changed: the abstraction already exists as the
  pure-virtual `AiClient` (`src/ai/AiClient.h`) with provider-agnostic
  `AiRequest`/`AiResponse` value types (`src/ai/AiTypes.h`); every concrete
  backend (Claude/OpenAI/Ollama) subclasses it and callers hold it via
  `AiClientPtr`.
- This criterion is already covered by the existing `TestAiClient` suite in
  `tests/test_main.cpp` — in particular `interfaceIsUsableThroughBasePointer()`,
  which drives a stub through the abstract base pointer (never a concrete
  provider type), plus `enabledClientReturnsSuccess()` and
  `disabledClientFailsGracefully()`. Verified rather than adding a redundant test.
- Checked off "There is a provider-agnostic AI interface" in PRD.md (Section 5
  Acceptance Criteria).

**Tests/checks run**
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs on PATH for this run): build succeeded,
  `1/1 Test #1: uml_tests ... Passed`, 100% passed (2.84s).

**What remains (Section 5)**
- Next unchecked acceptance criteria: Claude/OpenAI/Ollama implemented behind the
  interface; `none` fails gracefully; API errors shown without crashing; full
  tokens never displayed in error messages; AI interface testable independently
  of the UI. The implementations and tests already exist — these are
  verification/check-off tasks.

## 2026-06-18 — Verify Claude is implemented behind the interface (Section 5)

**What changed**
- Backed Section 5's acceptance criterion "Claude is implemented behind the
  interface." No production code changed: `ClaudeAiClient` (`src/ai/ClaudeAiClient.h`)
  already subclasses the provider-agnostic `AiClient` and implements the full
  contract — `providerId()` → AiProvider::Claude, an `isEnabled()` token gate,
  a synchronous non-throwing `sendMessage()` that speaks the Anthropic Messages
  REST API, plus static network-free `buildRequestBody()`/`parseHttpResponse()`
  helpers so the wire format is unit-testable without live calls.
- This criterion is already covered by the existing `TestClaudeAiClient` suite in
  `tests/test_main.cpp`: `providerIdAndEnabledGate()`, `disabledClientFailsWithoutNetwork()`,
  `buildRequestBodyShape()`, `buildRequestBodyOmitsEmptySystem()`,
  `parseHttpResponseSuccessConcatenatesTextBlocks()`,
  `parseHttpResponseApiErrorIsSurfaced()`, and `parseHttpResponseTransportErrorFallsBack()`.
  Verified rather than adding a redundant test.
- Checked off "Claude is implemented behind the interface" in PRD.md (Section 5
  Acceptance Criteria).

**Tests/checks run**
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs on PATH): build succeeded, `1/1 Test #1: uml_tests ... Passed`,
  100% passed (2.82s).

**What remains (Section 5)**
- Next unchecked acceptance criteria: OpenAI/ChatGPT and Ollama implemented behind
  the interface; `none` fails gracefully; API errors shown without crashing; full
  tokens never displayed in error messages; AI interface testable independently of
  the UI. Implementations and tests already exist — these are verification/check-off
  tasks. Sections 6–9 also have remaining unchecked items.

## 2026-06-18 — Verify Ollama is implemented behind the interface (Section 5)

**What changed**
- Backed Section 5's acceptance criterion "Ollama is implemented behind the
  interface." No production code changed: `OllamaAiClient`
  (`src/ai/OllamaAiClient.h` / `.cpp`) already subclasses the provider-agnostic
  `AiClient` and implements the full contract — `providerId()` →
  AiProvider::Ollama, an `isEnabled()` gate requiring a non-empty base URL AND
  model (no token, local server), a synchronous non-throwing `sendMessage()`
  that POSTs to `<baseUrl>/api/chat`, plus static network-free
  `buildRequestBody()` / `chatEndpoint()` / `parseHttpResponse()` helpers so the
  wire format is unit-testable without live calls.
- This criterion is already covered by the existing `TestOllamaAiClient` suite in
  `tests/test_main.cpp`: `providerIdAndEnabledGate()`,
  `disabledClientFailsWithoutNetwork()`,
  `chatEndpointJoinsPathToleratingTrailingSlash()`, `buildRequestBodyShape()`,
  `buildRequestBodyOmitsEmptySystem()`,
  `parseHttpResponseSuccessReturnsMessageContent()`,
  `parseHttpResponseApiErrorIsSurfaced()`, and
  `parseHttpResponseTransportErrorFallsBack()`. Verified rather than adding a
  redundant test.
- Checked off "Ollama is implemented behind the interface" in PRD.md (Section 5
  Acceptance Criteria).

**Tests/checks run**
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs on PATH): build succeeded, `1/1 Test #1: uml_tests ... Passed`,
  100% passed (2.91s).

**What remains (Section 5)**
- Next unchecked acceptance criteria: `none` fails gracefully; API errors shown
  without crashing; full tokens never displayed in error messages; AI interface
  testable independently of the UI. The implementations and tests already exist —
  these are verification/check-off tasks. Sections 6–9 also have remaining
  unchecked items.

## 2026-06-18 — Verify `none` provider fails gracefully (Section 5)

**What changed**
- Backed Section 5's acceptance criterion "If AI provider is `none`, attempts to
  send messages fail gracefully." No production code changed: the factory
  (`src/ai/AiClientFactory.cpp`) already maps "none" (and any unknown/invalid
  provider string) to an internal `NoneAiClient` that never contacts a backend —
  `isEnabled()` is false and `sendMessage()` returns a graceful, token-free
  `AiResponse::failure("No AI provider is enabled. Select a provider in
  Settings.")`. The factory always returns a non-null client, so callers need no
  null check.
- This criterion is already covered by existing tests in `tests/test_main.cpp`:
  `TestAiClientFactory::noneProviderBuildsDisabledClientThatFailsGracefully()`
  (default "none" → disabled client; `sendMessage()` returns `!ok()`, has an
  error, empty rawText) and `unknownProviderFallsBackToDisabledNoneClient()`,
  plus `TestAiClient::disabledClientFailsGracefully()`. Verified rather than
  adding a redundant test.
- Checked off the criterion in PRD.md (Section 5 Acceptance Criteria).

**Tests/checks run**
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs on PATH): build succeeded, `1/1 Test #1: uml_tests ... Passed`,
  100% passed (3.21s).

**What remains (Section 5)**
- Next unchecked acceptance criteria: API errors shown without crashing; full
  tokens never displayed in error messages; AI interface testable independently
  of the UI. Implementations and tests already exist — these are
  verification/check-off tasks. Sections 6–9 also have remaining unchecked items.

## 2026-06-18 — Verify API errors are shown to the user without crashing (Section 5)

**What changed**
- Backed Section 5's acceptance criterion "API errors are shown to the user
  without crashing the app." No production code changed: the chat submit handler
  `MainWindow::onChatMessageSubmitted()` (`src/MainWindow.cpp`) already handles the
  failure path cleanly — after `client->sendMessage(request)`, it checks
  `response.hasError()` and, when true, posts the UI-safe `response.error.message`
  as a system chat message (`ChatMessage::system("AI error: " + ...)`) and returns
  early. The call cannot throw (every provider's synchronous `sendMessage()`
  returns a non-throwing `AiResponse::failure(...)` on transport/API errors), and
  the not-configured/`none` and invalid-JSON paths are likewise surfaced as system
  messages rather than crashing.
- The error-surfacing contract is already covered by the per-provider parser tests
  in `tests/test_main.cpp` (`parseHttpResponseApiErrorIsSurfaced` /
  `parseHttpResponseTransportErrorFallsBack` for Claude/OpenAI/Ollama) and the
  factory/disabled-client tests. Verified rather than adding a redundant test.
- Checked off the criterion in PRD.md (Section 5 Acceptance Criteria).

**Tests/checks run**
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs on PATH): build succeeded, `1/1 Test #1: uml_tests ... Passed`,
  100% passed (3.51s).

**What remains (Section 5)**
- Next unchecked acceptance criteria: full tokens never displayed in error
  messages; AI interface testable independently of the UI. Implementations and
  tests already exist — these are verification/check-off tasks. Sections 6–9 also
  have remaining unchecked items.

## 2026-06-18 — Verify full API tokens are never displayed in error messages (Section 5)

**What changed**
- Backed Section 5's acceptance criterion "Full API tokens are never displayed in
  error messages." No production code changed. The two token-bearing clients
  (`src/ai/ClaudeAiClient.cpp`, `src/ai/OpenAiClient.cpp`) already scrub the token
  from any error string in `sendMessage()` as defense in depth: after
  `parseHttpResponse(...)`, when `response.hasError()` they run
  `response.error.message = maskToken(response.error.message, m_apiToken)` before
  returning. `AiClient::maskToken()` (`src/ai/AiClient.h`) replaces every
  occurrence of the trimmed secret with a fixed `"***"` marker (no part of the
  token preserved; empty/whitespace secret is a no-op). All first-party failure
  messages (`AiResponse::failure(...)`) are constructed token-free, and the Ollama
  client carries no token at all.
- This criterion is already covered by the existing
  `TestAiClient::maskTokenRedactsEverySecretOccurrence()` test in
  `tests/test_main.cpp`, which asserts a leaked token (including repeated
  occurrences and a padded stored secret) is fully redacted, non-secret text is
  preserved, and an empty/whitespace secret leaves text untouched. Verified rather
  than adding a redundant test.
- Checked off the criterion in PRD.md (Section 5 Acceptance Criteria).

**Tests/checks run**
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs on PATH): build succeeded, `1/1 Test #1: uml_tests ... Passed`,
  100% passed (3.12s).

**What remains (Section 5)**
- One unchecked acceptance criterion: "The AI interface can be tested
  independently from the UI" (implementation + `TestAiClient` stub tests already
  exist — a verification/check-off task). Sections 6–9 also have remaining
  unchecked items.

## 2026-06-18 — Verify the AI interface can be tested independently from the UI (Section 5)

**What changed**
- Backed Section 5's final acceptance criterion "The AI interface can be tested
  independently from the UI." No production code changed. The abstract `AiClient`
  interface (`src/ai/AiClient.h`) is implemented in the test suite by a UI-free
  test double `StubAiClient` (`tests/test_main.cpp`), which echoes the last user
  message on success and fails gracefully when disabled. `TestAiClient` drives it
  both directly and through a base pointer (`AiClientPtr`) in
  `interfaceIsUsableThroughBasePointer()`, proving callers depend only on the
  abstract interface, never a concrete provider type or any UI component.
- Beyond the stub, the entire AI surface is exercised network-free and UI-free:
  `TestClaudeAiClient`, `TestOpenAiClient`, `TestOllamaAiClient` pin provider
  identity, the enabled/disabled gate, graceful not-configured failure, and the
  static request-builder/response-parser wire helpers; `TestAiClientFactory`
  builds clients from settings without instantiating any widget. Verified rather
  than adding a redundant test.
- Checked off the criterion in PRD.md (Section 5 Acceptance Criteria). All Section
  5 acceptance criteria and implementation tasks are now complete.

**Tests/checks run**
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs on PATH): build succeeded, `1/1 Test #1: uml_tests ... Passed`,
  100% passed (3.92s).

**What remains**
- Section 5 is fully complete. Sections 1 (numbered filenames / save-without-
  dialog acceptance items), 6, 7, 8, and 9 still have unchecked acceptance
  criteria; the Phase 1–8 checklist in Section 10 also has remaining items.

## 2026-06-18 — Verify the chat window appears at the bottom of the screen (Section 6)

**What changed**
- Backed Section 6's acceptance criterion "Chat window appears at the bottom of
  the screen." No production code changed: `MainWindow::setupEditorPage()`
  (`src/MainWindow.cpp`) already builds the editor page with a `QVBoxLayout` that
  adds the diagram tab widget, then the tool-selection `ToolBar`, then the
  `ChatPanel` last — pinning the chat panel to the very bottom of the workspace
  (`m_chatPanel = new ChatPanel(m_editorPage); layout->addWidget(m_tabWidget);
  layout->addWidget(m_toolBar); layout->addWidget(m_chatPanel);`).
- Added a focused regression test `TestChatPanel::chatPanelIsPinnedToBottomOf
  EditorPage()` in `tests/test_main.cpp`. It constructs a real `MainWindow`
  (with `QStandardPaths` test mode enabled around construction so the startup
  settings load stays hermetic), finds the `ChatPanel`, and asserts the observable
  structure: the panel lives in the editor page's vertical `QVBoxLayout` and is its
  final (bottom-most) item (`layout->indexOf(chat) == layout->count() - 1`).
  Added `#include <QVBoxLayout>` to the test file.
- Checked off the criterion in PRD.md (Section 6 Acceptance Criteria).

**Tests/checks run**
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs on PATH): build succeeded, `1/1 Test #1: uml_tests ... Passed`,
  100% passed (3.58s).

**What remains (Section 6)**
- Remaining unchecked acceptance criteria: user can type/send messages; user and
  AI messages appear in the chat; each message/action has a timestamp; user can
  select a previous message; revert-to-message restores the workspace, updates the
  canvas/document state, and logs a new action. Sections 7, 8, and 9 also have
  remaining unchecked items.

## 2026-06-18 — Verify user messages appear in the chat (Section 6)

**What changed**
- Backed Section 6's acceptance criterion "User messages appear in the chat." No
  production code changed: `MainWindow::onChatMessageSubmitted()`
  (`src/MainWindow.cpp:949`) already appends the submitted text to the timeline as
  a `ChatMessage::user(text)` "You" entry before contacting any provider, and the
  ChatPanel's `messageSubmitted` signal is wired to that slot in
  `setupEditorPage()` (`src/MainWindow.cpp:398`).
- Added an end-to-end regression test
  `TestChatPanel::submittedUserMessageAppearsInTimeline()` in
  `tests/test_main.cpp`. It constructs a real `MainWindow` (with
  `QStandardPaths` test mode enabled so the startup settings load is hermetic and
  the AI provider defaults to "none"), finds the `ChatPanel`, types into the input
  field via `setInputText()`, and submits with `sendCurrentMessage()`. It asserts
  the user's message appears as the first timeline entry ("You" + the body text)
  and that the input field is cleared. No network call occurs (the "none" provider
  returns early after echoing the user message and adding a System notice).
- Checked off the criterion in PRD.md (Section 6 Acceptance Criteria).

**Tests/checks run**
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs on PATH): build succeeded, `1/1 Test #1: uml_tests ... Passed`,
  100% passed (3.58s).

**What remains (Section 6)**
- Remaining unchecked acceptance criteria: AI messages appear in the chat; each
  message/action has a timestamp; user can select a previous message; revert-to-
  message restores the workspace, updates the canvas/document state, and logs a new
  action. Sections 7, 8, and 9 also have remaining unchecked items.

## 2026-06-18 — Verify AI messages appear in the chat (Section 6)

**What changed**
- Backed Section 6's acceptance criterion "AI messages appear in the chat." No
  production code changed: `MainWindow::onChatMessageSubmitted()`
  (`src/MainWindow.cpp:1024`) already parses the provider's structured JSON reply,
  derives the user-facing display text (`message` → `summary` → placeholder), and
  appends it to the timeline via `m_chatPanel->addChatMessage(ChatMessage::ai(
  display), ...)`. Provider errors and not-configured/none cases are surfaced as
  `ChatMessage::system(...)` entries instead.
- Added a focused regression test `TestChatPanel::aiReplyAppearsInTimeline()` in
  `tests/test_main.cpp`. It exercises the exact local pipeline the slot uses —
  network-free — by supplying a raw structured JSON reply directly, parsing it with
  `StructuredAiResponseParser::parse`, applying MainWindow's display-text fallback
  rule, and appending the result as a `ChatMessage::ai(...)` to a real `ChatPanel`.
  It asserts the AI reply renders as an "AI" entry carrying the user-facing message
  ("Added the Dog class.") and not the raw JSON/operations. This complements the
  existing panel rendering test by pinning the parse→display→append transformation.
- Checked off the criterion in PRD.md (Section 6 Acceptance Criteria).

**Tests/checks run**
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs on PATH): build succeeded, `1/1 Test #1: uml_tests ... Passed`,
  100% passed (3.39s).

**What remains (Section 6)**
- Remaining unchecked acceptance criteria: each chat message/action has a
  timestamp; user can select a previous message; revert-to-message restores the
  workspace, updates the canvas/document state, and logs a new action. Sections 7,
  8, and 9 also have remaining unchecked items.

## 2026-06-18 — Verify each chat message/action has a timestamp (Section 6)

**What changed**
- Backed Section 6's acceptance criterion "Each chat message/action has a
  timestamp." No production code changed: both timeline models already carry a
  `QDateTime timestamp` and stamp the current time in their factories —
  `ChatMessage` (`src/widgets/ChatMessage.h:42`, `user()/ai()/system()`) and
  `ActionLogMessage` (`src/widgets/ActionLogMessage.h:56`, the per-action
  factories). `ChatPanel::addChatMessage()`/`addActionLog()`
  (`src/widgets/ChatPanel.cpp:124,145`) render each entry's `formattedTime()`
  ("HH:mm") as a `· HH:mm` suffix on the heading/activity line, included in both
  the rich-text display and the plain text exposed via `messageTextAt()`.
- Confirmed the criterion is already pinned by tests in `tests/test_main.cpp`:
  the panel-level `TestChatPanel::timelineShowsAllSendersAndActionWithTimestamps()`
  asserts a rendered timestamp ("09:01".."09:04") on user, action, AI, and system
  entries; plus model-level tests for both types (`formattedTimeIs24Hour`,
  `formattedTimeEmptyWhenInvalid`, default-timestamp-stamped). No new test was
  needed — coverage already targets this exact criterion.
- Checked off the criterion in PRD.md (Section 6 Acceptance Criteria).

**Tests/checks run**
- Built and ran the full suite via `mingw32-make test` (MinGW 13.1.0 + Qt 6.11.1,
  both `bin` dirs on PATH): build succeeded, `1/1 Test #1: uml_tests ... Passed`,
  100% passed (3.20s).

**What remains (Section 6)**
- Remaining unchecked acceptance criteria: user can select a previous chat
  message; revert-to-message restores the workspace, updates the canvas/document
  state, and logs a new action. Sections 7, 8, and 9 also have remaining unchecked
  items.

---

## Section 6 — User can select a previous chat message

**What changed**
- Added a selection concept to `ChatPanel` (previously entries only supported
  double-click-to-revert with no notion of a selected entry):
  - `selectedIndex()` getter (returns -1 when nothing is selected),
    `setSelectedIndex(int)` slot (validates the index; only -1 clears, other
    out-of-range values are ignored; no-op when already selected), and a
    `selectionChanged(int)` signal.
  - A single click on a timeline entry now selects it and applies a subtle blue
    highlight; the existing double-click still selects AND requests a revert.
  - Tracked rendered entry labels in `m_entries` (parallel to `m_messageTexts`)
    so the selected entry can be highlighted; `clearMessages()` resets selection.
- Updated the `ChatPanel.h` header docs (selection section, eventFilter, new
  members) per the header-documentation rule.
- Added test `selectingAChatMessageTracksAndSignals` covering initial -1,
  selection + signal, same-index no-op, switching, -1 clear, out-of-range
  ignore, and reset on clearMessages().

**Tests/checks run**
- Built and ran the full suite via the MinGW kit's make (`mingw32-make test`,
  Qt 6.11.1 + MinGW 13.1.0): build succeeded, `1/1 Test #1: uml_tests ... Passed`,
  100% passed (3.37s).

**What remains (Section 6)**
- Remaining unchecked acceptance criteria: user can revert the workspace to the
  state immediately after the selected message; reverting updates the
  canvas/document state; reverting logs a new action. Sections 7, 8, and 9 also
  have remaining unchecked items.

---

## Section 6 — User can revert the workspace to the state immediately after the selected message

**What changed**
- Added `ChatPanel::revertSelected()` (`src/widgets/ChatPanel.cpp:252`), a slot
  that reverts the workspace to the entry the user has selected via single click
  (`selectedIndex()`). It is a thin wrapper over `requestRevert(selectedIndex())`:
  a no-op when nothing is selected, otherwise it emits `revertRequested(index)`,
  which `MainWindow::onChatRevertRequested` already turns into a snapshot restore
  (`restoreWorkspaceState`) plus a `revertedWorkspace()` action log. This ties the
  selection feature added in the previous task to the existing revert flow, so
  reverting is now driven by the user's selected message (not only the
  double-click shortcut that selects+reverts in one gesture).
- Documented the new slot in `ChatPanel.h` per the header-documentation rule.
- Added test `revertSelectedRevertsTheSelectedEntry` (`tests/test_main.cpp`):
  asserts no-op when nothing is selected, that revertSelected() emits
  revertRequested with the selected index, that the selected entry's snapshot is
  the one that would be restored, and that switching selection switches the target.

**Tests/checks run**
- Built and ran the full suite via `mingw32-make test` (Qt 6.11.1 + MinGW 13.1.0,
  both kit `bin` dirs on PATH): build succeeded, `1/1 Test #1: uml_tests ...
  Passed`, 100% passed (3.36s).
- Checked off the Section 6 criterion "User can revert the workspace to the state
  immediately after the selected message" in PRD.md.

**What remains (Section 6)**
- Remaining unchecked acceptance criteria: "Reverting updates the canvas and
  document state" and "Reverting logs a new action in the chat" (both are
  implemented in onChatRevertRequested; they still need a dedicated check/test).
  Sections 7, 8, and 9 also have remaining unchecked items.

---

## Section 6 — Reverting updates the canvas and document state

**What changed**
- Backed Section 6's acceptance criterion "Reverting updates the canvas and
  document state." No production code changed: the revert flow already updates the
  canvas/document state — `MainWindow::onChatRevertRequested` (`src/MainWindow.cpp:1047`)
  parses the selected entry's `WorkspaceSnapshot` and calls `restoreWorkspaceState`
  (`src/MainWindow.cpp:876`), which rebuilds every document tab by deserializing the
  stored content onto fresh canvases (`DiagramCanvas::restoreFromSnapshot` /
  `DiagramSerializer::deserialize`).
- Added a focused regression test `revertUpdatesCanvasAndDocumentState()` in
  `tests/test_main.cpp` (TestWorkspaceSnapshot). It captures a snapshot of a class
  diagram containing only "Dog", makes a post-snapshot edit (adds "Cat"), then
  restores the live canvas in place via `restoreFromSnapshot` and asserts the
  canvas state rolls back to the snapshot — the "Cat" edit is gone and only "Dog"
  remains. This pins the observable per-canvas effect the revert relies on; the tab
  rebuild itself is GUI-bound and verified by inspection.
- Checked off the criterion in PRD.md (Section 6 Acceptance Criteria).

**Tests/checks run**
- Built and ran the full suite via `mingw32-make test` (Qt 6.11.1 + MinGW 13.1.0,
  both kit `bin` dirs on PATH): build succeeded, `1/1 Test #1: uml_tests ...
  Passed`, 100% passed (3.25s).

**What remains (Section 6)**
- Remaining unchecked acceptance criterion: "Reverting logs a new action in the
  chat" (implemented in onChatRevertRequested via logAction(revertedWorkspace());
  still needs a dedicated check/test). Sections 7, 8, and 9 also have remaining
  unchecked items.

---

## Section 6 — Reverting logs a new action in the chat

**What changed**
- Backed Section 6's final acceptance criterion "Reverting logs a new action in
  the chat." No production code changed: `MainWindow::onChatRevertRequested`
  (`src/MainWindow.cpp:1089`) already finishes a revert by calling
  `logAction(ActionLogMessage::revertedWorkspace())`, which appends a fresh
  RevertedWorkspace action (carrying a snapshot of the restored workspace) to the
  chat timeline via `ChatPanel::addActionLog`.
- Added test `revertLogsANewActionInTheChat()` to the ChatPanel fixture in
  `tests/test_main.cpp`. It builds a small timeline, replays the post-revert
  logAction chain (`addActionLog(revertedWorkspace(), snapshot)`), and asserts a
  new entry is appended at the end of the timeline, renders the "Reverted
  workspace" label, and carries its own snapshot. The QMessageBox confirmation in
  onChatRevertRequested is GUI-bound, so the test pins the final logging step at a
  testable level on a real ChatPanel.
- Checked off the criterion in PRD.md (Section 6 Acceptance Criteria). All of
  Section 6's acceptance criteria and implementation tasks are now complete.

**Tests/checks run**
- Built and ran the full suite via `mingw32-make test` (Qt 6.11.1 + MinGW 13.1.0,
  both kit `bin` dirs on PATH): build succeeded, `1/1 Test #1: uml_tests ...
  Passed`, 100% passed (3.42s).

**What remains**
- Section 6 is fully complete. Remaining unchecked items live in Sections 7
  (structured AI responses: JSON parse/validate, replace_file/create_file apply,
  failed-op reporting, snapshots around AI changes), 8 (snapshot creation timing,
  select-and-revert, revert logging/no-corruption), and 9 (per-element natural
  language UML descriptions).

---

## Section 7 — The app has a system prompt for structured AI responses

**What changed**
- Wired the structured-response system prompt into the live chat request.
  Previously `StructuredAiPrompt::systemPrompt()` existed and was unit-tested,
  but `MainWindow::onChatMessageSubmitted` built its `AiRequest` without setting
  `systemPrompt`, so the provider was never actually instructed to reply with the
  `{message, operations, warnings, summary}` JSON the parser/applier downstream
  expect. Now `request.systemPrompt = StructuredAiPrompt::systemPrompt();` is set
  before sending (`src/MainWindow.cpp`), and added the `#include
  "ai/StructuredAiPrompt.h"`. Updated the surrounding comment that had claimed the
  prompt was a "later task."
- Checked off the Section 7 acceptance criterion "The app has a system prompt for
  structured AI responses" in PRD.md.

**Tests/checks run**
- The prompt content is already covered by `TestStructuredAiPrompt`
  (deterministic/non-empty, JSON-only + schema fields, key rules). The wiring
  itself lives inside a GUI slot that calls a real network client, so it is
  verified by inspection rather than a new unit test.
- Built and ran the full suite via `mingw32-make test` (Qt 6.11.1 + MinGW 13.1.0,
  both kit `bin` dirs on PATH): build succeeded, `1/1 Test #1: uml_tests ...
  Passed`, 100% passed (4.11s).

**What remains (Section 7)**
- Unchecked acceptance criteria: AI responses are requested as structured JSON;
  validate AI JSON before applying; invalid JSON shown as error without crashing;
  apply `replace_file`/`create_file`; failed operations reported clearly;
  snapshots created before/after AI changes. Sections 8 and 9 also have remaining
  unchecked items.

---

## Section 7 — AI responses are requested as structured JSON

**What changed**
- Requested a structured JSON reply at the transport level (PRD Section 7: "AI
  responses are requested as structured JSON"), in addition to the system prompt's
  instruction wired previously. Providers with a native JSON mode now use it:
  - `OpenAiClient::buildRequestBody` adds `"response_format": {"type":
    "json_object"}` (OpenAI JSON mode) (`src/ai/OpenAiClient.cpp`).
  - `OllamaAiClient::buildRequestBody` adds `"format": "json"` (Ollama JSON mode)
    (`src/ai/OllamaAiClient.cpp`).
  - Claude has no request-level JSON flag, so it continues to rely on the
    structured-response system prompt (unchanged).
- These constrain the model's reply to valid JSON, giving the downstream
  `StructuredAiResponseParser` well-formed input to validate.
- Updated the header docs (`OpenAiClient.h`, `OllamaAiClient.h`) — wire-format
  comment and `buildRequestBody` docs now list the new field.
- Checked off the Section 7 acceptance criterion "AI responses are requested as
  structured JSON" in PRD.md.

**Tests/checks run**
- Extended the existing `buildRequestBodyShape()` tests in `TestOpenAiClient` and
  `TestOllamaAiClient` (`tests/test_main.cpp`) to assert the new fields are present
  with the expected values.
- Built and ran the full suite via `mingw32-make test` (Qt 6.11.1 + MinGW 13.1.0,
  both kit `bin` dirs on PATH): build succeeded, `1/1 Test #1: uml_tests ...
  Passed`, 100% passed (3.50s).

**What remains (Section 7)**
- Unchecked acceptance criteria: validate AI JSON before applying; invalid JSON
  shown as error without crashing; apply `replace_file`/`create_file`; failed
  operations reported clearly; snapshots created before/after AI changes. Sections
  8 and 9 also have remaining unchecked items.

## 2026-06-18 — Verify AI JSON is validated before applying changes (PRD Section 7)

**What changed:** Checked off the Section 7 acceptance criterion "The app validates AI JSON before applying changes." No code change was required — the behavior was already implemented. `MainWindow::onChatSendRequested` (src/MainWindow.cpp:995-1024) calls `StructuredAiResponseParser::parse()` first and only calls `AiOperationApplier::apply()` when parsing/validation succeeds; an invalid response is surfaced as a system chat message and no operations run. Validation (structure, supported operation types, required `path`/`content` fields) is exercised by the `TestStructuredAiResponseParser` fixture in tests/test_main.cpp.

**Tests/checks run:** `mingw32-make test` — full build succeeded; ctest suite `uml_tests` passed (100%, 0 failures, 3.04s).

**What remains:** Several Section 7/8/9 acceptance criteria checkboxes still lag behind the implemented-and-tested code (e.g. apply replace_file/create_file, failed-operation reporting, snapshot-before/after-AI-change, Section 8 snapshot/revert criteria, Section 9 natural-language criteria, and the duplicated Section 10 "Suggested Implementation Order" list). These should be verified and checked off one at a time.

## 2026-06-18 — Verify invalid JSON is shown as an error without crashing (PRD Section 7)

**What changed:** Checked off the Section 7 acceptance criterion "Invalid JSON is shown as an error without crashing." No code change was required — the behavior is already implemented and tested. `MainWindow::onChatSendRequested` (src/MainWindow.cpp:997-1002) calls `StructuredAiResponseParser::parse()`; on failure it adds a system chat message ("AI returned an invalid response: " + reason) and returns early, so nothing is applied and the app does not crash or dump raw JSON. The parser's rejection of malformed/non-object/unsupported input is exercised by `TestStructuredAiResponseParser::rejectsInvalidJsonGracefully` and related cases (tests/test_main.cpp:3301+), and `invalidJsonIsRejectedAndNothingApplied` (tests/test_main.cpp:3758) confirms no operations run on a parse failure.

**Tests/checks run:** `mingw32-make test` (Qt 6.11.1 + MinGW 13.1.0 on PATH) — full build succeeded; ctest suite `uml_tests` passed (100%, 0 failures, 3.32s).

**What remains:** Section 7 still has unchecked acceptance criteria (apply replace_file/create_file operations, failed operations reported clearly, snapshots before/after AI changes) plus the matching implementation-order items; Sections 8 and 9 also have remaining unchecked criteria. These appear largely implemented and should be verified/checked off one at a time.

## 2026-06-18 — Verify the app can apply create_file operations (PRD Section 7)

**What changed:** Checked off the Section 7 acceptance criterion "The app can apply `create_file` operations." No code change was required — the behavior is already implemented in `AiOperationApplier::applyOne` (src/ai/AiOperationApplier.cpp:251-290): `create_file` resolves a safe relative path, refuses to overwrite an existing file or target a directory, creates any missing parent directories inside the workspace, then writes `op.content` (UTF-8) to a brand-new file (`QIODevice::NewOnly`). It is exercised by `TestAiOperationApplier::createFileWritesNewFile`, `createFileMakesMissingParentDirectories`, and `createFileFailsWhenTargetExists` (tests/test_main.cpp:3453-3497).

**Tests/checks run:** `mingw32-make test` (Qt 6.11.1 + MinGW 13.1.0 on PATH) — full build succeeded; ctest suite `uml_tests` passed (100%, 0 failures, 3.55s).

**What remains (Section 7):** "Failed operations are reported clearly" and "Workspace snapshots are created before or after AI changes" are still unchecked (both appear largely implemented and should be verified/checked off one at a time). Sections 8 and 9 also have remaining unchecked criteria.

## 2026-06-18 — Verify failed operations are reported clearly (PRD Section 7)

**What changed:** Checked off the Section 7 acceptance criterion "Failed operations are reported clearly." No code change was required — the behavior is already implemented and tested. `AiOperationApplier::apply` collects one `OperationOutcome` per operation, each carrying a non-empty `message` (a clear failure reason when not applied), and a failed operation never stops the rest (src/ai/AiOperationApplier.{h,cpp}). `MainWindow::onChatSendRequested` (src/MainWindow.cpp:1036-1048) iterates the report and, for each non-applied outcome, surfaces a system chat message of the form "Operation failed (<type> <path>): <reason>" so failures are visible rather than silently dropped. Coverage: `TestAiOperationApplier::applyCollectsOneOutcomePerOperation` asserts one outcome per op, correct applied/failed counts, and that every outcome's `message` is non-empty; numerous per-type failure tests (e.g. replaceFileFailsWhenTargetMissing, createFileFailsWhenTargetExists, deleteFileFailsWhenTargetMissing, patchFileFailsOnContextMismatchAndLeavesFileIntact) confirm clear failure reasons.

**Tests/checks run:** `mingw32-make test` (Qt 6.11.1 + MinGW 13.1.0 on PATH) — full build succeeded; ctest suite `uml_tests` passed (100%, 0 failures, 3.79s).

**What remains (Section 7):** Only "Workspace snapshots are created before or after AI changes so the user can revert" is still unchecked. Sections 8 and 9 also have remaining unchecked acceptance criteria. These appear largely implemented and should be verified/checked off one at a time.

## 2026-06-18 — Verify workspace snapshots are created before/after AI changes (PRD Section 7)

**What changed:** Checked off the final Section 7 acceptance criterion "Workspace snapshots are created before or after AI changes so the user can revert." No code change was required — the behavior is already implemented in `MainWindow::onChatMessageSubmitted` (src/MainWindow.cpp): a pre-change snapshot is captured with the echoed user message (`addChatMessage(ChatMessage::user(text), captureWorkspaceSnapshot())`, :956), and a post-apply snapshot is captured with the AI reply after `AiOperationApplier::apply()` runs (:1028-1029); each successfully-applied operation additionally logs an "Applied AI diff" action that captures its own post-apply snapshot via `logAction` (:1041). The snapshot store/retrieve plumbing is covered by `TestChatPanel::snapshotsAreStoredPerEntryAndClearWithMessages` and the `TestWorkspaceSnapshot` round-trip/capture tests; the GUI slot itself (which calls a real network client) is verified by inspection, consistent with prior Section 7 wiring criteria.

**Tests/checks run:** `mingw32-make test` (Qt 6.11.1 + MinGW 13.1.0 with both kit `bin` dirs on PATH) — full build succeeded; ctest suite `uml_tests` passed (100%, 0 failures, 2.93s).

**What remains:** Section 7 is now fully checked off. Section 8 still has unchecked acceptance criteria (snapshot-after-each-user-message/AI-response/user-action, select-and-revert-to-state, reverting logs a new chat action, reverting does not corrupt saved files) and Section 9 has unchecked natural-language description criteria — though most appear largely implemented and should be verified/checked off one at a time.

## 2026-06-18 — Verify a snapshot is created after each user chat message (PRD Section 8)

**What changed:** Checked off the Section 8 acceptance criterion "A snapshot is created after each user chat message." No code change was required — the behavior is already implemented. `MainWindow::onChatMessageSubmitted` (src/MainWindow.cpp:956) echoes the user's message into the chat timeline with a freshly captured workspace snapshot: `m_chatPanel->addChatMessage(ChatMessage::user(text), captureWorkspaceSnapshot())`. The pure capture logic (`MainWindow::captureWorkspaceState`) is covered by `TestWorkspaceSnapshot::captureFromLiveDocumentsMirrorsCanvases`, and `TestChatPanel::snapshotsAreStoredPerEntryAndClearWithMessages` (tests/test_main.cpp:4440) confirms a chat message stores and retrieves a per-entry snapshot.

**Tests/checks run:** `mingw32-make test` (Qt 6.11.1 + MinGW 13.1.0 with both kit `bin` dirs on PATH) — full build succeeded; ctest suite `uml_tests` passed (100%, 0 failures, 3.20s).

**What remains (Section 8):** Unchecked acceptance criteria: snapshot created after each AI response is applied; snapshot after logged user actions where appropriate; user can select a chat message and revert to the state immediately after it; reverting logs a new chat action; reverting does not corrupt saved files. Section 9 also has remaining natural-language description criteria. Most appear largely implemented and should be verified/checked off one at a time.

## 2026-06-18 — Verify a snapshot is created after each AI response is applied (PRD Section 8)

**What changed:** Checked off the Section 8 acceptance criterion "A snapshot is created after each AI response is applied." No code change was required — the behavior is already implemented in `MainWindow::onChatMessageSubmitted` (src/MainWindow.cpp:1022-1029): proposed file/workspace operations are applied first (`AiOperationApplier::apply(structured, designsDirectory())`), then the AI reply is added to the timeline carrying a freshly captured post-apply snapshot (`m_chatPanel->addChatMessage(ChatMessage::ai(display), captureWorkspaceSnapshot())`). Applying before snapshotting means the stored snapshot reflects the workspace state *after* the response was applied, so reverting to that entry returns to the post-apply state. Each successfully-applied operation additionally logs an "Applied AI diff" action that captures its own post-apply snapshot via `logAction`. The snapshot store/retrieve plumbing is covered by `TestChatPanel::snapshotsAreStoredPerEntryAndClearWithMessages` and the `TestWorkspaceSnapshot` capture/round-trip tests; the GUI slot itself (which calls a real network client) is verified by inspection, consistent with prior Section 7/8 wiring criteria.

**Tests/checks run:** `mingw32-make test` (Qt 6.11.1 + MinGW 13.1.0 with both kit `bin` dirs on PATH) — full build succeeded; ctest suite `uml_tests` passed (100%, 0 failures, 3.55s).

**What remains (Section 8):** Unchecked acceptance criteria: snapshot after logged user actions where appropriate; user can select a chat message and revert to the state immediately after it; reverting logs a new chat action; reverting does not corrupt saved files. Section 9 also has remaining natural-language description criteria. Most appear largely implemented and should be verified/checked off one at a time.

## 2026-06-18 — Verify a snapshot is created after logged user actions (PRD Section 8)

**What changed:** Checked off the Section 8 acceptance criterion "A snapshot is created after logged user actions where appropriate." The behavior is already implemented: `MainWindow::logAction` (src/MainWindow.cpp:942-948) appends every logged action to the chat timeline via `m_chatPanel->addActionLog(action, captureWorkspaceSnapshot())`, so each logged action (created/saved document, added element, selected/deselected technology, applied AI diff, reverted workspace) stores its own post-action workspace snapshot. The only code change was a header-doc fix in `MainWindow.h`: the `logAction` comment now documents the snapshot side effect (per the header-documentation rule), where previously it only mentioned the Section 6 timeline append. Coverage: `TestChatPanel::snapshotsAreStoredPerEntryAndClearWithMessages` (tests/test_main.cpp:4440) confirms `addActionLog(action, snapshot)` stores and retrieves a per-entry snapshot via `snapshotAt()`.

**Tests/checks run:** `mingw32-make test` (Qt 6.11.1 + MinGW 13.1.0, both kit `bin` dirs added to PATH) — full build succeeded; ctest suite `uml_tests` passed (100%, 0 failures, 3.45s).

**What remains (Section 8):** Unchecked acceptance criteria: user can select a chat message and revert to the state immediately after it; reverting logs a new chat action; reverting does not corrupt saved files. Section 9 also has remaining natural-language description criteria. Most appear largely implemented and should be verified/checked off one at a time.

## 2026-06-18 — Verify the user can select a chat message and revert to its state (PRD Section 8)

**What changed:** Checked off the Section 8 acceptance criterion "The user can select a chat message and revert to the state immediately after that message." No code change was required — the full select→revert chain is already implemented. In `ChatPanel`, single-clicking an entry calls `setSelectedIndex()` (emits `selectionChanged`), and the user reverts to it via `revertSelected()` (a no-op when nothing is selected) which forwards to `requestRevert(selectedIndex())` and emits `revertRequested(index)` (src/widgets/ChatPanel.cpp). `MainWindow` connects `revertRequested` to `onChatRevertRequested` (src/MainWindow.cpp:400), which reads the selected entry's snapshot via `snapshotAt(index)`, confirms with the user, and calls `restoreWorkspaceState()` to rebuild every document tab from the `WorkspaceSnapshot` JSON (src/MainWindow.cpp:1051-1094). Coverage: `TestChatPanel::revertSelectedRevertsTheSelectedEntry` (tests/test_main.cpp:4539) asserts select-then-revert targets the selected entry and that the targeted snapshot is the one MainWindow would restore; `requestRevertEmitsForValidIndexOnly` validates index bounds; and `revertUpdatesCanvasAndDocumentState` (tests/test_main.cpp:2810) confirms restoring a snapshot rebuilds the canvas/document state.

**Tests/checks run:** `mingw32-make test` (Qt 6.11.1 + MinGW 13.1.0 with both kit `bin` dirs on PATH) — full build succeeded; ctest suite `uml_tests` passed (100%, 0 failures, 3.60s).

**What remains (Section 8):** Unchecked acceptance criteria: reverting logs a new chat action; reverting does not corrupt saved files. Section 9 also has remaining natural-language description criteria. Both appear largely implemented and should be verified/checked off one at a time.

## 2026-06-18 — Verify reverting logs a new chat action (PRD Section 8)

**What changed:** Checked off the Section 8 acceptance criterion "Reverting logs a new chat action." No code change was required — the behavior is already implemented and tested. `MainWindow::onChatRevertRequested` (src/MainWindow.cpp:1093) finishes a confirmed revert with `logAction(ActionLogMessage::revertedWorkspace())`, which appends a fresh `RevertedWorkspace` entry (carrying a snapshot of the now-restored workspace) to the chat timeline. Coverage: `TestChatPanel::revertLogsANewActionInTheChat` (tests/test_main.cpp:4574) replays that final logAction step on a real `ChatPanel`, asserting the timeline grows by one entry, the new entry renders the "Reverted workspace" label, and it carries its own snapshot; `ActionLogMessage::revertedWorkspace().typeLabel()` is also pinned (tests/test_main.cpp:4823).

**Tests/checks run:** `mingw32-make test` (Qt 6.11.1 + MinGW 13.1.0 with both kit `bin` dirs on PATH) — full build succeeded; ctest suite `uml_tests` passed (100%, 0 failures, 3.60s).

**What remains (Section 8):** One unchecked acceptance criterion: "Reverting does not corrupt saved files." Section 9 also has remaining natural-language description criteria. Both appear largely implemented and should be verified/checked off one at a time.

## 2026-06-18 — Verify reverting does not corrupt saved files (PRD Section 8)

**What changed:** Checked off the final Section 8 acceptance criterion "Reverting does not corrupt saved files." No production code change was required — the revert path performs no file I/O. `MainWindow::onChatRevertRequested` is user-confirmed and explicitly warns that on-disk files created/replaced/deleted by AI operations are left unchanged (src/MainWindow.cpp:1078-1087); the actual restore, `MainWindow::restoreWorkspaceState` (src/MainWindow.cpp:877-940), only rebuilds in-memory diagram tabs by deserializing snapshot content onto fresh canvases and calling `setFilePath`/`setModified` — it never writes to disk. Added a regression test `TestWorkspaceSnapshot::revertDoesNotCorruptSavedFiles` (tests/test_main.cpp) that writes a serialized two-class diagram to a real `.uml` file on disk, captures an earlier leaner snapshot, restores the snapshot onto the live canvas (rolling the in-memory state back to one class) and re-applies the file path as the revert does, then asserts the on-disk file is byte-for-byte identical to what was saved.

**Tests/checks run:** `mingw32-make test` (Qt 6.11.1 + MinGW 13.1.0, both kit `bin` dirs added to PATH) — full build succeeded; ctest suite `uml_tests` passed (100%, 0 failures, 3.44s).

**What remains:** Section 8 is now fully checked off. Section 9 still has unchecked natural-language description acceptance criteria (class names, fields, methods, return types, arguments, inheritance, associations, tech stack summaries, deterministic prompts) — most appear largely implemented and should be verified/checked off one at a time. The Section 10 "Suggested Implementation Order" checklists also contain stale unchecked items that duplicate already-completed work.

## 2026-06-18 — Verify class names are described in natural language (PRD Section 9)

**What changed:** Checked off the Section 9 acceptance criterion "Class names are described in natural language." No code change was required — the behavior is already implemented and tested. `PromptGenerator::classToNaturalLanguage` (src/prompt/PromptGenerator.cpp, documented in PromptGenerator.h:142) renders a single class as a deterministic English sentence: "There is a class named Dog.", "There is an abstract class named Animal.", "There is an unnamed class." for an empty name, and appends " It is described as: <comment>." when a comment is present. The whole-document `naturalLanguage()` generator composes this per class. Coverage: `TestPromptGenerator::classToNaturalLanguageDescribesNamedClass`/`MarksAbstract`/`AppendsComment`/`HandlesEmptyName`/`ReturnsEmptyForNull` (tests/test_main.cpp:4907-4937) pin the per-class sentences, and the whole-document tests at tests/test_main.cpp:5262/5267 confirm class names appear in natural-language form in the composed output.

**Tests/checks run:** `mingw32-make test` (Qt 6.11.1 + MinGW 13.1.0 with both kit `bin` dirs on PATH) — full build succeeded; ctest suite `uml_tests` passed (100%, 0 failures, 2.85s).

**What remains (Section 9):** Unchecked acceptance criteria: fields/attributes, methods, return types, method arguments, inheritance, associations, tech-stack summaries, and deterministic prompts — all appear largely implemented (per-element generators exist with tests) and should be verified/checked off one at a time. The Section 10 "Suggested Implementation Order" checklists also contain stale unchecked items duplicating already-completed work.

## Verify fields/attributes are described in natural language (PRD Section 9)

- **What changed:** Ticked the Section 9 acceptance criterion "Fields/attributes
  are described in natural language." No code change was needed —
  `PromptGenerator::fieldToNaturalLanguage()` already renders a deterministic
  English sentence per field (e.g. "The Dog class has a field named name with
  type string."), spelling out visibility, omitting a missing type, appending
  comments, handling an empty class name, and returning empty for a nameless field.
- **Tests/checks run:** `mingw32-make test` — full suite built and passed
  (1/1 ctest, 0 failures). The behaviour is covered by the existing
  TestPromptGenerator cases `fieldToNaturalLanguageDescribesTypedField`,
  `...SpellsOutVisibility`, `...OmitsMissingType`, `...AppendsComment`,
  `...HandlesEmptyClassName`, and `...ReturnsEmptyForNamelessField`.
- **What remains:** Remaining Section 9 acceptance criteria — methods, return
  types, method arguments, inheritance, associations, tech stack summaries, and
  deterministic-prompt verification (their generators and tests already exist and
  await the same verify-and-tick pass).

## Verify method return types are described in natural language (PRD Section 9)

**What changed:** No code change was required. `PromptGenerator::returnTypeToNaturalLanguage(const ClassMethod&)` (src/prompt/PromptGenerator.cpp:447) already renders a deterministic English sentence for a method's return type:
- `"The bark method returns void."` for a void return
- `"The area method returns int."` for a typed return
- `"The bark method has no declared return type."` when no return type is set
- empty string for a nameless method
It is composed into the whole-document natural-language prompt by `naturalLanguage()`. Verified the acceptance criterion (PRD line 868) is satisfied and checked it off.

**Tests/checks run:** `mingw32-make test` (full ctest suite) — 100% passed, 0 failed (3.18s). Existing coverage: `returnTypeToNaturalLanguageDescribesVoid`, `returnTypeToNaturalLanguageDescribesTypedReturn`, `returnTypeToNaturalLanguageReportsNoReturnType`, `returnTypeToNaturalLanguageReturnsEmptyForNamelessMethod` (tests/test_main.cpp:5080+), plus the end-to-end assertion `out.contains("The bark method returns void.")` (line 5266).

**What remains:** PRD Section 9 acceptance still unchecked: method arguments, inheritance relationships, associations, tech stack natural-language summary, and deterministic-prompt testing (lines 869-873). Their generators are already implemented; these are verification items.

## Verify associations are described in natural language (PRD Section 9)

- **What changed:** Checked off the PRD Section 9 acceptance criterion
  "Associations are described in natural language where possible." The
  `PromptGenerator::associationToNaturalLanguage` implementation (covering
  Association, Aggregation, Composition, and Dependency, with optional label and
  empty-name handling) and its full set of unit tests already existed; this task
  verified them and marked the criterion complete.
- **Tests/checks run:** `mingw32-make test` — full suite built and passed
  (1/1 ctest project, 0 failures). Association-specific tests
  (`associationToNaturalLanguageDescribesAssociation`,
  `...DescribesAggregation`, `...DescribesComposition`, `...DescribesDependency`,
  `...AppendsLabel`, `...HandlesEmptyNames`,
  `...ReturnsEmptyForNonAssociationType`) all pass.
- **What remains:** Section 9 acceptance criteria still unchecked:
  "Tech stack diagrams can be summarized in natural language" and "Generated
  prompts remain deterministic enough to test." Plus Section 10 ordering
  checkboxes that lag behind already-completed work.

## Verify tech stack diagrams can be summarized in natural language (PRD Section 9)

**What changed:** Checked off the Section 9 acceptance criterion "Tech stack diagrams can be summarized in natural language." No code change was required — the behavior is already implemented and tested. `PromptGenerator::techStackToNaturalLanguage(const QList<QPair<QString,QString>>&)` (src/prompt/PromptGenerator.cpp:543) renders a deterministic English summary: "The tech stack diagram has no technologies selected." for an empty list, "The tech stack diagram includes React." for one, comma/"and"-joined lists for many, and `Name (labeled "label")` when a tech has a text label. `naturalLanguage()` (src/prompt/PromptGenerator.cpp:198) special-cases `DiagramType::TechStackDiagram`, collecting each `TechLogoComponent`'s name+label and producing the summary body.

**Tests/checks run:** Ran the full suite with the Qt 6.11.1 + MinGW 13.1.0 toolchain on PATH (`mingw32-make test`) — build succeeded; ctest `uml_tests` passed (100%, 0 failures, 3.88s). Coverage: `techStackToNaturalLanguageReportsNoTechnologies`, `...DescribesSingleTechnology`, `...AppendsLabel`, `...JoinsTwoTechnologies`, `...JoinsThreeTechnologies`, `...SkipsNamelessEntries` (tests/test_main.cpp:5183+).

**What remains (Section 9):** Only "Generated prompts remain deterministic enough to test." remains unchecked — the generators are pure/deterministic and already pinned by exact-match QCOMPARE tests, so this is a final verify-and-tick item. Section 10 "Suggested Implementation Order" also still has stale unchecked boxes duplicating completed work.

## Verify generated prompts remain deterministic enough to test (PRD Section 9)

**What changed:** Closed the final Section 9 acceptance criterion "Generated
prompts remain deterministic enough to test." Added a focused unit test
`naturalLanguageIsDeterministic` to `TestPromptGenerator` (tests/test_main.cpp)
that builds a class diagram (Dog with a field + method, Animal, and a
Generalization), generates the natural-language prompt, and asserts: (a) a second
call on the same canvas returns byte-identical output, and (b) a freshly rebuilt
identical canvas also returns the same output — proving stable element ordering
and no timestamps/randomness. Ticked PRD line 873.

**Tests/checks run:** `mingw32-make test` (MinGW 13.1.0 toolchain on PATH) — build
succeeded; ctest `uml_tests` passed (100%, 0 failed, 3.40s), including the new
determinism test.

**What remains (Section 9):** All Section 9 acceptance criteria and implementation
tasks are now checked. The Section 10 "Suggested Implementation Order" checklist
still has stale unchecked boxes that duplicate already-completed work in Sections
1–9; those are tracking artifacts, not new work.

## Phase 1: Numbered filename suggestions (verified complete)

- **What changed:** Checked off "Implement numbered filename suggestions" in
  PRD.md Section 10 / Phase 1. This was a tracking-only duplicate of work already
  completed under Section 1. Verified the feature is actually implemented:
  `DiagramSerializer::nextAvailableFileName(dirPath, desiredName)` (declared in
  `src/serialization/DiagramSerializer.h`, defined in the .cpp) appends 1, 2, 3…
  before the extension when the desired name already exists in the folder.
- **Tests/checks run:** `mingw32-make test` — full build succeeded and the suite
  passed (1/1 ctest, 0 failures). The dedicated test
  `TestSerializer::nextAvailableFileNameNumbersDuplicates()` covers the numbered
  fallback for both `.uml` and `.umlstyle` names.
- **What remains:** Remaining unchecked items in PRD Section 10 (Suggested
  Implementation Order) are bookkeeping duplicates of work already completed and
  tested under Sections 1–9 (e.g. Save-dialog skip, settings, tech stack toolbar,
  chat UI, structured JSON parsing, snapshots/revert). Each should be similarly
  verified against existing code/tests and checked off one at a time.

## Phase 1: Make normal Save skip the dialog for existing saved files (verified complete)

- **What changed:** Checked off "Make normal Save skip the dialog for existing
  saved files" in PRD.md Section 10 / Phase 1. Tracking-only duplicate of work
  already completed under Section 1. Verified the behavior in code:
  `MainWindow::saveDiagram()` (src/MainWindow.cpp:671) saves directly to
  `canvas->filePath()` with no dialog when a path already exists, and only falls
  back to `saveAsDiagram()` when there is no path or the path's folder is gone.
  `MainWindow::saveAsDiagram()` (src/MainWindow.cpp:700) always opens the dialog.
- **Tests/checks run:** `mingw32-make test` (Qt 6.11.1 + MinGW 13.1.0 on PATH) —
  full build succeeded, ctest `uml_tests` passed (100%, 0 failed, 4.67s). The
  serializer save test (tests/test_main.cpp:556-582) covers the no-dialog re-save
  to the same path (overwrite + clear modified flag) and the graceful failure on
  an inaccessible parent folder (returns false, keeps modified flag so MainWindow
  can fall back to Save As).
- **What remains:** Section 10 Phase 1 still has "Change style guide extension to
  `.umlstyle`" (already done under Section 2 — a verify-and-tick item). Phases 2,
  3, 5, 6, 7 also have stale unchecked boxes duplicating completed Section 1–9
  work, to be verified and ticked one at a time.

## Phase 1: Change style guide extension to `.umlstyle` (verified complete)

- **What changed:** Checked off "Change style guide extension to `.umlstyle`" in
  PRD.md Section 10 / Phase 1. Tracking-only duplicate of work already completed
  under Section 2. Verified in code that StyleGuide documents use the distinct
  `.umlstyle` extension while all other diagrams keep `.uml`:
  `DiagramSerializer::defaultFileName()` returns `style_guide.umlstyle` for
  `DiagramType::StyleGuide` (src/serialization/DiagramSerializer.cpp:113); the
  Save As filter uses `Style Guide (*.umlstyle)` for style guides and `*.uml`
  otherwise (src/MainWindow.cpp:721-723); the Open dialog accepts both
  (src/MainWindow.cpp:650-652).
- **Tests/checks run:** `mingw32-make test` (Qt 6.11.1 + MinGW 13.1.0, toolchain
  added to PATH) — full build succeeded, ctest `uml_tests` passed (100%, 0 failed,
  3.33s). Coverage: `normalUmlDocumentsKeepUmlExtension` and
  `styleGuideSavedWithUmlstyleExtensionRoundTrips` (tests/test_main.cpp:283-284,
  586-622) pin that only StyleGuide adopts `.umlstyle` and that a `.umlstyle` file
  saves/loads as a first-class document; the numbered-fallback test also covers
  `style_guide.umlstyle` -> `style_guide1.umlstyle` (tests/test_main.cpp:532-534).
- **What remains:** Phase 1 of Section 10 is now fully checked. Phases 2, 3, 5, 6,
  7 still have stale unchecked boxes that duplicate completed Section 1–9 work, to
  be verified and ticked one at a time.

---

## Phase 2 (Suggested Implementation Order): Add OS-specific settings path — verified & checked off

**What changed:** Ticked the "Add OS-specific settings path" checkbox in PRD.md
Section 10, Phase 2. No code change was needed — the work was already implemented
and tested under Section 4 (whose acceptance criteria and implementation tasks are
all complete); only the summary checklist in the implementation-order section was
out of date.

**Verification:**
- `src/Settings.h` / `src/Settings.cpp`: `Settings::filePath()` resolves the
  settings file via `QStandardPaths::AppConfigLocation` (keyed off the org/app
  names set in `main()`), returning `<app-config>/settings.json` with '/' separators
  and a bare `settings.json` fallback. `Settings::directoryPath()` returns its parent.
- `tests/test_main.cpp::filePathIsOsSpecificAndNamedSettingsJson` asserts the path
  is non-empty, ends in `/settings.json`, uses no backslashes, matches the
  AppConfigLocation root, and is not created merely by resolving it.

**Tests run:** `mingw32-make test` — build succeeded, full suite passed
(1/1 ctest target, all cases, 3.5s).

**What remains:** Other Phase 2 implementation-order checkboxes (settings schema,
load on startup, save on change, AI settings section) are likewise complete under
Section 4 but still unticked in the summary; plus the remaining summary checkboxes
in Phases 3, 5, 6, and 7. These are bookkeeping-only — the underlying feature
sections are already checked.

---

## Phase 2 (Suggested Implementation Order): Add settings schema — verified & checked off

**What changed:** Ticked the "Add settings schema" checkbox in PRD.md Section 10,
Phase 2. No code change needed — the settings schema was already implemented and
tested under Section 4 (all of whose tasks/criteria are complete); only the
implementation-order summary was out of date.

**Verification:**
- `src/Settings.h` / `src/Settings.cpp`: the in-memory model and JSON schema are
  fully defined — `AiSettings` (enabledProvider + claude/openai tokens + ollama
  baseUrl/model) and `PromptSettings` (mode), with the `AiProvider`/`PromptMode`
  string constants doubling as the on-disk values. `Settings::toJson()` emits the
  nested `{ "ai": {...}, "prompt": {...} }` document documented in the header, and
  `Settings::fromJson()` parses it leniently (missing/unknown fields fall back to
  defaults; invalid provider -> "none"; non-object root flagged via `error`).
- `tests/test_main.cpp::TestSettings`: `schemaIncludesAiSection` asserts the
  serialized JSON contains an `ai` object with `enabledProvider` defaulting to
  "none"; `defaultsRoundTripThroughJson` / `populatedRoundTripThroughJson` confirm
  a full toJson()->fromJson() round trip; the lenient-parsing cases
  (`missingSectionsFallBackToDefaults`, `invalidProviderFallsBackToNone`,
  `unparseableJson...`, `nonObjectRoot...`) pin the schema's defaulting rules.

**Tests run:** `mingw32-make test` (Qt 6.11.1 + MinGW 13.1.0 on PATH) — full build
succeeded, ctest `uml_tests` passed (100%, 0 failed, 3.36s).

**What remains:** Other Phase 2 implementation-order checkboxes (load on startup,
save on change, AI settings section) are likewise complete under Section 4 but
still unticked in the summary; plus the remaining summary checkboxes in Phases 3,
5, 6, and 7. These are bookkeeping-only — the underlying feature sections are
already checked.

---

## 2026-06-18 — Verify and check off "Load settings on startup" (PRD Phase 2)

**What changed:** Verified the "Load settings on startup" task is already implemented; checked it off in PRD.md Phase 2. No source changes needed.

**Verification:**
- `Settings::load()` and `Settings::loadOrCreateDefaults()` are implemented in `src/Settings.cpp` (declared/documented in `src/Settings.h`). They resolve the OS-specific path via `Settings::filePath()` (Qt `QStandardPaths::AppConfigLocation`), handle missing files (return defaults, no error), unreadable files, and corrupt/non-object JSON (self-heal: rename to `.corrupt`, rewrite defaults).
- Settings are loaded at app startup in `MainWindow` construction: `MainWindow.cpp:127` calls `Settings::loadOrCreateDefaults()` to apply the persisted prompt mode. Additional reads at lines 823, 829, 961.
- Existing tests in `tests/test_main.cpp` cover load behavior: `loadMissingFileReturnsDefaultsWithoutError`, `loadReadsAndParsesAnExistingFile`, `loadCorruptFileReturnsDefaultsWithError`, `loadOrCreateDefaultsWritesDefaultsWhenMissing`, `loadOrCreateDefaultsRecoversFromCorruptFile`, `loadOrCreateDefaultsRecoversFromNonObjectRootFile`, `loadOrCreateDefaultsDoesNotClobberExistingFile`.

**Checks run:** `mingw32-make test` — build succeeded, all tests passed (1/1 ctest target, 0 failures, ~3.2s).

**What remains (PRD Phase 2):** "Save settings on change" and "Add AI settings section".

---

## 2026-06-18 — Verify and check off "Save settings on change" (PRD Phase 2)

**What changed:** Verified the "Save settings on change" task is already implemented; checked it off in PRD.md Section 10, Phase 2. No source changes needed.

**Verification:**
- `Settings::save()` (declared/documented in `src/Settings.h`, implemented in
  `src/Settings.cpp`) persists the in-memory model to the OS-specific
  `settings.json`, creating the parent folder and writing atomically; returns
  false with an `error` message (never containing tokens) on failure.
- The settings UI saves on change: `SettingsDialog::onAccept()`
  (`src/widgets/SettingsDialog.cpp:124`) collects `currentSettings()` and calls
  `Settings::save()`; on success it stores the model and accepts, on failure it
  warns and keeps the dialog open so edits are not lost.
- `MainWindow::showSettingsDialog()` (`src/MainWindow.cpp:820`) wires this up:
  loads (or creates) the current settings, opens the dialog (which persists on
  OK), then re-applies the prompt mode without a restart.

**Tests run:** `mingw32-make test` (Qt 6.11.1 + MinGW 13.1.0 on PATH) — build
succeeded, ctest `uml_tests` passed (100%, 0 failed, 2.65s). Coverage includes
`TestSettings::saveWritesFileCreatingMissingFoldersAndRoundTrips`,
`saveOverwritesExistingFile`, `saveToInaccessiblePathReturnsFalseWithError`, and
`TestSettingsDialog` cases that change fields, save, and reload from disk
(explicitly "Backs Section 4's 'the app saves settings when changed'").

**What remains (PRD Phase 2):** "Add AI settings section".

---

## 2026-06-18 — Verify and check off "Add AI settings section" (PRD Phase 2)

**What changed:** Verified the "Add AI settings section" task is already
implemented; checked it off in PRD.md Section 10, Phase 2. No source changes
needed — this was the last unchecked Phase 2 summary box and is fully covered by
Section 4 (all of whose tasks/criteria are complete).

**Verification:**
- `src/widgets/SettingsDialog.{h,cpp}` provides the AI-configuration form: an
  enabled-provider drop-down with the four valid providers (None / Claude /
  OpenAI / Ollama, backed by `AiProvider::*`), a Claude API-token field, an
  OpenAI/ChatGPT token field, and Ollama base-URL and model fields. Token fields
  use `QLineEdit::Password` echo (masked) with a "Show tokens" toggle.
  `setSettings()`/`currentSettings()` are the pure model<->widget mapping.
- The dialog is wired into the app via `MainWindow::showSettingsDialog()`
  (`src/MainWindow.cpp:820`), which loads current settings, opens the dialog
  (persists on OK via `Settings::save()`), and re-applies the prompt mode.
- Tests: `tests/test_main.cpp::TestSettingsDialog` (line ~2894) exercises the AI
  section — provider population/selection round-trips, token fields, Ollama
  URL/model, masking, and save-then-reload from disk.

**Tests run:** `mingw32-make test` (Qt 6.11.1 + MinGW 13.1.0 on PATH) — full
build succeeded, ctest `uml_tests` passed (100%, 0 failed, 3.58s).

**What remains:** Phase 2 is now fully checked. Remaining unchecked summary boxes
live in Phases 3 (tech stack diagram type/manifest/logos/toolbar/checkboxes), 5
(chat panel/messages/action logging), 6 (parse JSON / apply ops / log changes),
and 7 (snapshots and revert). These are bookkeeping boxes that duplicate work
under feature Sections 3, 6, 7, 8 — to be verified and ticked one at a time.

---

## 2026-06-18 — Verify and check off "Add tech stack diagram document type" (PRD Phase 3)

**What changed:** Verified the "Add tech stack diagram document type" task is
already implemented; checked it off in PRD.md Section 10, Phase 3. No source
changes needed — fully covered by Section 3 (all of whose tasks/criteria are
complete).

**Verification:**
- `DiagramType::TechStackDiagram` is declared in `src/DiagramType.h:36`
  (appended after StyleGuide so the persisted raw-int order is preserved) with a
  header comment noting it is a tech-stack board, not a UML diagram, and has no
  connections/edges. Its board element `ComponentType::TechLogo`
  (`src/DiagramType.h:85`) is likewise declared.
- The type is wired throughout: a dedicated `TechStackCanvas`
  (`src/TechStackCanvas.{h,cpp}`), `DiagramSerializer::defaultFileName()` /
  `diagramTypeOf()` support (`src/serialization/DiagramSerializer.cpp`), the
  grouped palette (`ComponentPalette::setDiagramType`), and prompt generation
  (`PromptGenerator`).
- Tests in `tests/test_main.cpp` exercise it: default filename
  `tech_stack_diagram.uml` (line 499), save/detect/reopen round trip
  (lines 648-681), palette grouping (1033/1079), and natural-language
  summarization (5273).

**Tests run:** `mingw32-make test` (Qt 6.11.1 + MinGW 13.1.0 on PATH) — full
build succeeded, ctest `uml_tests` passed (100%, 0 failed, 3.10s).

**What remains (PRD Phase 3):** "Add technology manifest", "Add logo assets",
"Add grouped left toolbar", "Add checkbox selection" — all bookkeeping boxes
duplicating completed work under Section 3, to be verified and ticked one at a
time. Plus remaining summary boxes in Phases 5, 6, 7.

---

## 2026-06-18 — Verify and check off "Add technology manifest" (PRD Phase 3)

**What changed:** Verified the "Add technology manifest" task is already
implemented; checked it off in PRD.md Section 10, Phase 3. No source changes
needed — fully covered by Section 3 (whose "Add a technology manifest format"
implementation task and "A technology manifest maps categories, names, IDs, and
logo paths" acceptance criterion are complete).

**Verification:**
- Canonical manifest ships at `assets/tech_manifest.json` — 107 technologies
  across 13 categories, each entry mapping `id` (lowercase snake_case), `name`,
  `category`, and repo-relative `logo` path.
- `src/TechManifest.{h,cpp}` is the parser/lookup type. The header fully
  documents the JSON format and field rules. API: `fromJson`, `fromFile`,
  `shippedManifestPath`/`loadShipped`/`shippedAssetPrefix`, plus `entries`,
  `categories` (first-seen order), `entriesInCategory`, `entryById`. Parsing is
  lenient about unknown fields but strict about required ones (skips
  invalid/duplicate-id entries, records them in the error string); malformed
  top-level docs yield an empty manifest with a non-empty error.
- Tests: `tests/test_main.cpp::TestTechManifest` (line ~1880) — parses
  entries/categories/lookup, skips invalid entries while loading the rest,
  rejects malformed documents, and validates the shipped
  `assets/tech_manifest.json` parses and its logo assets exist.

**Tests run:** `mingw32-make test` (Qt 6.11.1 + MinGW 13.1.0 on PATH) — full
build succeeded, ctest `uml_tests` passed (100%, 0 failed, 3.34s).

**What remains (PRD Phase 3):** "Add logo assets", "Add grouped left toolbar",
"Add checkbox selection" — bookkeeping boxes duplicating completed work under
Section 3, to be verified and ticked one at a time. Plus remaining summary boxes
in Phases 5, 6, 7.

---

## 2026-06-18 — Verify and check off "Add logo assets" (PRD Phase 3)

**What changed:** Verified the "Add logo assets" task is already implemented;
checked it off in PRD.md Section 10, Phase 3. No source changes needed — fully
covered by Section 3 (whose "Add a local tech logo asset directory" and "Add an
initial set of technology logos" implementation tasks, and the "Logo assets are
stored locally" acceptance criterion, are complete).

**Verification:**
- `assets/tech_logos/` holds 105 local SVG logos plus a README. Filenames are
  lowercase snake_case (e.g. `aws_lambda.svg`, `aspnet_core.svg`, `cpp.svg`).
- The shipped `assets/tech_manifest.json` (107 technologies) references 105
  unique logo paths — two logos are shared by technologies appearing in more
  than one category (e.g. Kotlin, DynamoDB). Checked every `logo` path in the
  manifest resolves to an existing file on disk: all present, none missing, no
  remote/hotlinked URLs.
- Tests: `tests/test_main.cpp::TestTechManifest` validates the shipped manifest
  parses and that each referenced logo asset exists on disk.

**Tests run:** `mingw32-make test` (Qt 6.11.1 + MinGW 13.1.0 on PATH) — full
build succeeded, ctest `uml_tests` passed (100%, 0 failed, 3.48s).

**What remains (PRD Phase 3):** "Add grouped left toolbar", "Add checkbox
selection" — bookkeeping boxes duplicating completed work under Section 3, to be
verified and ticked one at a time. Plus remaining summary boxes in Phases 5, 6, 7.

## Verify and check off checkbox selection (PRD Phase 3)

**What changed:** Verified the tech-stack "checkbox selection" feature is fully
implemented and checked off the lagging tracking item in PRD.md Phase 3 (Suggested
Implementation Order). The detailed Section 3 already had this complete; the
order-checklist box just lagged. No code change.

Verification: `ComponentPalette::updateTechStack()` (src/widgets/ComponentPalette.cpp)
builds one `QCheckBox` per technology grouped under bold category headers, restores
ticked state from `m_selectedTechIds`, and on `toggled` updates the set and emits
`technologyToggled(id, checked)`. MainWindow wires that signal to
`onTechnologyToggled` (src/MainWindow.cpp:389) to add/remove logos on the canvas.
`setSelectedTechnologies()` syncs check state without re-emitting (used by revert).
Behavior is covered by `TestComponentPalette` (tests/test_main.cpp ~1052–1110),
including ticking/unticking emission and the no-emit sync path.

**Tests/checks run:** `mingw32-make test` — build succeeded (ninja no-op, already
built), full ctest suite passed (1/1, uml_tests, 3.6s).

**What remains:** Other Suggested-Implementation-Order tracking boxes still
unchecked (Phase 5 chat-UI items, Phase 6 structured-AI items, Phase 7
snapshots/revert), though their detailed feature sections are already marked
complete — these are tracking-checklist catch-ups to verify and tick off next.

---

## 2026-06-18 — Verify and check off "Add minimisable bottom chat panel" (PRD Phase 5)

**What changed:** Verified the minimisable bottom chat panel is fully
implemented; checked off the lagging tracking box in PRD.md Section 10, Phase 5.
No source changes — the detailed Section 6 (whose criteria/tasks for the chat
panel and minimise/expand are complete) already covers this; the
implementation-order box just lagged.

**Verification:**
- `src/widgets/ChatPanel.{h,cpp}` is the panel: a header bar with title + a
  minimise/expand toggle button over a content area (scrollable message list +
  input box). `setMinimised()`/`toggleMinimised()` collapse to just the header
  strip and restore the content view, emitting `minimisedChanged()`;
  `isMinimised()` exposes state.
- It sits at the BOTTOM of the editor page: MainWindow creates it
  (`src/MainWindow.cpp:185`) and adds it to the editor page's vertical layout
  below the tabs/toolbar (`MainWindow.cpp:188`).
- Tests: `TestChatPanel` in `tests/test_main.cpp` (lines ~4383–4425) cover the
  default expanded state, `setMinimised(true/false)` hiding/showing content and
  emitting, the no-op same-state path, and `toggleMinimised()` flipping state.

**Tests/checks run:** `mingw32-make test` (Qt 6.11.1 + MinGW 13.1.0) — build
succeeded (ninja no-op), ctest `uml_tests` passed (1/1, 100%, 3.49s).

**What remains (PRD Phase 5):** "Add user messages", "Add AI messages",
"Add action logging" tracking boxes still unchecked, plus Phase 6
structured-AI and Phase 7 snapshot/revert tracking boxes — their detailed
feature sections are already complete; these are catch-up ticks to verify next.

---

## 2026-06-18 — Verify and check off "Add user messages" (PRD Phase 5)

**What changed:** Verified user messages are fully implemented in the chat; checked
off the lagging tracking box in PRD.md Section 10, Phase 5. No source changes — the
detailed Section 6 (whose user-message criteria/tasks are complete) already covers
this; the implementation-order box just lagged.

**Verification:**
- Model: `src/widgets/ChatMessage.h` provides `ChatMessage::user(text, ts)` with a
  "You" sender label and "HH:mm" formatted time.
- Rendering: `ChatPanel::addChatMessage()` (src/widgets/ChatPanel.h) appends a row
  showing the bold sender label + time and the wrapped, HTML-escaped body.
- Wiring: typing+submitting emits `ChatPanel::messageSubmitted(text)`, connected in
  MainWindow (src/MainWindow.cpp:399) to `onChatMessageSubmitted`, which appends the
  user's message via `addChatMessage(ChatMessage::user(text), ...)`
  (src/MainWindow.cpp:956).
- Tests: `TestChatPanel`/`TestChatMessage` (tests/test_main.cpp ~4378, ~4795) cover
  rendering a user message, the sender label "You", and the submit→messageSubmitted
  signal path.

**Tests/checks run:** `mingw32-make test` (Qt 6.11.1 + MinGW 13.1.0 on PATH) — build
succeeded, ctest `uml_tests` passed (1/1, 100%, 3.74s).

**What remains (PRD Phase 5):** "Add AI messages", "Add action logging" tracking
boxes still unchecked, plus Phase 6 structured-AI and Phase 7 snapshot/revert
tracking boxes — their detailed feature sections are already complete; these are
catch-up ticks to verify next.

---

## 2026-06-18 — Verify and check off "Add AI messages" (PRD Phase 5)

**What changed:** Verified AI messages are fully implemented in the chat; checked
off the lagging tracking box in PRD.md Section 10, Phase 5. No source changes — the
detailed Section 6 (whose AI-message criteria/tasks are complete) already covers
this; the implementation-order box just lagged.

**Verification:**
- Model: `src/widgets/ChatMessage.h` provides `ChatMessage::ai(text, ts)` with an
  "AI" sender label (`senderLabel()` returns "AI") and "HH:mm" formatted time.
- Wiring: `MainWindow::onChatMessageSubmitted` (src/MainWindow.cpp:950) builds the
  enabled provider's client, sends the request, parses the structured response, and
  appends the user-facing `message` text as an AI entry via
  `m_chatPanel->addChatMessage(ChatMessage::ai(display), ...)` (src/MainWindow.cpp:1028).
  Provider errors / invalid responses are surfaced as System messages instead.
- Rendering: `ChatPanel::addChatMessage()` renders the AI row with its sender label,
  body, and timestamp like any other entry.
- Tests: `TestChatPanel::timelineShowsAllSendersAndActionWithTimestamps`
  (tests/test_main.cpp:4651) asserts an AI message renders with "AI", its body, and
  its "09:03" timestamp; `TestChatMessage` (~4806) checks the `ai()` factory sender
  and that `senderLabel()` returns "AI".

**Tests/checks run:** `mingw32-make test` (Qt 6.11.1 + MinGW 13.1.0, added to PATH) —
build succeeded, ctest `uml_tests` passed (1/1, 100%, 3.06s).

**What remains (PRD Phase 5):** "Add action logging" tracking box still unchecked,
plus Phase 6 structured-AI and Phase 7 snapshot/revert tracking boxes — their
detailed feature sections are already complete; these are catch-up ticks to verify
next.

---

## 2026-06-18 — Verify and check off "Parse structured JSON responses" (PRD Phase 6)

**What changed:** Verified structured-JSON parsing is fully implemented; checked
off the lagging tracking box in PRD.md Section 10, Phase 6. No source changes —
the detailed Section 7 (whose "Add JSON parsing and validation" task and
"validates AI JSON before applying" / "Invalid JSON is shown as an error"
criteria are complete) already covers this; the implementation-order box lagged.

**Verification:**
- Parser: `src/ai/StructuredAiResponseParser.{h,cpp}` exposes
  `parse(raw, *out, *error)` → produces a `StructuredAiResponse` (message,
  operations, warnings, summary). It strips a single leading/trailing Markdown
  ```json fence, and returns false with a human-readable error (never crashes)
  for empty input, invalid JSON, a non-object root, a non-array "operations",
  non-object elements, empty/unsupported operation "type", or a missing
  required "path"/"content".
- Tests: `TestStructuredAiResponseParser` (tests/test_main.cpp ~3305) covers a
  valid parse, fenced-JSON stripping, invalid JSON, non-object/array roots, and
  the operation validation failures; `TestStructuredAiPipeline` (~3761) exercises
  the receive→parse→validate flow including invalid-response handling.

**Tests/checks run:** `mingw32-make test` (Qt 6.11.1 + MinGW 13.1.0 on PATH) —
build succeeded, ctest `uml_tests` passed (1/1, 100%, 4.37s).

**What remains (PRD Phase 6):** "Apply safe file/workspace operations" and
"Log AI changes" tracking boxes still unchecked, plus Phase 7 snapshot/revert
tracking boxes — their detailed feature sections are already complete; these are
catch-up ticks to verify next.

---

## 2026-06-18 — Verify and check off "Apply safe file/workspace operations" (PRD Phase 6)

**What changed:** Verified that applying the model's proposed file/workspace
operations is fully implemented; checked off the lagging tracking box in PRD.md
Section 10, Phase 6. No source changes — the detailed Section 7 (whose
operation-application tasks and "can apply replace_file/create_file/delete_file/
patch_file/update_workspace_document" criteria are complete) already covers this;
the implementation-order box just lagged.

**Verification:**
- Applier: `src/ai/AiOperationApplier.{h,cpp}` owns the application framework —
  `apply(response, workspaceRoot)` iterates `operations` in order, enforces path
  safety via `resolveSafePath` (rejects empty/absolute/drive-rooted paths and any
  `..` escape before any I/O), dispatches each op to its per-type handler, and
  returns an `ApplyReport` of per-op `OperationOutcome`s. All five types are
  implemented: `replace_file`, `create_file`, `delete_file`, `patch_file`
  (unified-diff, all-or-nothing per file), and `update_workspace_document`
  (upsert). A failed op records its reason and never stops the rest — never
  crashes.
- Wiring: `MainWindow::onChatMessageSubmitted` (src/MainWindow.cpp:1022-1024)
  calls `AiOperationApplier::apply(structured, designsDirectory())` when the
  response has operations, then logs each applied op as an "Applied AI diff"
  action and surfaces each failure as a system message (1036-1048).
- Tests: `TestAiOperationApplier` (tests/test_main.cpp ~3409) covers
  resolveSafePath accept/reject cases, unsupported-type and path-escape
  rejection, and the per-type apply behaviors.

**Tests/checks run:** `mingw32-make test` (Qt 6.11.1 + MinGW 13.1.0 added to
PATH) — build succeeded, ctest `uml_tests` passed (1/1, 100%, 3.70s).

**What remains (PRD Phase 6):** "Log AI changes" tracking box still unchecked,
plus Phase 7 snapshot/revert tracking boxes — their detailed feature sections
are already complete; these are catch-up ticks to verify next.

---

## 2026-06-18 — Verify and check off "Log AI changes" (PRD Phase 6)

**What changed:** Verified that applied AI changes are logged in the chat
timeline; checked off the final lagging tracking box in PRD.md Section 10,
Phase 6 ("Log AI changes"). No source changes — the detailed Section 7 task
"Log applied operations in chat" / criterion "Applied operations are logged in
chat" are already complete; the implementation-order box just lagged.

**Verification:**
- Wiring: `MainWindow::onChatMessageSubmitted` (src/MainWindow.cpp:1036-1048)
  iterates the `AiOperationApplier::ApplyReport` outcomes after applying; each
  successfully-applied operation is logged as an "Applied AI diff" action via
  `logAction(ActionLogMessage::appliedAiDiff(target))` (target = "<type> <path>"),
  and each failure is surfaced as a system chat message so failures are reported
  clearly rather than silently dropped.
- Model: `ActionLogMessage::appliedAiDiff()` (src/widgets/ActionLogMessage.h:101)
  produces an `AppliedAiDiff` entry whose `typeLabel()` is "Applied AI diff".
- Tests: `TestActionLogMessage` (tests/test_main.cpp:4873) asserts
  `ActionLogMessage::appliedAiDiff().typeLabel()` == "Applied AI diff".

**Tests/checks run:** `mingw32-make test` (Qt 6.11.1 + MinGW 13.1.0 added to
PATH) — build succeeded, ctest `uml_tests` passed (1/1, 100%, 3.44s).

**What remains:** PRD Phase 6 is now fully checked off. Phase 7 snapshot/revert
tracking boxes in Section 10 still unchecked — their detailed Section 8 feature
section is already complete; those are catch-up ticks to verify next.

---

## 2026-06-18 — Verify and check off "Add workspace snapshots" (PRD Phase 7)

**What changed:** Verified the serializable workspace snapshot model is fully
implemented; checked off the lagging tracking box in PRD.md Section 10, Phase 7
("Add workspace snapshots"). No source changes — the detailed Section 8 (whose
"Add a serializable workspace snapshot model" task is complete) already covers
this; the implementation-order box just lagged.

**Verification:**
- Model: `src/WorkspaceSnapshot.{h,cpp}` defines `DocumentSnapshot` (filePath,
  diagramType, modified, content) and `WorkspaceSnapshot` (documents +
  activeDocumentIndex) with `toJson()` / `fromJson(json, *error)`. Parsing is
  lenient (missing/unknown fields default, malformed entries skipped) and returns
  an empty snapshot + error string on hard parse failure or non-object root,
  matching the documented JSON format.
- Tests: `TestWorkspaceSnapshot` (tests/test_main.cpp:2524) covers empty/default
  state, round-trip serialization, lenient parsing of `{}`, clamping of
  activeDocumentIndex, invalid-JSON and non-object-root error handling, plus the
  capture/restore round-trips via `MainWindow::captureWorkspaceState`.

**Tests/checks run:** `mingw32-make test` (Qt 6.11.1 + MinGW 13.1.0 added to
PATH) — build succeeded, ctest `uml_tests` passed (1/1, 100%, 3.82s).

**What remains (PRD Phase 7):** "Snapshot after chat messages/actions", "Allow
selecting a chat message", and "Revert workspace to state after selected message"
tracking boxes still unchecked — their detailed Section 8 feature section is
already complete; these are catch-up ticks to verify next.

---

## 2026-06-18 — Verify and check off "Snapshot after chat messages/actions" (PRD Phase 7)

**What changed:** Verified that workspace snapshots are captured after each chat
message and each logged action; checked off the lagging tracking box in PRD.md
Section 10, Phase 7 ("Snapshot after chat messages/actions"). No source changes —
the detailed Section 8 tasks ("Add snapshot creation after chat messages",
"...after AI operations", "...after important user actions") are already complete;
the implementation-order box just lagged.

**Verification:**
- Chat messages: `MainWindow::onChatMessageSubmitted` (src/MainWindow.cpp:956)
  calls `m_chatPanel->addChatMessage(ChatMessage::user(text),
  captureWorkspaceSnapshot())`, storing a snapshot of the post-message workspace.
  AI replies and system messages likewise snapshot (lines 967, 985, 1000, 1029).
- Actions: `MainWindow::logAction` (src/MainWindow.cpp:942-948) calls
  `m_chatPanel->addActionLog(action, captureWorkspaceSnapshot())`, snapshotting
  after every logged user action.
- Snapshots are full `WorkspaceSnapshot` JSON (`captureWorkspaceSnapshot()` →
  `captureWorkspaceState().toJson()`), retrievable later via
  `ChatPanel::snapshotAt(index)` for revert.
- Tests: `TestChatPanel` (tests/test_main.cpp:2608, 2666) asserts that an entry
  added via `addChatMessage`/`addActionLog` with a snapshot string is retrievable
  through `snapshotAt(index)` and round-trips through `WorkspaceSnapshot::fromJson`.

**Tests/checks run:** `mingw32-make test` (Qt 6.11.1 + MinGW 13.1.0 added to
PATH) — build succeeded, ctest `uml_tests` passed (1/1, 100%, 3.64s).

**What remains (PRD Phase 7):** "Allow selecting a chat message" and "Revert
workspace to state after selected message" tracking boxes still unchecked — their
detailed Section 8 feature section is already complete; these are catch-up ticks
to verify next.

---

## 2026-06-18 — Verify and check off "Allow selecting a chat message" (PRD Phase 7)

**What changed:** Verified that the user can select a chat/timeline entry;
checked off the lagging tracking box in PRD.md Section 10, Phase 7 ("Allow
selecting a chat message"). No source changes — the detailed Section 6 criterion
"User can select a previous chat message" is already complete; the
implementation-order box just lagged.

**Verification:**
- API/model: `ChatPanel::setSelectedIndex(int)` (src/widgets/ChatPanel.cpp:220)
  validates the index (-1 clears; other out-of-range values ignored), no-ops if
  already selected, moves the blue-wash highlight via `applyEntryHighlight`, and
  emits `selectionChanged(index)`. `selectedIndex()` returns the current 0-based
  selection or -1.
- Input wiring: `ChatPanel::eventFilter` (src/widgets/ChatPanel.cpp:257) selects
  the entry under a single mouse press (reading the entry's "chatEntryIndex"
  dynamic property) without consuming the event, so text selection still works.
- Tests: `TestChatPanel` (tests/test_main.cpp:4537+) asserts default selection is
  -1, setSelectedIndex emits selectionChanged once on a real change, no-ops on a
  repeat, clears on -1, ignores out-of-range, and that snapshotAt(selectedIndex())
  returns the selected entry's snapshot.

**Tests/checks run:** `mingw32-make test` (Qt 6.11.1 + MinGW 13.1.0 added to
PATH) — build succeeded, ctest `uml_tests` passed (1/1, 100%, 3.19s).

**What remains (PRD Phase 7):** only "Revert workspace to state after selected
message" tracking box still unchecked — its detailed Section 8 feature section is
already complete; that is the final catch-up tick to verify next.

---

## 2026-06-18 — Verify and check off "Revert workspace to state after selected message" (PRD Phase 7)

**What changed:** Verified the revert-from-selected-message behavior is fully
implemented and wired; checked off the final lagging tracking box in PRD.md
Section 10, Phase 7 ("Revert workspace to state after selected message"). No
source changes — the detailed Section 8 feature section ("Add revert UI behavior
from selected chat message", "Restore canvas/document state from a snapshot",
etc.) is already complete and checked; this implementation-order box just lagged.

**Verification:**
- Wiring: `MainWindow` ctor (src/MainWindow.cpp:400) connects
  `ChatPanel::revertRequested` → `MainWindow::onChatRevertRequested`.
- Revert handler: `onChatRevertRequested(int)` (src/MainWindow.cpp:1051) pulls the
  selected entry's snapshot via `ChatPanel::snapshotAt(index)`, parses it with
  `WorkspaceSnapshot::fromJson`, confirms via a `QMessageBox` that warns that only
  the in-memory diagrams are restored (on-disk AI file changes are NOT rolled back
  — PRD Section 8 file-backed-change warning), calls `restoreWorkspaceState`, then
  logs a new "Reverted workspace" action (PRD Section 6/8: reverting logs a new
  chat action).
- Restore: `restoreWorkspaceState(const WorkspaceSnapshot&)` (src/MainWindow.cpp:877)
  removes existing document tabs, recreates one tab per snapshot document
  (deserialize + filePath + modified flag), selects the active doc, and re-syncs
  the technology toolbar for tech stack diagrams (PRD Section 8 tech-selection
  restore).
- Tests: `TestChatPanel::requestRevertEmitsForValidIndexOnly` /
  `revertSelected...` (tests/test_main.cpp:4514+) cover the signal path;
  `TestWorkspaceSnapshot` (tests/test_main.cpp ~2640-2880) covers the data path
  behind restore — canvas/document restore, tech toolbar re-sync, and that revert
  does not corrupt saved files.

**Tests/checks run:** `mingw32-make test` (Qt 6.11.1 + MinGW 13.1.0 added to
PATH) — build succeeded, ctest `uml_tests` passed (1/1, 100%, 3.61s).

**What remains:** Nothing — this was the last unchecked box. All PRD tasks and
acceptance criteria are now complete.
