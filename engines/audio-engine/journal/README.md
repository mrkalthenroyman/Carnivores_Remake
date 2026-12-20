# Audio Engine Journal

**Scope:** Audio Engine and its dedicated subsystems  
**Entry prefix:** AEJ  
**Status:** Active  
**Canonical location:** engines/audio-engine/journal/

## Purpose

This journal preserves the detailed chronological engineering history of Audio Engine: architecture investigations, acoustic-model experiments, source and receiver behavior, sound propagation, environment interactions, resource and runtime design, integration, diagnostics, bugs, failed attempts and verification.

The journal records what happened and what evidence was available at the time. It does not replace the Audio Engine specification, roadmap or formal decision log.

## Dated entries

- [AEJ-2026-12-20 — Creating and consolidating the Audio Engine Journal](2026/12/2026-12-20.md)
- [AEJ-2026-12-20 — Layered testing and evidence policy addendum](2026/12/2026-12-20.md#addendum--layered-testing-and-evidence-policy)
- [AEJ-2026-12-20 — Development environment foundation kickoff](2026/12/2026-12-20.md#addendum--development-environment-foundation-kickoff)

New entries are organized by year and month using YYYY/MM/YYYY-MM-DD.md.

## Audio Engine test records

- [Test-record index and policy](tests/README.md)

Execution checks and comprehensive test runs use TST-AUDIO identifiers. Experiments and defects remain in their dedicated experiment and incident indexes.

## Audio Engine incidents

- [Incident index and policy](incidents/README.md)

## Audio Engine experiments

- [Experiment index and policy](experiments/README.md)

## Related project documentation

- [Audio Engine specification](../specification.md)
- [Audio Engine documentation index](../docs/README.md)
- [Project Journal](../../../docs/engineering-journal/project/README.md)
- [Engineering Journal index](../../../docs/engineering-journal/README.md)
- [Branch and integration policy](../../../docs/engineering-journal/branch-model-and-integration-status.md)

## Scope guidance

Use this journal for Audio Engine-specific work, including acoustic propagation, source profiles, spatial audio, soundscape simulation, receiver perception, hearing variation, creature acoustic memory, audio events, DSP, resource management, device backends, performance, tests and Audio Engine diagnostics.

When an Audio Engine finding changes a shared contract, affects another engine or changes the overall project direction, add a concise cross-reference to the Project Journal and link the detailed record here.
