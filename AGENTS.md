# Valoric JUCE — Project Guide

## What This Is

Valoric JUCE is a desktop application built with the JUCE framework (C++20). It's part of the Valoric ecosystem — a generative UI system that creates one typed document editable through three verbs: pointing (Figma), wiring (Origami), and describing motion (Framer).

## Build Instructions

```bash
cd build
cmake ..
cmake --build .
```

## Project Structure

- `src/` — Application source code
  - `ui/` — UI components (MainWindow, Toolbar, Canvas, Sidebar, Inspector, ChatPanel)
  - `design/` — Design system (Tokens, LookAndFeel)
  - `ir/` — Intermediate Representation types
  - `Main.cpp` — Application entry point
- `JUCE/` — JUCE framework (vendored)
- `build/` — CMake build output
- `CMakeLists.txt` — Build configuration

## Code Conventions

- C++20 standard
- JUCE framework patterns (Component hierarchy, listener patterns, immediate-mode rendering)
- Minimal, surgical changes — match existing style precisely
- No drive-by refactoring
- Touch only what the task requires

## Working with This Codebase

1. Read `CMakeLists.txt` first to understand build structure
2. Look at `src/ui/` for UI components — they follow JUCE's Component model
3. Look at `src/design/` for design system code (tokens drive all visual styling)
4. JUCE strings use `juce::String`, not `std::string`
5. Rendering happens in `paint()` methods (immediate-mode)

## Key Architecture Points

- The application uses a JUCE GUI app (`juce_add_gui_app`)
- UI components are organized as: Toolbar, Canvas, Sidebar, Inspector, ChatPanel
- The design system is token-driven — visual properties flow from `Tokens.cpp`
- OpenGL is enabled for canvas rendering
