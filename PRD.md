# PRD: UML Workspace Save System, Tech Stack Diagrams, Settings, and AI Chat Integration

## Overview

This project is a desktop UML/design workspace. The goal of this PRD is to improve file saving behavior, add a new tech stack diagram workspace, introduce persistent settings, and integrate optional AI assistance through Claude, ChatGPT, or a local Ollama instance.

The application should support normal UML documents, style guide documents, tech stack diagrams, and AI-assisted editing. AI responses should be structured so that user-visible chat text and workspace/file diffs are handled separately.

---

## Goals

* Improve the file save system so default filenames are meaningful and do not overwrite existing files.
* Prevent unnecessary save dialogs when saving documents that already have an associated filename.
* Use a distinct file extension for style guide documents instead of `.uml`.
* Add a tech stack diagram page where users select technologies and display their logos on a canvas.
* Persist settings in the correct OS-specific application settings location.
* Allow users to configure Claude, ChatGPT, or Ollama as the enabled AI backend.
* Add an AI messaging interface that can send workspace context and receive structured responses.
* Add a minimizable chat window at the bottom of the screen.
* Allow reverting the workspace to the state immediately after any selected chat message.
* Generate natural language descriptions from UML content for prompts, except when using the raw UML setting.

---

## Non-Goals

* The tech stack diagram page does not need connection lines between technologies.
* The first version does not need drag-and-drop layout editing for tech stack logos unless the current canvas system already supports it easily.
* The first version does not need multi-user collaboration.
* The first version does not need cloud sync for settings.
* The AI system does not need to support every model provider, only Claude, ChatGPT, and local Ollama.

---

# 1. File Save System

## Requirement

When a user saves a new UML document, the save dialog should suggest a filename based on the UML document type.

Examples:

| UML document type  | Suggested filename       |
| ------------------ | ------------------------ |
| Class diagram      | `class_diagram.uml`      |
| Sequence diagram   | `sequence_diagram.uml`   |
| Use case diagram   | `use_case_diagram.uml`   |
| Activity diagram   | `activity_diagram.uml`   |
| State diagram      | `state_diagram.uml`      |
| Component diagram  | `component_diagram.uml`  |
| Deployment diagram | `deployment_diagram.uml` |
| Tech stack diagram | `tech_stack_diagram.uml` |

If a file with that name already exists in the selected folder, append a number starting at `1`.

Examples:

```text
class_diagram.uml
class_diagram1.uml
class_diagram2.uml
class_diagram3.uml
```

When saving a document that already has an associated filename, the application should save directly to that path without opening a save dialog.

The user should only see a save dialog when:

* the document has never been saved before;
* the user chooses "Save As";
* the existing file path is invalid or inaccessible.

## Acceptance Criteria

* [x] New class diagrams suggest `class_diagram.uml` by default.
* [x] New sequence diagrams suggest `sequence_diagram.uml` by default.
* [x] New use case diagrams suggest `use_case_diagram.uml` by default.
* [x] New activity diagrams suggest `activity_diagram.uml` by default.
* [x] New state diagrams suggest `state_diagram.uml` by default.
* [x] New component diagrams suggest `component_diagram.uml` by default.
* [x] New deployment diagrams suggest `deployment_diagram.uml` by default.
* [x] New tech stack diagrams suggest `tech_stack_diagram.uml` by default.
* [x] If the suggested filename already exists, the next available numbered filename is suggested.
* [x] Numbering starts at `1`.
* [x] Existing saved documents save without opening a dialog.
* [x] "Save As" always opens a dialog.
* [x] Saving handles inaccessible or deleted file paths gracefully.

## Implementation Tasks

* [x] Find the current file save logic.
* [x] Identify where document type information is stored.
* [x] Add a helper that converts document types to default snake_case filenames.
* [x] Add a helper that finds the next available filename in a folder.
* [x] Update normal Save so it skips the save dialog when the document already has a path.
* [x] Update Save As so it always opens the save dialog.
* [x] Add tests or manual verification notes for the save behavior.

---

# 2. Style Guide File Extension

## Requirement

Style guide files should not be saved as `.uml` because they are not UML documents.

Use the extension:

```text
.umlstyle
```

Example default filename:

```text
style_guide.umlstyle
```

