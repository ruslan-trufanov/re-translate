# Task 01 — Firmware and architecture feasibility spike

**Status:** ready for review

Assignment for one agent turn: work on **Task 01 only**. Do not implement the app or modify the device. Read AGENTS.md, docs/PRODUCT.md, docs/ROADMAP.md and docs/INITIAL_PROMPT.md.

## Objective
Establish the realistic integration path before committing to a firmware adapter or runtime. Reviewable output: docs/architecture.md and docs/firmware-compatibility.md, no application code.

## Tasks
- Verify available target device/build metadata through authorized, read-only means only. If no tablet access, record the exact information needed: model, full firmware build, device architecture, access method, matching SDK.
- Research native selection completion and toolbar-control insertion on the exact build if available. Inspect public references (QMD/XOVI translator, toolbar and LinkFromSelection) for mechanisms and constraints; distinguish verified facts, hypotheses and unknowns. Do not copy code or invent proprietary symbols.
- Compare minimal C++/Qt service vs other demonstrably supported native runtimes; consider ARM32 cross-compilation, memory, no-network guarantees, file permissions and startup costs. Recommend a core and UI-adapter boundary.
- Evaluate FreeDict EN↔RU data source and license, local offline dictionary representation, Unicode normalization, form lookup and no-result behavior. Do not import real licensed data yet.
- Outline an annotation storage and canonical-coordinate strategy; risks include reflow, page identity, zoom, offset and text-layer availability.
- Define a reversible physical device validation sequence, including backups and roll-back, but do not execute on hardware. Explain exactly what needs explicit authorization.
- Update Task 01 status only to "ready for review" once docs are finished.

## Acceptance criteria
- Architecture diagram or module boundaries and data flow; target evidence and URLs.
- A table of each dependency/firmware assumption: verified / unverified / blocker.
- The simplest feasible path is proposed, with at least one fallback if native toolbar hooks cannot be verified.
- No hardware or deployment changes, no fictitious SDK or hash numbers, no invented performance.
- A short review summary with changed files and next smallest actionable task. Stop for Ruslan's review.

