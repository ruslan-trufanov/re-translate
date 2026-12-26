# Firmware & compatibility matrix — Task 01

Status: research spike complete for review. **No hardware access was available during this task.** No installs, patches, service restarts, or deployments were performed.

## 1. Target evidence (this environment)

| Item | Result |
|---|---|
| reMarkable 2 physically reachable | **Not verified** — no USB endpoint / SSH session used |
| Software version (`Settings → Software`) | **Reported by Ruslan: `3.30.0.121`** (current). Earlier note `3.26.0.6` is obsolete. Re-confirm on the tablet used for Task 06 |
| OS release (`/etc/os-release`) | **Unknown** (SSH not run) |
| CPU arch (`uname -m` / `cpuinfo`) | **Unknown on device**; public RM2 hardware is ARMv7 / Cortex-A7 |
| XOVI already installed | **Unknown** |
| Matching SDK downloaded | **Not present** in this workspace |
| Public SDK row for this build | As of Task 01 research, [developer links](https://developer.remarkable.com/links) listed SDKs through **`3.29.1.0`** for `rm2` — **no `3.30.0.121` row observed then**. Treat matching SDK / community QMD ports for 3.30 as **unverified / possible blocker** until the links page or device tooling confirms support |

Authorized desktop observation only: a reMarkable Desktop app container path exists on the Mac (`com.remarkable.desktop`). That is **not** tablet firmware evidence and was not used for any device operation.

### Exact information still required from Ruslan (read-only)

Collect on the tablet **without changing anything**:

1. **Model confirmation** — reMarkable 2 (product code `rm2` in SDK naming).
2. **Full software build** — `Settings → Software` (e.g. `3.xx.y.z`).
3. **OS image version** — via USB SSH if already enabled: `grep ^VERSION= /etc/os-release` and `uname -a`.
4. **Architecture confirmation** — `uname -m` (expect `armv7l` on RM2 per public device dumps; do not assume).
5. **Access method** — USB IP `10.11.99.1` vs Wi-Fi; whether SSH/root is already available. Official docs note there is currently **no** “developer mode” concept for reMarkable 1/2 (unlike Paper Pro).
6. **Matching SDK** — from [developer.remarkable.com/links](https://developer.remarkable.com/links), pick the `rm2` row whose software version matches the device. Installer names ending in `aarch64` / `x86_64` refer to the **host** that runs the toolchain, not the tablet CPU. RM2 cross env documented publicly uses `environment-setup-cortexa7hf-neon-remarkable-linux-gnueabi`.
7. **Whether XOVI / qt-resource-rebuilder is already present** — list `/home/root/xovi` only if SSH already exists; do not install.

Until items 1–3 are known, firmware-specific QMD hashes and symbol paths cannot be verified for *this* device.

## 2. Public hardware / platform facts (not device-verified)

| Fact | Status | Source |
|---|---|---|
| RM2: dual-core 1.2 GHz ARM, 1 GB RAM, 8 GB storage | Public product claim | [About reMarkable 2](https://support.remarkable.com/s/article/About-reMarkable-2) |
| RM2 SoC class: i.MX7 Dual, ARMv7 (`armv7l`) | Community device dumps | e.g. [wiki.simon.tf/hardware/remarkable2](https://wiki.simon.tf/hardware/remarkable2/) |
| Official graphical apps: Qt Quick / Qt 6, epaper QPA | Verified docs | [Qt epaper guide](https://developer.remarkable.com/documentation/qt_epaper) |
| Per-product SDKs; RM2 code name `rm2` | Verified docs | [SDK](https://developer.remarkable.com/documentation/sdk) |
| SDKs published for software lines including 3.22–3.29 | Verified listing | [Links](https://developer.remarkable.com/links) |

## 3. Native integration research (selection & toolbar)

### Verified (from public repos/docs — not copied)

| Claim | Evidence |
|---|---|
| `xochitl` UI can be patched at runtime with `.qmd` diffs via XOVI `qt-resource-rebuilder` | [rm-xovi-extensions README](https://github.com/asivery/rm-xovi-extensions); [qmldiff](https://github.com/asivery/qmldiff) |
| `.qmd` files for recent OS lines are shipped **per software major** (`3.22` … `3.29`) because UI resources change | [alefaraci/xovi-qmd-extensions](https://github.com/alefaraci/xovi-qmd-extensions) |
| Text selection in PDF/EPUB can drive a bottom panel / selection-menu actions in community mods | alefaraci `dictionaryWikiTranslator`; [Verandi/RemarkableDictionary](https://github.com/Verandi/RemarkableDictionary) |
| Persistent page overlays with separate storage and tap/long-press UX exist as a community pattern (`LinkFromSelection`) | alefaraci README (PDF/Notebook/EPUB; per-document folder storage) |
| Toolbar-adjacent QMD mods exist (collapse toolbar, tool readout) | alefaraci `collapseToolbarOnOpen`, `toolbarTool` (latter noted only up to 3.27); [FouzR/xovi-extensions](https://github.com/FouzR/xovi-extensions) |
| QMD identifiers are often **hashed**; a device-built hashtab is required; wrong/outdated hashes break `xochitl` | qmldiff docs; Verandi 3.28/3.29 upgrade notes |
| Selection handler QML resource was renamed around 3.29 (`GlyphSelectionHandler.qml` → `PdfTextSelectionHandler.qml`) per community port notes | Verandi README (research claim; not verified on our device) |
| XOVI for rM1/rM2 ships as **arm32**; Paper Pro family as aarch64 | asivery install README |
| XOVI is designed as **tethered**: reboot returns to stock unless a separate starter is used; authors warn against untethered systemd edits on encrypted devices | asivery README |

### Hypotheses (plausible, unproven for reTranslate)

| Hypothesis | Why |
|---|---|
| A dedicated Translate **toolbar tool** + submenu can be inserted with QMD on the exact build | Product desire; toolbar chrome has been patched by others, but a first-class new tool matching pens is not a documented stable API |
| Selection-completion can fire a lookup automatically (no extra confirmation) once Translate mode is active | Product UX; community flows often require a selection-menu button tap — may need an intermediate UX if auto-fire is blocked |
| Canonical page coordinates + document UUID are obtainable from the same selection path used by overlay mods | LinkFromSelection and annotation goals align; exact property names are firmware-private |
| Offline dictionary I/O from QML alone is enough for V1 pack size | Possible for modest indexes; large packs may need a native helper `.so` |

### Unknowns / blockers

| Unknown | Impact |
|---|---|
| Exact software build on Ruslan’s RM2 | **Blocker** for any QMD that must match hashed resources |
| Whether printed-text selection is enabled/stable for the user’s PDFs/EPUBs | Blocker for word capture without OCR (OCR is out of scope) |
| Whether a new toolbar tool can be added without breaking pen tools | Blocks preferred UX; Fallback A still viable |
| Safe local path conventions for annotation/dict packs under root | Packaging (Task 09) |
| Memory headroom with dictionary resident + overlays | Performance gate (Task 07) — measure later, do not invent numbers |

## 4. Assumption table

| Dependency / assumption | Status | Notes |
|---|---|---|
| Device is reMarkable 2 | **Unverified** | Required product scope |
| Firmware build known and pinned | **Unverified / blocker** for Task 06 |
| ARM32 (`cortexa7hf`) target | **Publicly expected**; **unverified** on device | Confirm with `uname` |
| Official `rm2` SDK matching software version | **Unverified** | Download only after version known |
| SSH access over USB already possible | **Unverified** | Needed for read-only inventory and later approved tests |
| XOVI + qt-resource-rebuilder compatible with that build | **Unverified** | Community support exists for 3.27–3.29 lines; still per-device |
| Native text selection yields selectable printed words | **Unverified** | Image-only scans unsupported (product non-goal) |
| Dedicated Translate toolbar insertion | **Unverified** | Prefer; not required for first on-device spike |
| Selection-menu injection path | **Publicly demonstrated** elsewhere; **unverified** for our code | Fallback A |
| Runtime can stay offline | **Design requirement** | Enforce in core; audit adapters |
| FreeDict eng-rus / rus-eng usable under CC BY-SA | **License text observed**; pack not imported | See §5 — confirm at import (Task 03) |
| Page identity stable across zoom/rotation | **Hypothesis** | Validate Task 08 |
| EPUB reflow keeps marks aligned | **Unverified / high risk** | Document limits explicitly |
| Node.js available on tablet | **Rejected assumption** | Do not plan on it |
| Copying community GPL QMD as our product | **Rejected** | Research only unless license strategy approved |

## 5. Dictionary data (FreeDict) — research only, no import

| Pack | Public version observed | Headwords (publisher claim) | License signal |
|---|---|---|---|
| English→Russian | FreeDict+WikDict **2026.12.07** | 64 670 | TEI header: **CC BY-SA 4.0** — [eng-rus.tei](https://download.freedict.org/generated/eng-rus/eng-rus.tei) |
| Russian→English | FreeDict+WikDict **2026.12.07** | 42 779 | TEI header: **CC BY-SA 4.0** — [rus-eng.tei](https://download.freedict.org/generated/rus-eng/rus-eng.tei) |

Downloads hub: https://freedict.org/downloads/

**Caveats for Task 03 (do not resolve here):**

- Accompanying `COPYING` files and older Debian packaging metadata have historically referenced CC BY-SA 3.x for some FreeDict trees; the **current WikDict TEI headers** state 4.0. Re-read the exact files at import time and record attribution + ShareAlike obligations in a license manifest.
- Coverage and morphology are imperfect; V1 must show truthful no-match rather than inventing senses.
- Proposed local representation (for later tasks): build-time conversion from TEI/dictd into a compact offline index (SQLite **or** sorted key table + payloads). Runtime: NFKC normalize, language-aware case fold, strip edge punctuation, exact key lookup; optional later inflection expansion — never silent guess on miss.
- **No licensed dictionary data was downloaded into this repository for Task 01.**

## 6. Annotation & coordinate strategy (outline)

Store annotations in a **separate local repository**, keyed by:

- Document UUID (reMarkable content id)
- Stable page identity if the reader exposes one; otherwise document the fallback (page index) and its failure modes
- Geometry in **canonical page coordinates** (not screen pixels): origin and axis convention TBD from on-device inspection
- Source word, language pair, translation snapshot, unique annotation id, schema version, timestamps

Rules:

- Same word at two locations → two marks.
- Repeat selection of the same location → upsert, do not duplicate.
- Zoom/rotation must not shift marks if coordinates are page-canonical (validate later).
- EPUB reflow / font changes may invalidate geometry — treat as known limitation until proven.
- Missing text layer → no selection → no mark (no OCR).
- Native PDF/EPUB/notebook files remain untouched; deleting the document should ideally orphan-clean our side store (policy TBD).

Research reference: LinkFromSelection stores links per document folder, tap to activate, long-press to edit/delete, survives restart — useful UX/storage ideas, not code to copy.

## 7. Reversible device validation sequence (do **not** execute yet)

Every step below requires **explicit authorization** from Ruslan before running. Prefer a disposable test document.

### Phase R0 — Read-only inventory (lowest risk)

Authorize: USB connect + SSH login + read commands only.

1. Record software version, `os-release`, `uname -a`, free disk/RAM.
2. Confirm no unexpected modification state; note if XOVI already exists.
3. Do **not** copy files onto the device, do not restart services.

### Phase R1 — Backup before any write

Authorize: backup only.

1. Full backup of `/home/root` user documents (and any existing `/home/root/xovi` if present) to the development machine.
2. Confirm backup integrity (listing + spot checksums).
3. Note recovery docs for the user’s firmware line.

### Phase R2 — Tethered XOVI bring-up (still reversible by reboot)

Authorize: install XOVI as **tethered** only (authors warn against untethered boot hooks).

1. Install matching arm32 XOVI + qt-resource-rebuilder for the recorded build.
2. Run hashtab rebuild **only** when authorized (restarts `xochitl`).
3. Verify stock reading still works; if not, `xovi/stock` or reboot to leave tethered mods.

### Phase R3 — Minimal UI probe

Authorize: one disposable `.qmd` or harness with rollback plan.

1. Prefer Fallback A: selection-menu Translate stub that shows selected text offline (no network).
2. Confirm pens/highlighter unchanged when Translate mode off.
3. Remove the probe file; restart or reboot; confirm clean.

### Phase R4 — Dictionary + marks (later tasks)

Only after R3 succeeds and architecture approval.

### Rollback summary

| Situation | Action |
|---|---|
| Tethered XOVI misbehaving | `xovi/stock` and/or reboot → stock UI |
| Bad `.qmd` | Remove file from `qt-resource-rebuilder` exthome; rebuild hashtab if needed; restart |
| Broader breakage | Restore backup; reMarkable recovery procedures for the firmware line |
| Emergency reboot loops | Follow community recovery; avoid editing root systemd untethered |

### What always needs explicit authorization

- Any SSH write, `scp` onto device, package install, hashtab rebuild
- Any `systemctl restart xochitl` / `xovi/start` / firmware change / downgrade
- Enabling Wi-Fi for non-test reasons during offline validation (offline tests should keep Wi-Fi off)
- Installing Vellum/XOVI starters that change boot behavior

## 8. Simplest path vs fallbacks

| Path | When |
|---|---|
| **Primary:** desktop cores now; later XOVI QMD + optional C++ helper for dedicated Translate tool | After firmware known and toolbar insertion verified |
| **Fallback A:** selection-popup Translate action (publicly evidenced pattern) + offline core | If dedicated toolbar tool cannot be verified |
| **Fallback B:** desktop UI harness only (Task 05) until device spike approved | If SSH/XOVI blocked or firmware unsupported |
| **Not a product path:** standalone Qt app replacing `xochitl` | Research/SDK learning only |

## 9. What was NOT verified

- This tablet’s firmware, arch string, or SDK match
- Actual selection APIs or toolbar insertion on any live device
- Dictionary memory footprint or lookup latency
- Annotation stability under zoom, rotation, reflow, page delete
- Installer/uninstall impact on user files
- Any performance number

Task 01 produced documentation only.