The style guide save/load system should use `.umlstyle` as the default extension and file filter.

## Acceptance Criteria

* [x] Style guide documents no longer default to `.uml`.
* [x] Style guide documents default to `style_guide.umlstyle`.
* [x] Style guide save dialogs filter for `.umlstyle` files.
* [x] Existing style guide loading logic still works or is migrated safely.
* [x] UML documents still use `.uml`.

## Implementation Tasks

* [x] Find the current style guide save/load logic.
* [x] Change the style guide default filename to `style_guide.umlstyle`.
* [x] Change the style guide file filter to use `.umlstyle`.
* [x] Ensure normal UML documents are unaffected.
* [x] Add tests or manual verification notes.

---

# 3. Tech Stack Diagram Page

## Requirement

Add a new tech stack diagram page where users can select technologies from grouped sections. Selected technologies should appear as logos on the canvas.

This page is not a graph diagram. There should be no connection lines between technologies.

The user should be able to:

* open a tech stack diagram page;
* browse technologies grouped by category;
* tick checkboxes to select technologies;
* see selected technology logos appear on the canvas;
* see the same technology logos in the left toolbar;
* optionally add a text label/text box for a technology.

## Categories

The left toolbar should be broken into sections such as:

* Frontend libraries/frameworks
* Backend libraries/frameworks
* Mobile
* Tooling
* AWS
* Languages
* Databases
* Load balancers
* Version managers
* DevOps / CI
* Testing
* Package managers
* Operating systems

## Suggested Technologies

### Frontend libraries/frameworks

* React
* Vue
* Angular
* Svelte
* Solid
* Next.js
* Nuxt
* Vite
* Tailwind CSS

### Backend libraries/frameworks

* Express
* NestJS
* Django
* Flask
* FastAPI
* Spring Boot
* Laravel
* Ruby on Rails
* ASP.NET Core

### Mobile

* React Native
* Flutter
* SwiftUI
* Kotlin
* Android
* iOS

### Tooling

* Docker
* Kubernetes
* Terraform
* Ansible
* Webpack
* Rollup
* ESLint
* Prettier

### AWS

* AWS Lambda
* API Gateway
* DynamoDB
* S3
* EC2
* ECS
* EKS
* RDS
* CloudFront
* Cognito
* AppSync
* SQS
* SNS

### Languages

* JavaScript
* TypeScript
* Python
* Java
* C#
* C++
* C
* Rust
* Go
* Zig
* Kotlin
* Swift
* PHP
* Ruby

### Databases

* PostgreSQL
* MySQL
* SQLite
* MongoDB
* Redis
* DynamoDB
* Cassandra
* Elasticsearch
* Neo4j

### Load balancers

* NGINX
* HAProxy
* AWS Elastic Load Balancer
* Traefik
* Caddy

### Version managers

* nvm
* pyenv
* rbenv
* sdkman
* asdf
* rustup
* volta

### DevOps / CI

* GitHub Actions
* GitLab CI
* Jenkins
* CircleCI
* Travis CI
* Azure DevOps

### Testing

* Jest
* Vitest
* Pytest
* JUnit
* Cypress
* Playwright
* Selenium

### Package managers

* npm
* pnpm
* Yarn
* pip
* Poetry
* Maven
* Gradle
* Cargo
* Composer

### Operating systems

* Linux
* Ubuntu
* Debian
* Windows
* macOS

## Logo Assets

Technology logos should be downloaded and stored locally in the project.

Requirements:

* Prefer SVG logos where possible.
* Store logos in a clear asset directory.
* Use lowercase snake_case filenames.
* Keep a manifest that maps technology names to logo files and categories.
* Avoid hotlinking remote logo URLs at runtime.
* Check licenses before adding logo assets.

Suggested asset structure:

```text
assets/
  tech_logos/
    react.svg
    vue.svg
    python.svg
    postgresql.svg
    aws_lambda.svg
```

Suggested manifest:

```json
{
  "technologies": [
    {
      "id": "react",
      "name": "React",
      "category": "Frontend libraries/frameworks",
      "logo": "assets/tech_logos/react.svg"
    }
  ]
}
```

## Acceptance Criteria

