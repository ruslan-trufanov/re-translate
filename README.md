# reTranslate

An offline, stylus-first word translator integrated into the native reMarkable 2 reader.

**Status:** Stage 02 — offline dictionary core ready for review. Desktop C++ lookup + synthetic fixtures; no tablet modifications.

## Product

- Select a dedicated Translate tool and choose a language pair: EN → RU or RU → EN.
- Select one printed word in a PDF or EPUB; see an immediate compact translation panel.
- Reopen a previously translated word by tapping its discreet dotted underline in Translate mode.
- All dictionary lookups and saved annotations stay on the tablet. No account, backend, telemetry, cloud API or Internet needed.
- No arbitrary sentence translation, OCR, vocabulary deck or export in V1.

![UI concept](docs/assets/reTranslate-concept.png)

## Start here

1. Read [the roadmap](docs/ROADMAP.md), [the product specification](docs/PRODUCT.md) and [agent instructions](AGENTS.md).
2. Work through the roadmap one task and one review at a time ([Task 02](tasks/02-offline-dictionary.md) = offline dictionary core).
3. Dictionary desktop build/test: see [docs/dictionary-core.md](docs/dictionary-core.md) (`make test`).

The original broad project prompt is preserved in [docs/INITIAL_PROMPT.md](docs/INITIAL_PROMPT.md) as historical context. The roadmap and current task supersede it for execution.

**Important:** the firmware version and ability to integrate with the native reader are not yet verified. Never patch, downgrade, install anything on or restart services on the tablet without Ruslan's explicit approval.
