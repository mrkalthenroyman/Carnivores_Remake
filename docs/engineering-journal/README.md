# Carnivores Remake — Project Engineering Journal

**Journal system:** Project-wide and subsystem-level  
**Established:** 2026-12-20  
**Time reference:** Asia/Hebron  
**Status:** Active

## Purpose

This is the dated project-wide engineering history. It records project milestones, cross-engine work, shared architecture, integration, repository structure, project workflow and issues that affect multiple subsystems.

It is a companion to specifications, roadmaps and decision logs. It does not replace them.

## Project Journal

- [Project Journal index](project/README.md)
- [Project entries by date](project/README.md#dated-entries)
- [Project incidents](project/incidents/README.md)
- [Project experiments](project/experiments/README.md)

## Engine journals

An engine journal lives inside its owning engine directory so that engine-specific documentation and history share one canonical location.

- [Audio Engine Journal](../../engines/audio-engine/journal/README.md)

Future engine journals will be linked here when the corresponding engine becomes active. Do not keep a second copy of an engine journal under this project-wide directory.

## Branch and integration policy

- [Branch Model and Integration Status](branch-model-and-integration-status.md)

## Shared record templates

- [Daily entry template](templates/daily-entry-template.md)
- [Incident template](templates/incident-template.md)
- [Experiment template](templates/experiment-template.md)

## Evidence and status language

Keep these categories distinct:

- **Observed:** directly seen or measured.
- **Reported:** stated by a person or external source, but not independently reproduced here.
- **Hypothesis:** a possible explanation that still needs testing.
- **Inferred:** a conclusion drawn from available evidence, with uncertainty stated.
- **Verified:** supported by a repeatable test or a sufficiently strong, traceable source.
- **Decision:** an explicitly adopted project choice.
- **Planned:** intended work that has not yet been completed.

Never present a hypothesis as a verified result. Record failed attempts as well as successful ones.

## Chronology and corrections

- Use ISO dates: YYYY-MM-DD.
- Use Asia/Hebron as the project-local time reference when a time is recorded.
- Distinguish the date an event occurred from the date it was documented.
- Mark reconstructed historical notes as **Retrospective** and identify their sources.
- Treat journal history as append-oriented; add dated corrections instead of silently rewriting old accounts.
- Do not place secrets, credentials or personal/private data in this public repository.

## Current project entries

- [PJ-2026-12-20 — Engineering journal and repository consolidation](project/2026/12/2026-12-20.md)

## Journal maintenance

Record project-wide consequences in this journal. Keep detailed subsystem investigations in the owning engine journal and link them here when they affect shared architecture or integration.
