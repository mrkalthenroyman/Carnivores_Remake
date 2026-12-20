# Project-Level Tests

This directory contains tests that validate behavior across multiple engines or verify project-wide contracts.

Engine-local unit tests and focused integration tests belong inside the owning engine directory. Cross-engine integration tests belong here.

Tests should document their prerequisites, deterministic inputs where applicable, expected outputs, environment and the evidence required for a pass. Do not label a feature verified merely because its source compiles.
