# Architecture — reTranslate (Task 01 proposal)

Status: feasibility proposal for review. No application code, no device changes.

## Goal

Deliver an offline EN↔RU single-word translator inside the native reMarkable 2 reader (`xochitl`), with a compact result panel and persistent, reopenable page marks — without modifying PDF/EPUB bytes or native notebook records.

## Recommended module boundaries

```text
┌──────────────────────────────────────────────────────────────────┐
│ Native reader (xochitl)                                          │
│  ┌─────────────────────┐   selection text + page geometry        │
│  │ UI adapter (QMD)    │ ─────────────────────────────────────┐  │
│  │  - Translate tool   │                                      │  │
│  │  - direction menu   │                                      ▼  │
│  │  - bottom panel     │                           ┌────────────────────┐
│  │  - mark overlay     │ ◄── reopen / delete ──────│ Annotation store   │
│  └─────────────────────┘                           │ (local files only) │
│            │                                       └────────────────────┘
│            │ lookup(word, pair)                               ▲
│            ▼                                                  │
│  ┌─────────────────────┐   save snapshot on hit               │
│  │ Dictionary engine   │ ─────────────────────────────────────┘
│  │  - normalize key    │
│  │  - indexed pack     │
│  │  - no-match truth   │
│  └─────────────────────┘
└──────────────────────────────────────────────────────────────────┘

Desktop (host) development plane — no tablet required for core:

  dictionary core ──► unit tests + CLI
  annotation core ──► unit tests + CLI
  UI harness       ──► simulated page / toolbar / panel (Task 05)
```

### Modules

| Module | Responsibility | Firmware coupling |
|---|---|---|
| **UI adapter** | Toolbar/Translate entry, direction preset, selection capture, bottom sheet, dotted underline overlay, tap/long-press | High — QML/QMD against a specific `xochitl` build |
| **Selection adapter** | Narrow interface: completed single-word selection → `{text, documentId, pageId, rectCanonical}` | High at edges; interface itself portable |
| **Dictionary engine** | Normalize key, exact/inflected lookup for EN→RU and RU→EN, return senses + attribution or explicit no-match | None |
| **Dictionary pack** | Prepared offline index + license/provenance manifest (imported later, not in Task 01) | None at runtime |
| **Annotation repository** | CRUD for marks; atomic write; restart-safe; never writes into native doc content files | Low (paths may be device-specific) |
| **Overlay renderer** | Draw/remove distinct translation marks in page coordinates | High |

Keep every firmware-dependent symbol behind the UI/selection/overlay adapters. Core dictionary and annotation logic must build and test on desktop.

## Data flow (happy path)

1. User selects Translate mode and direction (EN→RU or RU→EN). Preset persists until changed.
2. User completes a single printed-word selection in a PDF/EPUB with a text layer.
3. Selection adapter emits normalized request: source/target languages + raw selected text + document/page identity + selection geometry in canonical page space.
4. Dictionary engine normalizes the lookup key (Unicode NFKC, case fold per language rules, strip edge punctuation). Exact key lookup against the installed offline pack.
5. On hit: panel shows source word, translation snapshot, direction, Offline indicator. Annotation repository upserts a mark for that location (same location → update, not duplicate). Overlay draws a dotted underline.
6. On miss: panel shows a truthful no-result state. No fabricated translation. No annotation mark.
7. Dismiss panel. Mark remains. In Translate mode, tap mark → reopen stored snapshot (no re-lookup required). Long-press → remove (or later edit). Leaving Translate mode restores normal pen/highlighter behavior.

## Runtime and language recommendation

### Preferred core: portable C or C++ library

**Why**

