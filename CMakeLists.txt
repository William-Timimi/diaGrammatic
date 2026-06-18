cmake_minimum_required(VERSION 3.23)

project(UMLPromptGenerator VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Gui Widgets Svg Network Test)

qt_standard_project_setup(REQUIRES 6.5)

# Core sources (everything except the application entry point) are compiled into
# a static library so both the GUI executable and the test target can link them.
set(CORE_SOURCES
    src/MainWindow.h
    src/MainWindow.cpp
    src/DiagramCanvas.h
    src/DiagramCanvas.cpp
    src/StyleGuideCanvas.h
    src/StyleGuideCanvas.cpp
    src/TechStackCanvas.h
    src/TechStackCanvas.cpp
    src/TechManifest.h
    src/TechManifest.cpp
    src/Settings.h
    src/Settings.cpp
    src/WorkspaceSnapshot.h
    src/WorkspaceSnapshot.cpp
    src/ai/AiTypes.h
    src/ai/AiClient.h
    src/ai/ClaudeAiClient.h
    src/ai/ClaudeAiClient.cpp
    src/ai/OpenAiClient.h
    src/ai/OpenAiClient.cpp
    src/ai/OllamaAiClient.h
    src/ai/OllamaAiClient.cpp
    src/ai/AiClientFactory.h
    src/ai/AiClientFactory.cpp
    src/ai/StructuredAiPrompt.h
    src/ai/StructuredAiPrompt.cpp
    src/ai/StructuredAiResponse.h
    src/ai/StructuredAiResponseParser.h
    src/ai/StructuredAiResponseParser.cpp
    src/ai/AiOperationApplier.h
    src/ai/AiOperationApplier.cpp
    src/MiniMap.h
    src/MiniMap.cpp

    # Components
    src/components/DiagramComponent.h
    src/components/DiagramComponent.cpp
    src/components/ClassComponent.h
    src/components/ClassComponent.cpp
    src/components/InterfaceComponent.h
    src/components/InterfaceComponent.cpp
    src/components/ActorComponent.h
    src/components/ActorComponent.cpp
    src/components/UseCaseComponent.h
    src/components/UseCaseComponent.cpp
    src/components/StateComponent.h
    src/components/StateComponent.cpp
    src/components/ActivityComponent.h
    src/components/ActivityComponent.cpp
    src/components/SequenceObjectComponent.h
    src/components/SequenceObjectComponent.cpp
    src/components/ComponentComponent.h
    src/components/ComponentComponent.cpp
    src/components/GroupComponent.h
    src/components/GroupComponent.cpp
    src/components/NoteComponent.h
    src/components/NoteComponent.cpp
    src/components/ControlNodeComponent.h
    src/components/ControlNodeComponent.cpp
    src/components/PackageComponent.h
    src/components/PackageComponent.cpp
    src/components/EnumerationComponent.h
    src/components/EnumerationComponent.cpp
    src/components/TextStyleComponent.h
    src/components/TextStyleComponent.cpp
    src/components/ColorSwatchComponent.h
    src/components/ColorSwatchComponent.cpp
    src/components/TechLogoComponent.h
    src/components/TechLogoComponent.cpp

    # Connections
    src/connections/Connection.h
    src/connections/Connection.cpp
    src/connections/AutoRouter.h
    src/connections/AutoRouter.cpp

    # Widgets
    src/widgets/ComponentPalette.h
    src/widgets/ComponentPalette.cpp
    src/widgets/ComponentButton.h
    src/widgets/ComponentButton.cpp
    src/widgets/ComponentIconGenerator.h
    src/widgets/ComponentIconGenerator.cpp
    src/widgets/PropertyEditor.h
    src/widgets/PropertyEditor.cpp
    src/widgets/FontSelector.h
    src/widgets/FontSelector.cpp
    src/widgets/OptionsPanel.h
    src/widgets/OptionsPanel.cpp
    src/widgets/SettingsDialog.h
    src/widgets/SettingsDialog.cpp
    src/widgets/ToolBar.h
    src/widgets/ToolBar.cpp
    src/widgets/ChatPanel.h
    src/widgets/ChatPanel.cpp
    src/widgets/SvgIconLoader.h
    src/widgets/SvgIconLoader.cpp

    # Serialization
    src/serialization/DiagramSerializer.h
    src/serialization/DiagramSerializer.cpp

    # Prompt Generation
    src/prompt/PromptGenerator.h
    src/prompt/PromptGenerator.cpp
    src/prompt/PromptWindow.h
    src/prompt/PromptWindow.cpp

    # Diagram Types
    src/DiagramType.h
)

add_library(uml_core STATIC ${CORE_SOURCES})

target_link_libraries(uml_core
    PUBLIC
        Qt6::Core
        Qt6::Gui
        Qt6::Widgets
        Qt6::Svg
        Qt6::Network
)

# Expose src/ as an include root so dependents can use paths like
# "components/ClassComponent.h".
target_include_directories(uml_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)

target_compile_options(uml_core PRIVATE
    $<$<CXX_COMPILER_ID:MSVC>:/Zc:__cplusplus /W4>
    $<$<CXX_COMPILER_ID:GNU>:-Wall -Wextra>
    $<$<CXX_COMPILER_ID:Clang>:-Wall -Wextra>
)

qt_add_executable(uml_prompt_generator
    src/main.cpp
    # Toolbar SVG icons. Kept on the executable (not uml_core) so the resource's
    # auto-registration initializer is not stripped from the static library.
    resources.qrc
)

target_link_libraries(uml_prompt_generator
    PRIVATE
        uml_core
)

# Install configuration
install(TARGETS uml_prompt_generator
    BUNDLE DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

# ---------------------------------------------------------------------------
# Tests
# ---------------------------------------------------------------------------
enable_testing()

qt_add_executable(uml_tests
    tests/test_main.cpp
    # Same SVG icon resource as the app, so icon-loader tests can resolve
    # ":/icons/*.svg" at runtime.
    resources.qrc
)

target_link_libraries(uml_tests
    PRIVATE
        uml_core
        Qt6::Test
)

add_test(NAME uml_tests COMMAND uml_tests)
