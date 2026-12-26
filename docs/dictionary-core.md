# Offline dictionary core (Task 02)

## Runtime
Portable **C++17** under `core/dictionary/`. No network deps. Build: `make test` (uses `SDKROOT` when needed).

## Extensible languages
Supported languages and pairs live in **`config/languages.conf`** (not hardcoded enums):

```text
lang en
lang ru
pair en-ru
pair ru-en
```

To add a language later: declare `lang uk`, add `pair en-uk` / `pair uk-en`, then ship a pack section `@pair en-uk`. Packs may only use pairs listed in the registry.

## Architecture (unchanged intent)
Hexagonal ports + Strategy / Repository / Chain of Responsibility / Factory / Facade — see previous Task 02 notes. Registry is an additional port adapter (`FileLanguageRegistry`).

## Pack format
`.dict` as before (`@meta`, `@pair`, `entry`, `alias`). Loader rejects:
- missing / unreadable file
- empty pack (no entries)
- invalid UTF-8 in keys
- duplicate normalized entry keys / alias forms
- alias → missing lemma
- cyclic aliases
- `@pair` not present in language config

## Normalization
- Rejects corrupted UTF-8 and UTF-16 surrogates encoded as UTF-8 (`invalid_utf8`) — no silent skip.
- Pack loader also validates UTF-8 of **senses** and **attribution** without altering their case/punctuation.
- Strips Unicode whitespace and punctuation at edges (incl. U+0085 NEL, NBSP, thin spaces, ideographic space, …).
- Internal Unicode whitespace → lookup miss `multi_word`.
- Latin/Cyrillic case-fold. Full NFKC still deferred.

`make demo` does not ignore CLI failures; the intentional missing-word step asserts exit code `1`.

## Lookup
1. Pair must be in registry (`unknown_pair` otherwise).
2. Normalize.
3. Chain: **exact entry first**, then alias chain. Conflicting alias on an existing entry is ignored at lookup (exact wins).
4. All `|`-separated senses are preserved in order.
5. Miss never fabricates a translation.

## Commands
```bash
make test
make demo
build/retranslate-lookup fixtures/synthetic_en_ru.dict config/languages.conf en-ru hello
```