- Official reMarkable SDK documents C++ / Qt 6 Quick applications for RM2 and ships a `cortexa7hf-neon` cross toolchain for product code name `rm2` ([SDK docs](https://developer.remarkable.com/documentation/sdk), [Qt epaper guide](https://developer.remarkable.com/documentation/qt_epaper)).
- Community XOVI native extensions are loadable `.so` modules on ARM32 for rM1/rM2 ([asivery/rm-xovi-extensions](https://github.com/asivery/rm-xovi-extensions)).
- Low RAM/startup cost relative to a language runtime; straightforward no-network discipline; SQLite or a custom mmap index can be linked statically if needed.
- Desktop unit tests via host builds of the same core sources.

**UI adapter plane:** QML patched into `xochitl` via XOVI `qt-resource-rebuilder` and `.qmd` diffs ([qmldiff](https://github.com/asivery/qmldiff)). This is the only publicly demonstrated way to stay inside the native reader UI.

### Alternatives considered

| Option | Verdict |
|---|---|
| Pure QMD/QML only (no native `.so`) | Possible for UI chrome; weak for large bilingual indexes and strict offline packaging. Acceptable only if pack stays tiny and file I/O from QML is proven on-device. |
| C++ XOVI extension + thin QMD UI | Strong candidate once device build is known: dictionary/annotation in C++, panel/tool in QML, optional message-broker bridge. |
| Standalone Qt Quick app (stop `xochitl`) | Officially supported demo path, but **not** the product: leaves the native reader. Keep only as a last-resort research harness. |
| Node.js / Python / Electron | Not assumed available on RM2; heavy; reject for V1 runtime. |
| Rust core | Feasible with static linking and careful ARM32 toolchain work; more host friction than C/C++ with the official SDK. Revisit only if C/C++ proves inadequate. |

### Core ↔ UI boundary (contract sketch)

Portable types (names illustrative, not firmware symbols):

- `LookupRequest { sourceLang, targetLang, rawText }`
- `LookupResult { normalizedKey, senses[], attribution } | NotFound`
- `Annotation { id, documentId, pageId, rectCanonical, sourceWord, pair, translationSnapshot, version, timestamps }`
- `AnnotationStore` — `upsert`, `get`, `listForPage`, `delete`, `loadDocument`

The UI adapter owns stylus/toolbar events and rendering. The core never initiates network I/O.

## Offline / security model

- Runtime must not open sockets or call external translation APIs.
- Selected book text is never interpolated into a shell.
- Dictionary packs are prepared on a development machine and copied locally.
- Annotation files live in a dedicated, permission-restricted directory (exact path TBD on device), not inside `.pdf` / `.epub` / native notebook content.
- Uninstall/rollback must leave user documents intact.

## Simplest feasible path (proposed)

1. **Build the offline dictionary + annotation cores on desktop** (Tasks 02–04) against synthetic fixtures — no tablet required.
2. **Integrate via XOVI + qt-resource-rebuilder** once firmware is known (Task 06+):
   - Preferred UX: dedicated Translate toolbar control + direction submenu (product spec).
   - **Fallback A (publicly evidenced):** inject a Translate action into the existing text-selection popup (same class of hook used by community dictionary/translator mods). Direction preset can live in Settings or a small persistent control if a first-class toolbar tool cannot be verified.
   - **Fallback B:** desktop UI harness only until toolbar hooks are verified; no false hardware claims.
3. Keep LinkFromSelection-style **separate per-document overlay storage** as a research pattern for persistence — implement independently; do not copy GPL code into this project without an explicit license decision.

## Explicit non-claims

- No measured latency or RAM figures.
- No invented QML type names, hashes, or SDK version pins for Ruslan’s device.
- No assertion that a dedicated toolbar tool already exists as a stable public API.
- Community extensions are research references only (GPL-3.0 and similar); reTranslate remains an independent implementation.

## Evidence index

| Topic | URL |
|---|---|
| Official SDK / product code `rm2` | https://developer.remarkable.com/documentation/sdk |
| SDK ↔ software version matrix | https://developer.remarkable.com/links |
| Qt Quick on device (stops xochitl) | https://developer.remarkable.com/documentation/qt_epaper |
| RM2 product specs | https://support.remarkable.com/s/article/About-reMarkable-2 |
| XOVI + qt-resource-rebuilder | https://github.com/asivery/rm-xovi-extensions |
| QMD / qmldiff hashing | https://github.com/asivery/qmldiff |
| Selection + translator UI research | https://github.com/alefaraci/xovi-qmd-extensions |
| Toolbar / selection menu research | https://github.com/FouzR/xovi-extensions |
| Selection-menu dictionary (online) research | https://github.com/Verandi/RemarkableDictionary |
| FreeDict downloads | https://freedict.org/downloads/ |

Device-specific verification status lives in [firmware-compatibility.md](firmware-compatibility.md).
