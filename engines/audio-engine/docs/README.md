# Audio Engine — Documentation Index

**Project:** Carnivores Remake  
**Documentation set:** CRE-AUDIO  
**Last updated:** 2026-12-20

## Start here

1. [Technical Design Specification](../specification.md) — vision, system boundaries, scope, requirements and acceptance criteria.
2. [Natural Acoustics and Simulation](01-natural-acoustics.md) — physical concepts and proposed runtime models.
3. [World Geometry and Acoustic Interface](02-world-geometry-contract.md) — how audio queries the solid 3D world, materials, spaces, portals and dynamic excavation.
4. [Roadmap and Workflow](03-roadmap-and-workflow.md) — milestones, task lifecycle, Git workflow and verification gates.
5. [Project Status and Engineering Log](04-status-and-decision-log.md) — current task state, decisions, observations and open questions.
6. [Extended Phenomena and Sonification](05-extended-phenomena-and-sonification.md) — planetary/media domains, plasma/seismic/astronomical data, dimensional terminology and optional sonification architecture.
7. [Fractional Material Acoustics](06-fractional-material-acoustics.md) — limited optional support for porous/fractal material response within a 3D acoustic world.
8. [Acoustic Preprocessing and Baking](07-acoustic-preprocessing-and-baking.md) — offline map analysis, probes, static acoustic data, runtime lookup and local updates.
9. [ECS, DOD and World Acoustics](08-ecs-data-oriented-world-acoustics.md) — persistent world events, creature hearing, regional streaming and player-independent simulation.
10. [Receiver Hearing and Acoustic Sensors](09-receiver-hearing-and-acoustic-sensors.md) — frequency-dependent hearing, species-specific perception, environmental masking and player sensor devices.
11. [Individual Perception and Cross-Modal Sensing](10-individual-perception-and-cross-modal-sensing.md) — individual traits, attention, habituation/sensitization, episodic acoustic memory, learned patterns/associations, social cues, sonar, and audio/visual sensory remapping.
12. [Environmental Audio Assets and Recorded Soundscapes](11-environmental-audio-assets-and-recorded-soundscapes.md) — virtual environmental sources, recorded composite ambience, offline waveform analysis, calibration, acoustic provenance, and optional AI cue annotations.
13. [Declarative Source Profiles, Semantic Cues and Hybrid Emitters](12-declarative-source-profiles-and-hybrid-emitters.md) — pre-authored emission/vibration metadata, semantic labels, range hints, and recorded/procedural/hybrid source construction.
14. [Unified Source Profile Schema and Natural Sound Generation Models](13-unified-source-profile-and-natural-sound-generation.md) — a versioned data contract plus physical-inspired models for weapon transients, creature vocalizations, rivers, liquids and volcanic sources.
15. [Modular Capabilities, Build Configuration and Runtime Feature Selection](14-modular-capabilities-build-and-runtime-selection.md) — one source tree, optional modules, build-time inclusion, runtime activation, dependencies, lifecycle safety and feature presets.
16. [Data-Driven World Capabilities and Modular Audio Sub-Engines](15-data-driven-world-capabilities-and-subengines.md) — versioned world/region/material manifests, content-driven build resolution, load-once preparation, streaming and local invalidation, plus shared Core and specialized sub-engine source structure.
17. [Multiplayer Receiver Perception and Cascading World Events](16-multiplayer-cascading-world-events.md) — shared event causality, secondary physical/acoustic events, per-player hearing outcomes, multiplayer authority and acoustic-map-assisted instruments.
18. [Heterogeneous Propagation Fields and Acoustic Sensor Queries](17-heterogeneous-propagation-fields-and-sensor-queries.md) — medium-specific wave propagation, arrival time versus attenuation, spectral filtering, sparse spatial fields and shared sensor queries.
19. [Hazard Early Warning and Biological Environmental Sensing](18-hazard-early-warning-and-biological-sensing.md) — reuse of world-state variables and propagation fields for multi-hazard alerts, sensor confidence/localization, creature environmental perception and locomotion-derived stimuli.
20. [World Hazard Evidence and Warning Contract](19-world-hazard-evidence-and-warning-contract.md) — common evidence/provenance records, long-term probabilities, rolling forecasts, early warnings, sudden-incident detection and receiver-specific data access.
21. [Emergent World Events and Shared Evidence Reuse](20-emergent-world-events-and-shared-evidence.md) — one authoritative world state, bounded derived observations, unplanned causal events, physical pressure/vibration/load boundaries and event investigation.
22. [World Event Investigation and AI Decision Provenance](21-world-event-investigation-and-ai-decision-provenance.md) — causal evidence graphs, per-creature perception/memory/decision traces, uncertainty, and separate player/developer investigation views.
23. [Acoustic World Information and Multi-Consumer Data Architecture](22-acoustic-world-information-and-multi-consumer-data.md) — consolidated information lifecycle and consumer-specific reuse for maps, simulation, developers, players and creatures.
24. [Testing and Verification Strategy](23-testing-strategy-and-evidence.md) — four verification layers, the 1.0.0-rc1 comprehensive-test gate, result states and evidence/journal requirements.
25. [Development Environment and Executable Foundation](24-development-environment-and-executable-foundation.md) — Windows-first toolchain evaluation, C23 verification, CMake/Ninja, source architecture, runtime lifecycle and Android portability path.

