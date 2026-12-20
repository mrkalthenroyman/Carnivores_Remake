# Audio Engine

**Document ID:** CRE-AUDIO-001  
**Current specification version:** 2.3.0  
**Status:** Architecture documented; initial development/build foundation in progress  
**Implementation status:** Runtime implementation is not established by these documents

## Canonical contents

This directory is the single permanent home for Audio Engine material in the repository.

- [Technical Design Specification](specification.md) — main architecture and system contract.
- [Documentation Index](docs/README.md) — index of the 24 supporting design documents.
- [Development Environment and Executable Foundation Plan](docs/24-development-environment-and-executable-foundation.md) — Windows-first toolchain recommendation, CMake/Ninja build plan, source layout and runtime foundation.
- [Audio Engine Journal](journal/README.md) — dated technical history, investigations, experiments, incidents and lessons.

## Intended ownership

As implementation begins, this directory may also contain engine-owned source, public headers, engine-specific tests, test assets, data schemas, configuration examples and build definitions. Add these paths when they contain real content; avoid empty placeholder directories.

Audio Engine owns audio runtime, resources, rendering and mixing, acoustic propagation, spatial processing, soundscapes, audio events, DSP and acoustic information production. It does not own world geometry, authoritative physical state, creature memory or AI decisions. It supplies defined information and interfaces to their owning systems.

## Project-wide links

- [Project Journal](../../docs/engineering-journal/project/README.md)
- [Engineering Journal Index](../../docs/engineering-journal/README.md)
- [Shared system contracts](../../shared/README.md) — includes the [Shared Platform Layer](../../shared/platform/README.md).
- [Repository engine map](../README.md)

## Documentation rule

Keep Audio Engine-specific details here. If a result changes a cross-engine contract or the direction of the whole project, summarize the impact in the Project Journal and link to the detailed Audio Engine record. Do not duplicate the full record.