* [x] A tech stack diagram page can be created/opened.
* [x] The page has no connection/edge tools.
* [x] The left toolbar is grouped into technology sections.
* [x] Each technology has a checkbox.
* [x] Selecting a technology adds its logo to the canvas.
* [x] Deselecting a technology removes or hides its logo from the canvas.
* [x] Technology logos also appear in the left toolbar.
* [x] Users can add a text label/text box associated with a selected technology.
* [x] Logo assets are stored locally.
* [x] A technology manifest maps categories, names, IDs, and logo paths.
* [x] The tech stack diagram can be saved and loaded.

## Implementation Tasks

* [x] Add a new tech stack diagram document type.
* [x] Add a new tech stack diagram page/view.
* [x] Add a technology manifest format.
* [x] Add a local tech logo asset directory.
* [x] Add an initial set of technology logos.
* [x] Build the grouped left toolbar UI.
* [x] Add checkboxes for technologies.
* [x] Render selected technology logos on the canvas.
* [x] Render technology logos in the left toolbar.
* [x] Add optional text labels/text boxes for selected technologies.
* [x] Ensure tech stack diagrams save and load correctly.
* [x] Add tests or manual verification notes.

---

# 4. OS-Specific Settings File

## Requirement

Create a settings file in an appropriate OS-specific location. The application should load this settings file when it starts and save changes when settings are updated.

The settings system should support:

* AI provider selection;
* Claude API token;
* ChatGPT/OpenAI API token;
* local Ollama connection URL;
* currently enabled AI backend;
* future settings sections.

## OS-Specific Locations

Use the platform-appropriate application data location.

Expected examples:

| OS      | Example location                                        |
| ------- | ------------------------------------------------------- |
| Windows | `%APPDATA%/<AppName>/settings.json`                     |
| macOS   | `~/Library/Application Support/<AppName>/settings.json` |
| Linux   | `~/.config/<AppName>/settings.json`                     |

The actual implementation should use the framework’s standard application settings/data location API where possible.

## Suggested Settings Shape

```json
{
  "ai": {
    "enabledProvider": "none",
    "claude": {
      "apiToken": ""
    },
    "openai": {
      "apiToken": ""
    },
    "ollama": {
      "baseUrl": "http://localhost:11434",
      "model": ""
    }
  }
}
```

Valid values for `ai.enabledProvider`:

```text
none
claude
openai
ollama
```

## Security Requirements

* API tokens should not be committed to the repository.
* Settings files should not be created inside the project folder unless explicitly running in a development/test mode.
* Avoid logging full API tokens.
* Mask tokens in the UI after saving.
* If the platform has a secure credential store available and it is reasonable to use, prefer storing tokens there instead of plaintext JSON. If not, keep the implementation simple but isolate token handling so secure storage can be added later.

## Acceptance Criteria

* [x] The app creates a settings file in the correct OS-specific location.
* [x] The app loads settings on startup.
* [x] The app saves settings when changed.
* [x] Missing settings files are handled by creating default settings.
* [x] Invalid settings files are handled gracefully.
* [x] The settings schema includes an AI section.
* [x] Users can select `none`, `claude`, `openai`, or `ollama` as the enabled provider.
* [x] Claude token can be saved.
* [x] ChatGPT/OpenAI token can be saved.
* [x] Ollama base URL and model can be saved.
* [x] Tokens are not printed directly in logs.

## Implementation Tasks

* [x] Identify the app name used for OS-specific settings paths.
* [x] Add a settings model/schema.
* [x] Add a settings path resolver.
* [x] Add settings load logic.
* [x] Add settings save logic.
* [x] Add default settings.
* [x] Add invalid/corrupt settings handling.
* [x] Add a settings UI section for AI provider configuration.
* [x] Add token masking in the settings UI.
* [x] Add tests or manual verification notes.

---

# 5. AI Provider Interface

## Requirement

Set up an interface for sending and receiving messages from the AI provider enabled in settings.

The rest of the application should not call Claude, OpenAI, or Ollama directly. Instead, it should use a common AI client interface.

## Interface Responsibilities

The AI interface should support:

* reading the enabled provider from settings;
* sending a list of messages;
* receiving a response;
* returning structured errors;
* supporting Claude;
* supporting OpenAI/ChatGPT;
* supporting local Ollama;
* being disabled when provider is `none`.

## Suggested Abstraction

