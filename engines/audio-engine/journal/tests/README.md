# Audio Engine Test Records

**Scope:** reproducible build/execution verification and formal Audio Engine qualification  
**Record prefix:** TST-AUDIO  
**Status:** Policy established; no test records created yet  
**Canonical location:** engines/audio-engine/journal/tests/

## Purpose

This directory stores durable records of actual build/run checks, focused component verification, and the comprehensive Audio Engine qualification campaign. It does not replace the concise current status in [04 — Project Status and Engineering Log](../../docs/04-status-and-decision-log.md) or the chronological Audio Engine Journal.

## Test-record index

No execution or formal test records have been created yet. The policy document is not evidence that a test was run.

## Record identifiers

Assign sequential identifiers such as `TST-AUDIO-0001`. Do not reuse an identifier, even when the run fails or is inconclusive. A retest receives a new record and links to the original.

Use the [test-record template](test-record-template.md) for each recorded run. For a large `1.0.0-rc1` qualification campaign, create a parent campaign record and separate linked records for suites or platform/configuration combinations when that improves traceability.

## What belongs here

- Layer 3 build and execution verification after an artifact can be run.
- Focused unit or component checks where the result must be reproducible.
- Layer 4 integrated system, integration, regression, performance, stress, compatibility and reference-scene results.
- Retests after corrections, linked to the original failure.

Do not store source-code review notes as successful runtime tests. Deliberate exploratory experiments belong in [experiments](../experiments/README.md); defect investigations belong in [incidents](../incidents/README.md).

## Minimum recording rules

Every record states its scope and category, source commit, toolchain and build configuration, OS/device/backend, inputs and procedure, expected and actual results, outcome, evidence location, limitations, linked defects and any retest.

Use only these result states: Pass, Fail, Blocked, Inconclusive, Not Run, or Not Applicable. Preserve failed runs and append later repair/retest records rather than replacing history.

## Related policy

- [Testing and Verification Strategy](../../docs/23-testing-strategy-and-evidence.md)
- [Roadmap and Workflow](../../docs/03-roadmap-and-workflow.md)
- [Project Status and Engineering Log](../../docs/04-status-and-decision-log.md)
- [Audio Engine Journal](../README.md)
