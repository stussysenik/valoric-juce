# Valoric JUCE + DeepSeek Harness

## DeepSeek Harness (`dsh`)

The project is set up with the [DeepSeek Harness](https://github.com/deepseek-ai/deepseek-harness) — an open-source agent harness with a browser UI. It's configured to run with the LongCat API key.

### Install (global)

```bash
npm install -g @deepseek-ai/dsh@0.1.0-rc.6
```

### Run

```bash
dsh web
```

Then open `http://127.0.0.1:3080` in your browser.

To pick a different port:

```bash
dsh web --port 8080
```

### Configuration

Config lives in `~/.dsh/`:

| File | Purpose |
|---|---|
| `settings.yaml` | Provider definitions (LongCat endpoint, models, protocol) |
| `.credentials.yaml` | API keys (mode `0600`, write-only from the UI) |

### LongCat Provider

Already configured in `~/.dsh/settings.yaml`:

- **Protocol:** `anthropic-messages`
- **Base URL:** `https://api.longcat.chat/anthropic`
- **Models:** `claude-sonnet-4-5`, `claude-opus-4-5`

Select **LongCat** from the model picker in the UI (Settings → Models) to use it. The default provider is `deepseek-official`.

### Stop

Find the process and kill it:

```bash
lsof -iTCP:3080 -sTCP:LISTEN -P -n
kill <PID>
```

Or just `Ctrl+C` if running in the foreground.

### Troubleshooting

**`EADDRINUSE: address already in use 127.0.0.1:3080`** — something is already running on port 3080. Either a prior `dsh web` or an `npx @deepseek-ai/dsh web` is still alive.

Find and kill it:

```bash
lsof -iTCP:3080 -sTCP:LISTEN -P -n
kill <PID>
```

Or use a different port:

```bash
dsh web --port 8080
```

**`npx @deepseek-ai/dsh web` vs `dsh web`** — `npx` installs to a temp cache and runs from there. The global `dsh web` uses the globally installed package. Don't mix them — if you started with `npx`, the global `dsh` will see the port taken. Kill the npx one first, or just stick to one method.

**Check if it's already running:**

```bash
lsof -iTCP:3080 -sTCP:LISTEN -P -n
```

If this returns anything, a server is already up — just open `http://127.0.0.1:3080`.