```text
AiClient
  sendMessage(request) -> AiResponse

AiRequest
  systemPrompt
  messages
  workspaceContext
  selectedDocumentContext

AiResponse
  rawText
  parsedStructuredMessage
  error
```

## Acceptance Criteria

* [ ] There is a provider-agnostic AI interface.
* [ ] Claude is implemented behind the interface.
* [ ] OpenAI/ChatGPT is implemented behind the interface.
* [ ] Ollama is implemented behind the interface.
* [ ] If AI provider is `none`, attempts to send messages fail gracefully.
* [ ] API errors are shown to the user without crashing the app.
* [ ] Full API tokens are never displayed in error messages.
* [ ] The AI interface can be tested independently from the UI.

## Implementation Tasks

* [x] Add provider-agnostic AI request/response types.
* [x] Add provider-agnostic AI client interface.
* [x] Add Claude AI client implementation.
* [x] Add OpenAI/ChatGPT AI client implementation.
* [x] Add Ollama AI client implementation.
* [x] Add AI client factory that reads settings.
* [x] Add error handling and token masking.
* [x] Add tests or manual verification notes.

---

# 6. Minimisable Chat Window

## Requirement

Add a minimisable chat window to the bottom of the screen.

The chat window should:

* sit at the bottom of the main workspace;
* be expandable and minimisable;
* display user messages;
* display AI messages;
* display logged user actions;
* allow the user to send messages;
* allow the user to select a previous chat message;
* allow the user to revert the workspace to the state immediately after that message was sent.

## Logged Actions

The chat should include important user actions such as:

* created document;
* saved document;
* added UML element;
* edited UML element;
* deleted UML element;
* moved UML element;
* created tech stack diagram;
* selected technology;
* deselected technology;
* applied AI diff;
* reverted workspace to previous message state.

## Acceptance Criteria

* [ ] Chat window appears at the bottom of the screen.
* [x] Chat window can be minimised.
* [x] Chat window can be expanded.
* [ ] User can type and send messages.
* [ ] User messages appear in the chat.
* [ ] AI messages appear in the chat.
* [x] User actions are logged in the chat.
* [ ] Each chat message/action has a timestamp.
* [ ] User can select a previous chat message.
* [ ] User can revert the workspace to the state immediately after the selected message.
* [ ] Reverting updates the canvas and document state.
* [ ] Reverting logs a new action in the chat.

## Implementation Tasks

* [x] Add chat panel UI at the bottom of the workspace.
* [x] Add minimise/expand behavior.
* [x] Add chat message model.
* [x] Add action log message model.
* [x] Add message rendering.
* [x] Add message input box.
* [x] Wire message sending to the AI provider interface.
* [x] Log important user actions to chat.
* [x] Add workspace snapshots after each message/action.
* [x] Add revert-to-message behavior.
* [x] Add tests or manual verification notes.

---

# 7. Structured AI Responses, Diffs, and Workspace Editing

## Requirement

When the user sends a chat message, the AI should respond with a structured message.

The structured message should contain:

1. a raw text message to show to the user;
2. one or more diffs or patch operations to apply to the current workspace/files;
3. optional warnings;
4. optional explanation of what changed.

The application is responsible for:

* writing the system prompt that instructs the LLM to respond correctly;
* parsing the structured response;
* displaying only the user-facing message in chat;
* applying the diff/patch safely;
* logging the applied change;
* allowing the user to revert the workspace state later.

## Required Response Format

Use JSON as the structured response format.

The AI should return only JSON, with this shape:

```json
{
  "message": "User-facing message to display in chat.",
  "operations": [
    {
      "type": "replace_file",
      "path": "relative/path/to/file",
      "content": "Full new file content."
    }
  ],
  "warnings": [],
  "summary": "Short implementation summary."
}
```

Supported operation types for the first version:

```text
replace_file
patch_file
create_file
delete_file
update_workspace_document
```

If using `patch_file`, the patch should be a unified diff.

## System Prompt

The app should include a system prompt similar to:

