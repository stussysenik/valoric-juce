# valoric-juce

JUCE shell paints a token-driven design canvas in C++20.

**Reviewed 2026-11-27** · 2026-08-20 → 2026-08-20 · 1 commit

- **What it is** — CMake GUI app with toolbar, canvas, sidebar, inspector, and chat panel
- **Focus** — Keeps one typed document editable through native desktop panes
- **Learning outcome** — Build a desktop window whose colors and spacing flow from shared tokens
- **Innovation** — `Tokens.cpp` feeds immediate-mode `paint()` calls, so no CSS layer can drift
- **Build** — one-day build, 1 commit

## Screenshots / evidence

No captured visual surface — no screenshot of the desktop window was ever committed

## Run

```bash
cd build
cmake ..
cmake --build .
```

```bash
npm install -g @deepseek-ai/dsh@0.1.0-rc.6
dsh web
dsh web --port 8080
```

## Details

- The README documents the DeepSeek Harness web UI on port 3080, with a LongCat provider in `~/.dsh/settings.yaml`
- JUCE is vendored; OpenGL is enabled for the canvas, while the web browser module is disabled