## Document conventions

- Documents with **Draft** status require review; they are not implementation guarantees.
- A **Planned** feature has not necessarily been coded.
- **Done / Verified** requires acceptance evidence and tests where applicable.
- Design choices that remain open must be kept in the decision log rather than treated as settled facts.
- Update the status log whenever a task, decision, test, or relevant hypothesis changes.
- Keep code-quality reviews, experiments, execution checks and comprehensive qualification clearly distinguished; use the dedicated Audio Engine test journal for reproducible run records.

## Working directory layout

    engines/
      audio-engine/
        README.md
        specification.md
        docs/
          README.md
          01-natural-acoustics.md
          02-world-geometry-contract.md
          03-roadmap-and-workflow.md
          04-status-and-decision-log.md
          05-extended-phenomena-and-sonification.md
          06-fractional-material-acoustics.md
          07-acoustic-preprocessing-and-baking.md
          08-ecs-data-oriented-world-acoustics.md
          09-receiver-hearing-and-acoustic-sensors.md
          10-individual-perception-and-cross-modal-sensing.md
          11-environmental-audio-assets-and-recorded-soundscapes.md
          12-declarative-source-profiles-and-hybrid-emitters.md
          13-unified-source-profile-and-natural-sound-generation.md
          14-modular-capabilities-build-and-runtime-selection.md
          15-data-driven-world-capabilities-and-subengines.md
          16-multiplayer-cascading-world-events.md
          17-heterogeneous-propagation-fields-and-sensor-queries.md
          18-hazard-early-warning-and-biological-sensing.md
          19-world-hazard-evidence-and-warning-contract.md
          20-emergent-world-events-and-shared-evidence.md
          21-world-event-investigation-and-ai-decision-provenance.md
          22-acoustic-world-information-and-multi-consumer-data.md
          23-testing-strategy-and-evidence.md
          24-development-environment-and-executable-foundation.md
        journal/
          README.md
          2026/
            12/
              2026-12-20.md
          incidents/
            README.md
          experiments/
            README.md
          tests/
            README.md
            test-record-template.md

## Next review focus

- Check whether the proposed acoustic simulation tiers are appropriate.
- Agree what geometry information the future World Engine can reliably expose.
- Review how connected free-space regions and portals should be represented.
- Decide the first research and prototype tasks before production implementation.
- Keep extended phenomena and scientific sonification deferred until the core acoustic engine is stable.
- Evaluate fractional material response as an optional, bounded prototype after the baseline material and geometry interfaces are validated.
- Review the hybrid bake/load/runtime pipeline and its memory, accuracy and dynamic-invalidation trade-offs.
- Review ECS/DOD ownership, off-screen event propagation and creature-only perception without making the player the center of world simulation.
- Review receiver-specific spectral sensitivity, masking, and in-game sensor devices without coupling them to world emission or creature hearing.
- Review stable individual hearing traits separately from attention, habituation, learning, and AI response.
- Review passive localization versus active sonar, plus sensor-limited audio/visual cross-modal presentation in special regions.
- Review recorded soundscape source types, offline feature extraction, dBFS/LUFS versus calibrated SPL, dry/wet provenance, region fields, and optional AI cue tracks.
- Review the Acoustic Source Profile contract, semantic cue interpretation, vibration channels, authoring range hints, and recorded/procedural/hybrid emitters.
- Review the unified schema, profile/instance data split, unit validation, and natural source-model strategies for transients, biological calls, flowing liquids and volcanic phenomena.
- Review the one-source-tree/module architecture, content-driven build inclusion, runtime activation, region/material applicability, demand-driven invocation, offline-only preprocessing and measured costs for inactive capabilities.
- Review the World/Region/Material manifest schemas, content inventory resolver, load-once runtime preparation, local invalidation, sub-engine ownership map and architecture baseline gate.
- Review causal world-event lineage, World Physics/acoustic coupling, secondary events, multi-player receiver-specific perception and the authority/client boundary.
- Review heterogeneous propagation fields: medium-specific arrival speed, attenuation, spectral filtering, boundary interaction, dynamic overlays, and modality-specific sensor queries.
- Review shared hazard-state ownership, multimodal early-warning evidence/confidence, sensor localization limits, creature environmental sensing and locomotion-derived footsteps/vibrations.
- Review World Hazard Evidence records, long-term versus short-term forecast horizons, post-onset early warning, sudden-incident detection, and common evidence with receiver-specific access.
- Review single-source world-state reuse, derived observation lifetimes, emergent causal event transitions, pressure/vibration/load coupling and after-event causality diagnostics.
- Review acoustic-map-assisted instruments, live measurement inputs, sensor limitations and uncertainty.
- Review receiver-local acoustic memory: unknown-source traces, salience-weighted retention, individual divergence, uncertain retrieval, and social cues that do not imply hearing the original event.
- Review event/decision provenance, causal versus coincident evidence, individual AI traces, player/developer investigation tiers, and bounded event-history storage.
- Review the unified acoustic-world information lifecycle, map/content-tool integration, multi-consumer access boundaries, inactive-region persistence and bounded data reuse.
- Maintain the adopted four-layer testing policy and prepare the comprehensive 1.0.0-rc1 acceptance plan only when the integrated baseline is ready.