```text
You are an AI assistant embedded inside a UML/design workspace.

You help the user edit UML documents, tech stack diagrams, prompts, and related project files.

You must respond with valid JSON only. Do not wrap the JSON in Markdown. Do not include commentary outside the JSON.

Your response must use this schema:

{
  "message": "A natural language response to show to the user.",
  "operations": [],
  "warnings": [],
  "summary": "A short summary of what you changed."
}

Rules:
- Put user-facing text only in the "message" field.
- Put file or workspace changes only in the "operations" array.
- Do not include file changes in the "message" field.
- Use relative file paths only.
- Do not modify files unless the user asked for a change.
- Keep changes small and focused.
- If you are unsure, return no operations and explain the issue in the "message" field.
- If you produce a patch, use a valid unified diff.
- If the user asks for UML prompt generation, generate natural language from the UML unless the raw UML setting is enabled.
```

## Acceptance Criteria

* [ ] The app has a system prompt for structured AI responses.
* [ ] AI responses are requested as structured JSON.
* [ ] The app validates AI JSON before applying changes.
* [ ] Invalid JSON is shown as an error without crashing.
* [x] The chat displays the `message` field.
* [x] The app does not display raw patch content as the main chat response unless requested.
* [ ] The app can apply `replace_file` operations.
* [ ] The app can apply `create_file` operations.
* [x] The app can apply `delete_file` operations.
* [x] The app can apply `patch_file` operations.
* [x] The app can apply `update_workspace_document` operations.
* [x] Applied operations are logged in chat.
* [ ] Failed operations are reported clearly.
* [ ] Workspace snapshots are created before or after AI changes so the user can revert.

## Implementation Tasks

* [x] Add the structured AI system prompt.
* [x] Add structured AI response types.
* [x] Add JSON parsing and validation.
* [x] Add handling for invalid responses.
* [x] Add operation application logic.
* [x] Add support for `replace_file`.
* [x] Add support for `create_file`.
* [x] Add support for `delete_file`.
* [x] Add support for `patch_file`.
* [x] Add support for `update_workspace_document`.
* [x] Display the user-facing `message` in chat.
* [x] Log applied operations in chat.
* [x] Add tests or manual verification notes.

---

# 8. Workspace State Snapshots and Revert

## Requirement

The user should be able to select a message in the chat and return the workspace to the state immediately after that message was sent.

This requires snapshots of the workspace state.

A workspace snapshot should include enough information to restore:

* open documents;
* current document content;
* canvas state;
* selected diagram/page;
* tech stack diagram selections;
* unsaved changes state where reasonable;
* relevant file contents changed by AI operations where reasonable.

## Acceptance Criteria

* [ ] A snapshot is created after each user chat message.
* [ ] A snapshot is created after each AI response is applied.
* [ ] A snapshot is created after logged user actions where appropriate.
* [ ] The user can select a chat message and revert to the state immediately after that message.
* [x] Reverting restores the visible workspace.
* [x] Reverting restores tech stack diagram selections.
* [ ] Reverting logs a new chat action.
* [ ] Reverting does not corrupt saved files.
* [x] If file contents would be changed by revert, the user is warned or the behavior is clearly documented.

## Implementation Tasks

* [x] Identify the current workspace/document state model.
* [x] Add a serializable workspace snapshot model.
* [x] Add snapshot creation after chat messages.
* [x] Add snapshot creation after AI operations.
* [x] Add snapshot creation after important user actions.
* [x] Add revert UI behavior from selected chat message.
* [x] Restore canvas/document state from a snapshot.
* [x] Restore tech stack diagram selections from a snapshot.
* [x] Add warning/handling for file-backed changes.
* [x] Add tests or manual verification notes.

---

# 9. Natural Language Prompt Generation from UML

## Requirement

When creating prompts from UML, the app should generate natural-ish language descriptions from the UML structure unless the raw UML setting is enabled.

For example, instead of only outputting a raw UML representation, the app should produce text such as:

```text
The Dog class has a method named bark. The bark method returns void and takes a SoundSpace argument.
```

The natural language should preserve the meaning of the UML while being readable for an LLM.

## UML Prompt Modes

The app should support at least two prompt generation modes:

```text
natural_language
raw_uml
```

Default mode:

```text
natural_language
```

If the raw UML setting is enabled, the app should use the current raw UML output behavior.

## Examples

### Class Example

Input UML concept:

```text
Class: Dog
Method: bark(soundSpace: SoundSpace): void
```

Natural language output:

