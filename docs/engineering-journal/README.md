# Carnivores Remake — Engineering Journal

**Journal system:** Project-wide and subsystem-level  
**Established:** 2026-12-20  
**Time reference:** Asia/Hebron  
**Status:** Active

## Purpose

This journal is the dated engineering history of Carnivores Remake. It records what happened during development, what was observed, what was tested, what failed, how problems were investigated, what was learned, and what is planned next.

It is a companion to the specifications, roadmap and decision log. It does not replace them.

## Two connected journal levels

### 1. Project Journal

The project journal records matters that affect the project as a whole or cross subsystem boundaries: shared architecture, integration, project workflow, milestones, repository-level changes, and problems involving more than one engine.

- [Project Journal index](project/README.md)
- [Project entries by date](project/README.md#dated-entries)
- [Project incidents](project/incidents/README.md)
- [Project experiments](project/experiments/README.md)

### 2. Subsystem Journals

Each active engine or subsystem has its own journal. Its journal keeps the detailed technical record: focused investigations, local experiments, implementation notes, subsystem-specific bugs, debugging attempts and verification.

Current subsystem journals:

- [Audio Engine Journal](systems/audio-engine/README.md)

Future journals, such as Renderer Engine, Physics Engine and AI Engine, should be added when work on those systems becomes active. Do not create empty journals merely to reserve names.

## How the two levels work together

**Detailed technical record stays with its subsystem; project-wide record captures its wider impact.**

For example, an Audio Engine experiment belongs in the Audio Engine Journal. If its result changes the contract between Audio Engine and Physics Engine, the Project Journal should record the cross-engine impact and link to the detailed Audio entry.

Avoid copying entire records into multiple journals. Use links and concise summaries instead.

## Branches and integration

The repository uses separate Git branches for the stable project baseline and focused work in progress. Branches are independent histories; a commit on one branch does not automatically appear on another.

See [Branch Model and Integration Status](branch-model-and-integration-status.md) for the current branch roles, synchronization rules and dated integration snapshot.

## Record types

- **Daily/session entry:** chronological account of work, observations, completed tasks, blockers and next steps.
- **Incident:** a problem that deserves a stable reference, reproduction steps, investigation history and resolution record.
- **Experiment:** a deliberate test with a question or hypothesis, controlled procedure, observations and conclusion.
- **Correction/addendum:** a dated correction or later clarification that preserves the historical record.

Templates:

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
- Use the project's local time reference, Asia/Hebron, when a time is recorded.
- Keep one dated entry per journal scope and day. Add a clearly timestamped session section when multiple sessions occur on the same day.
- Distinguish the date an event occurred from the date it was documented.
- Mark reconstructed historical notes as **Retrospective** and identify their supporting source. Do not invent missing dates, steps or outcomes.
- Treat journal history as append-oriented. Do not silently rewrite an old account; add a dated correction or clarification that points to the original entry.
- Link relevant specification sections, issues, pull requests, commits, test artifacts and incident/experiment records.

## Reference identifiers

Use stable identifiers so entries can be cross-referenced:

| Record scope | Daily entry prefix | Incident prefix | Experiment prefix |
|---|---|---|---|
| Project | PJ | INC-PROJ | EXP-PROJ |
| Audio Engine | AEJ | INC-AUDIO | EXP-AUDIO |
| Renderer Engine | REJ | INC-RENDER | EXP-RENDER |
| Physics Engine | PEJ | INC-PHYSICS | EXP-PHYSICS |
| AI Engine | AIJ | INC-AI | EXP-AI |

A dated entry ID uses the prefix followed by the date, for example PJ-2026-12-20 or AEJ-2026-12-20. Number incident and experiment records sequentially within their scope, for example INC-AUDIO-0001.

## Public-repository safety

This repository is public. Never place passwords, access tokens, private keys, personal account data, private user information or other secrets in journal entries. Sanitize logs and diagnostic output before committing them.

## Current entries

- [Project — 2026-12-20](project/2026/12/2026-12-20.md)
- [Audio Engine — 2026-12-20](systems/audio-engine/2026/12/2026-12-20.md)

## Journal maintenance

When a work session ends, add or update the entry for that date and scope. Record the next intended step so work can resume without relying on chat history alone. When a cross-engine consequence appears, add a short Project Journal record and link the subsystem details.
