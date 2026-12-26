# Delivery roadmap — reTranslate

**Goal:** one small reviewable deliverable at a time. No automatic merge or device modification. Every stage ends with an explicit check by Ruslan. Tasks are ordered so independent core work can move while a firmware spike is blocked, but no unverified integration is presented as working.

| ID | Scope | What Ruslan can review | Acceptance gate | Status |
|---|---|---|---|---|
| 00 | Project baseline | README, product scope, original prompt, UI concept and roadmap | User approves plan | Ready for review |
| 01 | Firmware/architecture spike | Evidence-backed architecture, verified selection/toolbar hooks, target/toolchain matrix; explicit unanswered questions | No invented symbols; concrete device validation/rollback plan; no writes | Ready for review |
| 02 | Offline dictionary core | CLI/demo with synthetic EN↔RU fixtures and tests; data format and normalized lookup | Offline exact lookup, inflections strategy, no-match, Unicode/punctuation; chosen runtime viable for ARM32 | Ready for review |
| 03 | Real dictionary pack | Reproducible local EN↔RU dictionary importer or licensed prepared data, provenance and license manifest | Verified source licenses; sample coverage, deterministic rebuild, data-size and memory estimates | Pending |
| 04 | Annotation repository | Standalone core with save/load/delete and two distinct repeated-word locations | Atomic persistence/recovery, stable identifiers, no duplication, restart tests; native documents unchanged | Pending |
| 05 | Desktop UI + interaction | Minimal simulated page with Translate toolbar, preset menu and bottom panel | Real selection/dismiss/reopen behavior in harness, no network, no false hardware claims | Pending |
| 06 | Device integration spike | Minimal custom toolbar icon + selection callback on supported firmware | Approved backup/rollback; successful test on a disposable document; normal pen behavior preserved | Pending |
| 07 | End-to-end on-device lookup | Connect selection adapter → local dictionary → panel | Wi-Fi off; single-word lookups; no-match; measured latency/RAM; no regression in reading | Pending |
| 08 | Persistent on-device marks | Dotted underline + tap reopen + remove | Multiple locations, navigation, zoom/rotation, restart and delete; native files intact | Pending |
| 09 | Package & recovery | Install/uninstall package for exactly tested firmware, documentation, compatibility policy | Clean install/removal and recovery validated with approval; offline runtime; license manifest | Pending |
| 10 | Beta validation | Short demo and small feedback cohort; optional monetization hypothesis | Validate repeat personal use and support burden; no automatic publication or charging | Backlog |

## Definition of Done (every task)
- Single task only; reviewable local diff or branch, no unrelated changes.
- Clear test commands, results (including failed/skipped checks), files and rationale.
- Manual demo or reproduction steps. Explicit distinction between host and target tests.
- No unsupported capabilities or invisible writes. No secret, paid API or accidental network dependency.
- Update only completed task's status after acceptance; do not merge automatically.

## Review checkpoints
After task 01 approve architecture and compatibility assumptions; after 02–04 review core logic and unit tests; after 05 review visual flow; before 06 authorize any physical tablet changes and rollback plan; after 07–08 review actual use on device; after 09 review packaging and licensing.

## Recommended roles
Ruslan — owner, approves design/diffs and device operations.
Dot — scope, roadmap, acceptance checks and independent review.
Codex or Cursor — one task implementation at a time; avoid paying two agents to implement the same code.

