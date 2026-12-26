# Prior art and research links

These are external technical references, not vendored code. Check current versions, licenses, firmware and actual device before using them.

- [Dictionary/Wiki/Translator mod](https://github.com/alefaraci/xovi-qmd-extensions#dictionary); [3.29 source](https://github.com/alefaraci/xovi-qmd-extensions/blob/main/3.29/dictionaryWikiTranslator.qmd) — existing text selection callback and online translation; QMD patches are firmware-specific. Repository states GPL-3.0-only.
- [LinkFromSelection](https://github.com/alefaraci/xovi-qmd-extensions#linkfromselection) — page overlays and separate persistent link records; investigate mechanisms independently.
- [XOVI infrastructure](https://github.com/asivery/rm-xovi-extensions) — verify matching device/firmware and dependencies.
- [Toolbar extensions](https://github.com/FouzR/xovi-extensions) — custom tool panel examples.
- [Paper Pro toolbar experiment](https://github.com/MaximeRivest/remarkable-experiments) — not proof of RM2 compatibility.
- [Official SDK docs](https://developer.remarkable.com/documentation/sdk) and [RM2 specs](https://support.remarkable.com/s/article/About-reMarkable-2).
- [FreeDict](https://freedict.org/downloads/) — bilingual data; verify each source dictionary license before distribution. No third-party data included in this baseline.
- [KOReader](https://github.com/koreader/koreader) — alternative reader with offline dictionaries. Our product aims to preserve the native reading experience.

## Unresolved (after Task 01 docs)
Still need on-device: exact `xochitl`/software build, arch confirmation, SSH access state, matching `rm2` SDK. Still open for later tasks: dictionary morphology/coverage after licensed import, annotation geometry under reflow, distribution/licensing strategy for packaging, measured installer/rollback. See [firmware-compatibility.md](firmware-compatibility.md) and [architecture.md](architecture.md).

The included UI image is a design mockup, not an actual screen capture or a running app.

