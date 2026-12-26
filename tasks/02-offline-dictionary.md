# Task 02 — Offline dictionary core

**Status:** ready for review

Assignment: work on **Task 02 only**. Do not import real FreeDict data, do not touch the device, do not implement annotations or UI.

## Objective
Deliver a desktop-testable offline dictionary engine with synthetic EN↔RU / RU→EN fixtures, normalized lookup, explicit no-match, and a documented inflection strategy. Reviewable output: core library, CLI demo, tests, format notes.

## Acceptance criteria
- Offline exact lookup for both directions against synthetic fixtures.
- Unicode/punctuation normalization of the selected word before lookup.
- Inflections strategy documented and exercised (aliases → lemma; no invented senses).
- Truthful no-match when the key is absent.
- Chosen runtime viable for later ARM32 port (portable C++17, no Node/network).
- Exact test commands and results reported; stop for Ruslan’s review.
