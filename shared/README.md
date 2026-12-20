# Shared

This directory is the single ownership location for code, interfaces, schemas, utilities and data contracts intentionally shared by multiple engines or project tools.

## Platform abstraction architecture

- [Shared Platform Layer — Architecture and Target Matrix](platform/README.md) is the authoritative project-wide contract for one source tree, build-time OS/ABI selection, shared platform services, runtime capabilities and support maturity.
- Platform-neutral services used by multiple consumers belong here. Engine-specific device APIs and backends remain owned by their engines.

## What belongs here

- Cross-engine interfaces and versioned contracts.
- Common foundational types and utilities with multiple consumers.
- Shared world-data definitions and ownership-neutral schemas.
- Common platform abstraction where more than one engine needs it.

## What does not belong here

- A subsystem implementation owned by one engine.
- A duplicate copy of an engine's headers, docs or data.
- A helper that is only used by one engine and has no approved shared contract.

## Ownership rule

A shared component has one authoritative definition. Engines may depend on it through explicit interfaces, but should not create their own divergent copies. Changes to a shared contract must be reviewed for all known consumers and recorded in the Project Journal when they affect project architecture.
