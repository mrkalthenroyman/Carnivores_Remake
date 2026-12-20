# Engines

This directory contains the project engines. Each engine owns its specifications, design documents, subsystem journal, source code, public interfaces, engine-specific assets/configuration and focused tests.

## Active documented engines

- [Audio Engine](audio-engine/README.md) — architecture and planning documentation are established; runtime implementation is not yet claimed.

## Future engines

Renderer Engine, Physics Engine, AI Engine and other engines should receive their own directory when their design or implementation work becomes active. Do not create placeholder engine directories without useful owned content.

## Ownership boundary

An engine directory is the canonical home for files owned by that engine. Cross-engine contracts, shared utilities and common data models belong under the project-level shared directory. Integration tests that validate multiple engines belong under the project-level tests directory; tests owned by one engine belong inside that engine's directory.

Do not keep a second long-lived copy of an engine's documentation or source in another path or branch.
