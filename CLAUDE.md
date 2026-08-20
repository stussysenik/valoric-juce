# Valoric JUCE — Claude Instructions

## Project Context

This is a JUCE/C++ desktop application. It's part of the Valoric ecosystem. The harness has access to bash, filesystem tools, and can build/test the project.

## Build System

- CMake 3.20+
- C++20
- JUCE framework (vendored in `JUCE/`)
- OpenGL enabled for canvas

## Immediate-Mode Rendering

JUCE uses immediate-mode graphics. All rendering happens in `paint()` methods. The design system tokens (in `src/design/Tokens.cpp`) drive colors, fonts, and spacing.

## Conventions

- Match existing style byte-for-byte
- No placeholders, no "temporary" code
- Every line justified or absent
- Surgical edits only — touch only what the task names
