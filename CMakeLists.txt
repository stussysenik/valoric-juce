cmake_minimum_required(VERSION 3.20)
project(valoric-juce LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_subdirectory(JUCE)

juce_add_gui_app(valoric
    PRODUCT_NAME "Valoric"
    VERSION "0.1.0"
)

target_sources(valoric PRIVATE
    src/Main.cpp
        src/ui/MainWindow.cpp
    src/design/Tokens.cpp
    src/design/LookAndFeel.cpp
    src/ir/Types.cpp
    src/ui/Toolbar.cpp
    src/ui/Canvas.cpp
    src/ui/Sidebar.cpp
    src/ui/Inspector.cpp
    src/ui/ChatPanel.cpp
)

target_compile_definitions(valoric PRIVATE
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=1
    JUCE_DISPLAY_SPLASH_SCREEN=0
    JUCE_REPORT_APP_USAGE=0
    JUCE_CANNOT_AUTHTENTICATE=1
)

target_link_libraries(valoric PRIVATE
    juce::juce_core
    juce::juce_gui_basics
    juce::juce_gui_extra
    juce::juce_opengl
)