```text
The Dog class has a method named bark. The bark method returns void and takes a SoundSpace argument named soundSpace.
```

### Attribute Example

Input UML concept:

```text
Class: Dog
Field: name: string
```

Natural language output:

```text
The Dog class has a field named name with type string.
```

### Relationship Example

Input UML concept:

```text
Dog inherits from Animal
```

Natural language output:

```text
The Dog class inherits from the Animal class.
```

## Acceptance Criteria

* [x] The default prompt generation mode is natural language.
* [x] The raw UML mode still exists.
* [x] The user can choose natural language or raw UML mode in settings.
* [ ] Class names are described in natural language.
* [ ] Fields/attributes are described in natural language.
* [ ] Methods are described in natural language.
* [ ] Method return types are described in natural language.
* [ ] Method arguments are described in natural language.
* [ ] Inheritance relationships are described in natural language.
* [ ] Associations are described in natural language where possible.
* [ ] Tech stack diagrams can be summarized in natural language.
* [ ] Generated prompts remain deterministic enough to test.

## Implementation Tasks

* [x] Find the current UML prompt generation code.
* [x] Add a prompt generation mode setting.
* [x] Add natural language prompt generation for classes.
* [x] Add natural language prompt generation for fields.
* [x] Add natural language prompt generation for methods.
* [x] Add natural language prompt generation for method parameters.
* [x] Add natural language prompt generation for return types.
* [x] Add natural language prompt generation for inheritance.
* [x] Add natural language prompt generation for associations.
* [x] Add natural language prompt generation for tech stack diagrams.
* [x] Preserve raw UML output mode.
* [x] Add tests or manual verification notes.

---

# 10. Suggested Implementation Order

Claude should work through these in small commits.

## Phase 1: Save System

* [x] Implement document-type-based default UML filenames.
* [ ] Implement numbered filename suggestions.
* [ ] Make normal Save skip the dialog for existing saved files.
* [ ] Change style guide extension to `.umlstyle`.

## Phase 2: Settings

* [ ] Add OS-specific settings path.
* [ ] Add settings schema.
* [ ] Load settings on startup.
* [ ] Save settings on change.
* [ ] Add AI settings section.

## Phase 3: Tech Stack Diagrams

* [ ] Add tech stack diagram document type.
* [ ] Add technology manifest.
* [ ] Add logo assets.
* [ ] Add grouped left toolbar.
* [ ] Add checkbox selection.
* [x] Render selected logos on the canvas.
* [x] Save/load tech stack diagrams.

## Phase 4: AI Interface

* [x] Add provider-agnostic AI interface.
* [x] Add Claude provider.
* [x] Add OpenAI provider.
* [x] Add Ollama provider.
* [x] Connect AI provider to settings.

## Phase 5: Chat UI

* [ ] Add minimisable bottom chat panel.
* [ ] Add user messages.
* [ ] Add AI messages.
* [ ] Add action logging.
* [x] Connect chat input to AI interface.

## Phase 6: Structured AI Changes

* [x] Add structured AI system prompt.
* [ ] Parse structured JSON responses.
* [ ] Apply safe file/workspace operations.
* [x] Display user-facing messages correctly.
* [ ] Log AI changes.

## Phase 7: Snapshots and Revert

* [ ] Add workspace snapshots.
* [ ] Snapshot after chat messages/actions.
* [ ] Allow selecting a chat message.
* [ ] Revert workspace to state after selected message.

## Phase 8: Natural Language UML Prompts

* [x] Add prompt generation mode setting.
* [x] Implement natural language generation from UML.
* [x] Preserve raw UML mode.
* [x] Add tests/manual verification.

---

# 11. General Development Rules for Claude Code

When working from this PRD:

* Do exactly one unchecked implementation task at a time.
* Prefer small commits.
* Do not make unrelated refactors.
* Inspect existing architecture before adding new patterns.
* Reuse existing document, canvas, toolbar, and save abstractions where possible.
* Add tests when the project already has a test structure.
* If tests are not available, add clear manual verification notes to `progress.md`.
* Do not commit API tokens or generated user settings files.
* Do not hardcode user-specific paths.
* Keep provider-specific AI code behind the common AI interface.
* Keep tech logo paths data-driven through the manifest.
* Avoid remote network requests at runtime for logo loading.
