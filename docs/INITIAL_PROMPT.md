# Initial broad prompt (historical)

The following prompt was sent before the decision to split work into small reviewable milestones. It is preserved as context; execute only the task selected by Ruslan.

# reTranslate — Phase 1: Technical Feasibility & Offline POC

Role: You are a senior embedded Linux and Qt/QML engineer. I am a senior full-stack TypeScript engineer and will review your architectural decisions.

## Project context
We are building reTranslate, an independent offline translation tool integrated into the native reMarkable 2 reading interface (xochitl), not a separate ebook reader. The product must remain useful without Internet access. We do not want to clone the existing dictionary-wiki-translator extension.

## Target user experience
1. Add a dedicated Translate tool to the native toolbar, visually consistent with existing pens.
2. Its submenu contains persistent translation direction presets: EN→RU and RU→EN. Support additional language packs later; EN↔UK is optional once suitable licensed data is verified.
3. After choosing a direction, the user selects a single printed word with the stylus in a PDF or EPUB.
4. On selection completion, immediately show a compact bottom panel with the word, translation and an Offline indicator. No additional confirmation tap.
5. Closing the panel leaves a subtle dotted underline on the selected word. Tapping this annotation in Translate mode reopens the saved translation. Long-press offers deletion.
6. Translations and annotations survive page navigation, closing the document and reboot. Ordinary pen and highlight functionality remains unchanged.

## Scope and constraints
- reMarkable 2 only initially: ARM32, dual-core 1.2 GHz, 1 GB RAM.
- Single words only. No arbitrary sentence translation, LLMs, cloud APIs, OCR, vocabulary training, export, accounts, backend or subscriptions in v1.
- Do not modify the original PDF/EPUB or native notebook data format for the first POC. Prefer a safe extension overlay and separate local persistent storage.
- No telemetry or network requests at runtime. Dictionary packages can be prepared on a development computer and installed locally.
- We want our own implementation. Treat existing projects as technical research, not code to copy. Document licenses, dependencies and commercial distribution constraints, including dictionary data licenses. Do not incorporate incompatible code or data.
- Never install, patch, downgrade, restart system services or otherwise change an actual reMarkable device without my explicit approval. Do not invent hardware test results.

## Research references
- Existing translation extension and selection flow: https://github.com/alefaraci/xovi-qmd-extensions
- XOVI modules and QML extension infrastructure: https://github.com/asivery/rm-xovi-extensions
- Existing toolbar customization: https://github.com/FouzR/xovi-extensions
- Reference for persistent anchored page overlays: LinkFromSelection in the first repository.
- Official reMarkable SDK documentation: https://developer.remarkable.com/documentation/sdk
- Bilingual dictionary data: https://freedict.org/downloads/

## Phase 1 deliverables
1. Inspect the repository and available target firmware details. Identify precisely what is required to add a toolbar control and receive a completed text selection on reMarkable 2. Verify compatibility with the firmware; if the device or exact build is unavailable, explicitly identify the blocker.
2. Write docs/architecture.md with a proposed design separating firmware-specific UI integration, selection adapter, translation engine, dictionary storage, annotation repository and overlay rendering. Choose the simplest appropriate language/runtime for ARM32. Explain why and document alternatives. Do not assume Node.js runs on the tablet.
3. Implement a small, independent runnable offline dictionary POC with synthetic bilingual fixtures, normalized Unicode lookup, explicit source/target pair, not-found handling and automated tests. Assess indexed local dictionary storage (e.g. SQLite) and morphology; do not bundle unverified data.
4. Implement and test a local annotation data model using document ID, stable page ID, page-relative geometry, original word, language pair and translated value. Ensure multiple annotations on one page, deletion, persistence and repeat lookup are supported. Keep coordinates independent of zoom and screen orientation.
5. Prepare a minimal firmware-specific UI POC only where the required symbols and interfaces are verifiable. Otherwise provide an exact hardware-validation plan and an unambiguous list of missing inputs. Do not hardcode invented QML hashes or APIs.
6. Provide README.md with build/test instructions, architecture constraints, offline security model, rollback strategy and known limitations.

## Acceptance criteria
- Offline lookup works against fixtures with all network access disabled.
- Multiple words can be saved and independently reopened without duplication or modifying native documents.
- Normal reading/annotation behavior is preserved by design.
- Tests pass on the development environment; clearly distinguish actual hardware verification from desktop-only testing.
- The next step is small and executable. Do not overengineer or build a full SaaS. Stop before modifying the physical device and report the exact firmware/device access needed for phase 2.

Start by investigating feasibility and documenting assumptions, then implement the reversible local POC. At the end, summarize changed files, tests, blockers and next steps.

