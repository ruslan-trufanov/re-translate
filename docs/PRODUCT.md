# Product specification — V1

## Problem
Reading an English book on a reMarkable 2 is interrupted every time the user looks up an unfamiliar word on another device. Existing native-reader extensions provide dictionary panels or web translation; the goal here is a dedicated translation interaction, offline bilingual lookup and persistent, reopenable page annotations, without exiting the document.

## Required user flow
1. Tap a dedicated Translate icon in the toolbar. Choose EN→RU or RU→EN from its submenu; selected direction stays active until changed.
2. Drag the stylus across one selectable printed word in a PDF or EPUB.
3. On selection completion, display the original word and translation in a compact bottom sheet (~20% screen height), with direction, Offline indicator and close action. If no match, show a truthful no-result state.
4. Close by tapping off the panel or its close icon. A subtle dotted underline remains on the page for successful lookups.
5. In Translate mode, tap the mark to reopen the saved translation without a lookup; long-press to remove or edit the annotation. Switching to standard pen/highlighter restores normal behavior.
6. Multiple independent marks on the same page persist after document close and reboot. Page identity and normalized coordinates must survive view zoom/rotation and ordinary navigation; validate behavior for page reflow and moved/deleted pages and explicitly document limits.

## Data model (conceptual, not locked)
A lookup accepts source language, target language and selected word. The returned result records normalized lookup key, senses and source attribution. An annotation carries document UUID, stable page identity if exposed, geometry in canonical page coordinates, source word, language pair, translation snapshot, unique ID and version/timestamps. Avoid duplicate marks on repeated selection; distinguish the same word appearing at two different locations. Use a separate local store, not an edit to the reader's native document files.

## Non-goals
Arbitrary sentences or paragraphs; server; OCR of image-only scans; cloud sync; exporting quotes or vocabulary/Anki; AI model; paid billing; native ink generation; support for every device and firmware.

## Security
Runtime has no network calls. No credentials or personal data collection. No command injection from book content; no shell interpolation of selected text. Local store should be permission-restricted and failure-safe; export/backups and uninstall behavior must not damage user files. No unverified binary or package installs. Never change actual device without approval.

## Validation
The user must be able to read an actual locally available PDF/EPUB with Wi-Fi disabled and translate a supported single word, close/reopen marks, and return to normal pens. Hardware compatibility and performance are not proven until measured on the exact firmware/model. No commercialization before UX and installation are validated.

