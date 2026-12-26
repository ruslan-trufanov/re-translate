# reTranslate — agent working agreement

This file is project-scoped: it applies only to development in this repository.

## Workflow

- Read README.md, docs/PRODUCT.md, docs/ROADMAP.md and the selected task before editing.
- Work only on the explicitly selected task. Do not implement future milestones, publish a remote repository, merge your own work or push unreviewed changes.
- Prefer one narrowly scoped branch and one reviewable change set per task (e.g. feat/02-offline-lookup). If local Git is not initialized, tell Ruslan and get the initial baseline reviewed first.
- Deliver small, working, testable increments. Use the simplest maintainable design; do not introduce a framework or dependency without justification.
- At the end of each task report: changed files, design decisions/tradeoffs, exact test commands and results, demo/reproduction steps, remaining risks, and what was NOT verified. Stop for review. Do not mark later tasks done.
- No hardware access or device changes without authorization. Never claim a desktop test is a tablet test.

## Requirements

- reMarkable 2, ARM32, memory-constrained, native xochitl integration; actual firmware and device assumptions must be verified.
- Offline by default and by design. Runtime must not initiate a network connection. No external translations, telemetry, analytics, LLMs or backend in V1.
- One printed source word at a time, EN→RU and RU→EN. Do not fabricate a translation on no-match. Additional language packs only after verifying licensing and coverage.
- Native pen/highlight behavior remains unchanged. Translation marks are distinct, local, removable and do not modify original PDF/EPUB or native notebook records.
- Keep firmware-dependent integration behind a narrowly defined adapter. Core dictionary and annotation logic should be testable on desktop and portable to target architecture. Do not assume a particular language/framework is already supported on RM2.
- Independent implementation; publicly available extensions are research references. Do not copy incompatible code; record all third-party licenses and satisfy dictionary data terms.

## Review gate

Acceptance criteria in the chosen task must be checked individually. Report failed or skipped checks as such. Ruslan approves the next stage; no autonomous expansion.

