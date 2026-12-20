# Audio Engine — Project Status and Engineering Log

**Document ID:** CRE-AUDIO-005  
**Version:** 1.19.0  
**Status:** Living document  
**Last updated:** 2026-12-20

> هذا السجل هو مصدر الحقيقة لحالة العمل. لا يعني إدراج بند أنه نُفذ. يتم تحديثه عند كل تغيير فعلي مع رابط commit أو PR أو نتيجة اختبار عندما تتوفر.

---

## 1. Current status summary

### Current repository baseline — verified 2026-12-20

- Repository: mrkalthenroyman/Carnivores_Remake
- Default and only permanent integration branch: main.
- Temporary working branch `build/audio-engine-cmake-foundation` was created from the PR #3 merge commit to isolate BUILD-001; it is not a permanent integration branch.
- The former docs/audio-engine-foundation branch reference has been deleted after its content and commit history were integrated.
- Pull Request #1 is closed and merged.
- PR #2 is closed and merged into `main` at `de43c023213009f530fde9c1d505de54c4b264fb`.
- PR #3 is closed and merged into `main` at `374cce8b607323c34ae2d60f5e616768cb56aa4d`; `main` was verified at this merge commit.
- The canonical integration commit is c29ac9f8e018511bd5ba81872176db809c955aab; it retains both pre-integration histories as parents.
- Canonical Audio Engine specification: engines/audio-engine/specification.md, CRE-AUDIO-001 v2.3.0.
- Supporting Audio Engine documents: 24 numbered files under engines/audio-engine/docs/.
- Repository tree and Markdown indexes were inspected after consolidation.
- Pre-policy navigation audit (2026-12-20): 44 Markdown files inspected; 86 conventional relative Markdown links found; 0 unresolved local path targets. This snapshot predates the testing-policy files added in the current update; the newly added policy, index and template paths were checked against the files created. The audit checked local path existence, not external URL availability or heading-fragment validity.
- No Audio Engine runtime implementation or executable test suite is claimed by the current documentation baseline.

### Overall state

| Area | Status | Notes |
|---|---|---|
| Repository reconnaissance | Done / Verified | Existing files and branch inspected |
| Main architecture specification | Draft v2.3.0 — consolidated | Canonical specification is in engines/audio-engine/specification.md; technical review and implementation remain separate work |
| Natural acoustics specification | Draft present | Initial design document is present; technical review and validation remain open |
| World geometry interface | Draft present | Contract document is present; concrete API and integration tests remain open |
| Roadmap and workflow | Done / Verified as planning artifact | Roadmap, task lifecycle, Git workflow and verification gates are recorded; roadmap execution remains active |
| Status and decision log | Done / Verified as tracking artifact | Current repository and implementation status reconciled in this document |
| C source implementation | Not Started | No implementation claimed |
| Device backend | Not Started | API choice pending |
| Audio resource decoder | Not Started | WAV/PCM proposal only |
| Mixer / rendering | Not Started | Architecture only |
| Acoustic propagation | Not Started | Models require research and prototypes |
| Cave/tunnel integration | Not Started | Depends on World Geometry contract |
| Testing and benchmarks | Policy Defined / Execution Not Started | Four-layer verification policy adopted; no runtime tests or benchmarks are claimed as executed |
| Extended domains / sonification | Proposed / Deferred | Research proposal documented; no implementation |
| Fractional material acoustics | Proposed / Deferred | Optional material-response research documented; no prototype or implementation |
| Acoustic preprocessing and baking | Proposed / Planned | Pipeline documented; no baker, probe generator or runtime loader implemented |
| ECS/DOD world acoustics | Proposed / Planned | World-centric events and independent AI perception specified; no implementation |
| Receiver-specific hearing and sensors | Proposed / Planned | Spectral hearing profiles, per-listener detection and device-based signal translation specified; no implementation |
| Individual perception and cross-modal sensing | Proposed / Planned | Individual attention, habituation/sensitization, episodic acoustic memory, learned associations, social cues, active/passive acoustic localization and sensory remapping specified; no implementation |
| Event investigation and AI decision provenance | Proposed / Planned | Causal event graphs, receiver observation history, decision traces and player/developer evidence views specified; no implementation |
| Acoustic world information and multi-consumer data architecture | Proposed / Planned | Shared data lifecycle and distinct access/ownership for map tools, World Simulation, developers, players and creature receivers specified; no implementation |
| Environmental asset analysis and recorded soundscapes | Proposed / Planned | Virtual sources, offline file analysis, acoustic calibration/provenance and optional cue tracks specified; no implementation |
| Declarative source profiles and hybrid emitters | Proposed / Planned | Pre-authored emission/vibration data, semantic cues and Recorded/Procedural/Hybrid modes specified; no implementation |
| Unified source profile schema and natural sound generation | Proposed / Planned | Unified schema and reduced-order source model strategies documented; no parser/generator implementation |
| Weapon-bound procedural sound generation | Proposed / Planned | Weapon-linked acoustic proxy, separate discharge components, static profile/runtime event contract documented; no generator implementation |
| Modular capabilities and build/runtime feature selection | Proposed / Planned | One source tree, optional modules, build inclusion, scoped activation, demand-driven invocation and offline/runtime execution domains documented; no module manager/manifest implementation |
| Data-driven world capabilities and modular sub-engines | Proposed / Planned | World/region/material manifests, load-once resolution, local invalidation, sub-engine boundaries and architecture review gate documented; no resolver/runtime implemented |
| Cooperative sub-engine scheduling and player-independent event flow | Proposed / Planned | Cooperative task/result contracts, precomputed map data, and separation of events, propagation, receiver detection and output documented; no scheduler implementation |
| Multiplayer perception and cascading world events | Proposed / Planned | Causal event lineage, physical/acoustic coupling boundary, player-specific receiver outcomes, map-assisted sensors and shared-world authority documented; no implementation |
| Technical documentation follow-up | In Progress | Structural consolidation and link audit are complete; technical review, research and prototypes remain open |
| Development environment and executable foundation | In Progress — ENV-001/002/003 and BUILD-001 complete for initial Windows x86_64 | GCC 16.2.0, CMake 4.5.2, Ninja 1.13.2, GDB 18.1, the bounded C23 probe and a clean CMake/Ninja Debug configure/build are verified; source/API/runtime design remains open |
| Shared platform architecture | Direction Adopted / Implementation Not Started | One source tree with build-time OS/ABI selection; target families and ABI constraints are documented in shared/platform/README.md |

## 2. Milestone status

| Milestone | Status | Exit condition |
|---|---|---|
| M0 Repository and documentation foundation | Done / Verified | One canonical tree on main; PR #1 merged; old branch ref deleted; 24 supporting docs indexed; 86 local links path-checked with no unresolved targets |
| M1 Audio fundamentals research | Planned | Notes and equations validated |
| M2 Carnivores asset audit | Planned | Inventory and cross-version comparison |
| M3 C API and runtime design | In Progress | Reviewed headers/API contract; compiler and build environment verification is the first gate |
| M4 Windows output prototype | Planned | Stable test signal and device recovery |
| M5 Resource and voice prototype | Planned | Verified PCM playback and resource lifetime |
| M6 Mixer and spatial prototype | Planned | Deterministic mix and spatial tests |
| M7 World geometry adapter | Planned | Ray/material/medium/revision contract tested |
| M8 Cave/tunnel acoustic prototype | Planned | Reference scenes and dynamic excavation test |
| M9 Integrated audio engine | Planned | Runtime integration and regression suite |
| M10 Cross-platform portability | Deferred | Windows Core stable; then validate Linux/Android, Apple and HarmonyOS targets incrementally; Windows Phone legacy remains separate |

## 3. Initial task backlog

Statuses: **Done**, **In Progress**, **Planned**, **Blocked**, **Deferred**.

| Task ID | Task | Status | Notes |
|---|---|---|---|
| DOC-001 | Inspect repository structure and existing audio draft | Done | Reviewed root tree and current Audio Engine.md / README.md |
| DOC-002 | Expand main Audio Engine specification | Done — Draft v2.3.0 | Canonical file is engines/audio-engine/specification.md; future technical review and revisions remain tracked as follow-up work |
| DOC-003 | Write natural acoustics specification | Done — Draft | Document 01 is present and indexed; technical review remains open |
| DOC-004 | Define World Geometry / Acoustic Interface | Done — Draft | Document 02 is present and indexed; concrete API design and integration verification remain open |
| DOC-005 | Add roadmap and workflow | Done | Document 03 is present and indexed; execution status is maintained in this living log |
| DOC-006 | Add status and engineering log | Done | Document 04 is present, indexed and reconciled with the current repository baseline |
| PLAT-001 | Define shared platform abstraction ownership and selection model | Done / Documented | Unified source tree, target tuple, adapter selection, runtime capability separation and support maturity levels recorded in shared/platform/README.md |
| PLAT-002 | Establish per-platform OS/ABI target matrix | Done / Research documented | Windows, Linux, macOS, iOS, iPadOS, Android, HarmonyOS and Windows Phone legacy constraints documented; targets are not yet built |
| PLAT-003 | Implement shared Platform API and initial Windows adapter | Planned | Start after the first toolchain/CMake foundation; add only services with more than one intended consumer |
| PLAT-004 | Add CMake target selection for OS/ABI adapters | Planned | Configure each target independently and compile common source plus selected adapter only |
| PLAT-005 | Validate platform targets at configure/compile/runtime/distribution levels | Planned | Maintain distinct evidence level per exact OS/ABI/SDK tuple and name the exact VM/emulator/remote-device evidence source |
| CLOUD-001 | Research hosted runners, emulators and remote physical-device options | Done / Researched — plan only | Official options and evidence limitations recorded in Document 24 and shared/platform; no CI, cloud account or device run configured |
| CLOUD-002 | Add hosted CI configure/compile matrix after CMake baseline | Planned | Use exact supported runner images/target tuples; capture logs and artifacts |
| CLOUD-003 | Add target-specific emulator and remote-device checks | Planned | Select only when the platform API/backend becomes testable; distinguish virtual from physical evidence |
| ENV-001 | Evaluate Windows-first C toolchain and build-system options | Done / Research — recommendation only | MSYS2 UCRT64/GCC 16.x, CMake/Ninja/GDB recommended; actual host versions and C23 probe still pending |
| ENV-002 | Install/update MSYS2 UCRT64 and initial tools | Done / Verified | UCRT64 CLI versions and exact installed package records captured: GCC 16.2.0-7, CMake 4.5.2-1, Ninja 1.13.2-1 and GDB 18.1-4; GCC target x86_64-w64-mingw32 |
| ENV-003 | Verify C23 mode and native Windows x64 target | Done / Verified — documented C23 probe passed | Developer supplied `C23_COMPILE=PASS` and `C23_RUN_EXIT=0`; limited probe confirms selected C23 features and native Windows x64 executable run, not full C23 conformance |
| BUILD-001 | Establish CMake project and Ninja build presets | Done / Verified — Windows x86_64 Debug | Developer ran a clean configure/build from the fresh ignored `out/` preset directory; CMake detected GNU 16.2.0 and generated Ninja files; Ninja compiled the C23 sentinel and created `libaudio_engine_build_probe.a` without reported errors. Release preset and runtime are not verified. |
| ARCH-001 | Define public/internal source layout and dependency boundaries | Planned | Review header ownership, Core, Platform and Backend separation before implementation |
| API-001 | Design public C API, error model and ownership contract | Planned | Opaque handles where useful; exact signatures remain open |
| RT-001 | Define runtime lifecycle and state transitions | Planned | create/configure/initialize/start/stop/shutdown/destroy sequence to be reviewed |
| EXE-001 | Build a minimal executable foundation | Planned | Small bootstrap program only; not an audio simulation feature or full-engine test |
| WIN-001 | Compare Windows audio output APIs | Planned | Decide backend after neutral backend boundary and requirements are written |
| AND-001 | Validate Core portability with Android NDK Clang | Deferred | Begin after Windows Core/build boundary is stable; use the official NDK CMake toolchain file |
| TEST-POL-001 | Define layered testing and evidence policy | Done / Verified — policy only | Document 23 and the roadmap define continuous code review, experiments, incremental execution verification and comprehensive qualification at 1.0.0-rc1; no test execution is implied |
| MOD-001 | Define Core/Feature Module boundaries and module contract | Planned | One source tree, module IDs, interface versions, dependencies, conflicts, platform support and fallback metadata |
| MOD-002 | Define build manifest and dependency resolution | Planned | Select modules centrally at build time; avoid scattered feature macros; compare minimal/standard/extended/research configurations |
| MOD-003 | Define runtime activation and lifecycle manager | Planned | Safe initialization/activation/suspension/shutdown outside Audio Callback; distinguish engine/world/region/source scopes |
| MOD-004 | Verify modular build matrix and inactive-module overhead | Planned | Measure binary size, static data, peak runtime memory and CPU; test unavailable modules, dependencies and fallback behavior |
| MOD-005 | Define content capability inventory and build requirement resolution | Planned | Aggregate required/optional capabilities from shipped worlds, levels, regions, materials, sources and tools; derive module inclusion with dependency validation |
| MOD-006 | Define scoped applicability and demand-driven invocation | Planned | Separate engine/world/region/material/source activation from event/query invocation; ensure no unnecessary per-frame work |
| MOD-007 | Separate offline preprocessing modules from shipping runtime capabilities | Planned | Identify features that bake expensive models into reusable data so production Runtime needs only bounded lookup/adapters |
| DATA-001 | Define Build Target, World, Region and Material capability schemas | Planned | Versioned IDs, required/optional/present capability semantics and validated references |
| DATA-002 | Define content inventory and capability resolution pipeline | Planned | Aggregate shipped content requirements, resolve module dependencies and emit a build capability report |
| DATA-003 | Define runtime data preparation, streaming and local invalidation | Planned | Parse/validate on load threads, resolve handles/snapshots/indices, stream regions, and invalidate only changed dependencies |
| DATA-004 | Define data-driven event/query dispatch and hot-path constraints | Planned | Capability registry and typed request contracts; no repeated parsing, string lookup or full-world scans per frame |
| SUB-001 | Define Audio Core responsibilities and sub-engine ownership map | Planned | Shared lifecycle/resources/mixer/output with specialized source, propagation, material, spaces, receiver, DSP and offline modules |
| SUB-002 | Define sub-engine source tree, dependency DAG and public/internal interfaces | Planned | Clear file ownership, mockable interfaces, standalone tests and no dependency cycles |
| ARCH-004 | Establish architecture baseline review gate before production implementation | Planned | Review stable contracts, schemas, ownership, dependencies, lifecycle, failure paths, tests and budgets while keeping research models extensible |
| SUB-003 | Define cooperative sub-engine task scheduling and result protocol | Planned | Typed work items, priorities/deadlines, immutable inputs, task IDs, revision-tagged results, cancellation, back-pressure and deterministic commit points |
| SUB-004 | Define worker ownership and cross-sub-engine synchronization rules | Planned | No direct writes to another module's private state; Runtime integrates results through shared contracts outside Audio Callback |
| BAKE-007 | Define static acoustic map cooking/bake package | Planned | Precompute geometry/material/space/probe summaries offline, attach hashes/revisions and validate at load |
| BAKE-008 | Define runtime prepared-map loading, sparse representation and memory budgets | Planned | Load compact global indices, stream region data, share immutable profiles, and measure peak memory |
| BAKE-009 | Define local invalidation for dynamic world changes | Planned | Revision/delta updates only affected region/material/portal/source caches and bake dependencies |
| EVT-001 | Formalize event occurrence, propagation and receiver-specific arrival/detection | Planned | Preserve one world event independently of player presence; evaluate distinct arrivals and detection results per receiver |
| EVT-002 | Separate world stimulus/perception from player PCM rendering/output | Planned | AI/creature stimuli never depend on player mute, camera or PCM generation; render only the player's received result |
| EVT-003 | Define causal world-event graph and secondary-event contract | Planned | Preserve parent/causal-chain identity, new event origin/time, deduplication and persistence for cascading disturbances |
| PHY-001 | Define World Physics / acoustic-vibration coupling boundary | Planned | Audio estimates typed pressure/vibration inputs; World Physics owns fracture, fall, collapse and authoritative object state |
| MP-001 | Define per-player receiver profiles and perception results | Planned | Separate hearing traits, condition/equipment, attention, habituation and learned regional familiarity |
| MP-002 | Define multiplayer event authority and replication contract | Planned | Shared event/world state, causal IDs, validated gameplay-relevant perception and client-local output |
| SENSOR-001 | Define acoustic-map-assisted instrument query contract | Planned | Reuse baked region/material/portal data with live measurements and bounded sensor profiles/uncertainty |
| PROP-001 | Define heterogeneous propagation field contract | Planned | Medium/modality-specific fields for effective speed, supported wave modes, attenuation, boundaries, environmental state and confidence |
| PROP-002 | Separate arrival time, attenuation, spectral filtering and receiver audibility | Planned | Do not treat slower propagation as greater loudness/clarity; keep receiver thresholds and masking downstream |
| PROP-003 | Define dynamic propagation overlays and local invalidation | Planned | Apply environment, fluid, geology and geometry revisions only to dependent regions/paths |
| BAKE-010 | Define sparse propagation-field bake data | Planned | Reuse shared region/material/boundary/probe summaries; measure memory, streaming and query costs |
| SENSOR-002 | Define ground-motion/seismic sensor query contract | Planned | Query ground-borne wave/motion estimates from shared propagation state, not player PCM |
| TEST-005 | Build heterogeneous-medium and spectral-propagation reference scenes | Planned | Validate arrival time, energy loss, band filtering, receiver thresholds and modality separation |
| HAZ-001 | Define authoritative hazard-state inputs | Planned | Reuse World/Environment state for volcano, water/flood, snow/avalanche and storm risk; no duplicate physical variables in Audio or equipment |
| HAZ-002 | Define multi-stage hazard inference and warning policy | Planned | Separate measurements, evidence, estimates, confidence, early warning and confirmed events; handle false/stale/unavailable data |
| SENSOR-003 | Define player multi-hazard warning equipment profile and UI | Planned | Sensor limits, bearing/uncertainty, practical guidance, accessible novice presentation and local output |
| SENSOR-004 | Define single-device and multi-station localization | Planned | Separate detection/bearing/range/localization; test synchronization and propagation uncertainty |
| BIO-001 | Define creature environmental sensing profiles | Planned | Species/individual hearing, vibration, waterborne/structure channels, attention and early responses |
| BIO-002 | Bind locomotion and contact to acoustic/vibration emission | Planned | Generate player/creature movement stimuli from movement, mass, speed, surface and contact rather than visibility |
| TEST-006 | Build multi-hazard early-warning reference scenarios | Planned | Volcano, flood/water surge, avalanche and storm with evidence confidence and sensor limitations |
| TEST-007 | Build biological environmental and footsteps perception scenes | Planned | Creature early-wave response, different profiles, and movement detection across multiple materials |
| HAZ-003 | Define shared World Hazard Evidence Contract | Planned | Stable IDs, provenance, time windows, modality, units, uncertainty, quality and revisions |
| HAZ-004 | Define hazard horizons and state transitions | Planned | Long-term assessment, probabilistic forecast, anomaly/unrest, early warning after onset, incident detection |
| HAZ-005 | Define sudden/unclassified incident response | Planned | Unknown creature, unexpected external impact, explosion and collapse without forecast precursor |
| HAZ-006 | Define hazard evidence adapters by hazard family | Planned | Seismic, volcanic, flood, avalanche, severe storm and external-object evidence |
| HAZ-007 | Define evidence fusion, confidence and stale-data policy | Planned | Preserve provenance and separate probability, severity, confidence, lead time and coverage |
| BIO-003 | Define shared hazard evidence access for biological receivers | Planned | Same world evidence source with species/individual-specific modality, availability and response |
| TEST-008 | Build forecast/early-warning/sudden-incident lifecycle tests | Planned | Long-horizon risk, rolling forecast, post-onset alert and no-precursor incident |
| EVT-004 | Define emergent event transitions from physical state | Planned | General rules and material/force state create events without pre-authored time/location sequences |
| EVT-005 | Define causal diagnostics and evidence lineage | Planned | Track source, parent events, affected bodies, propagation, observations and uncertainty |
| DATA-005 | Define single-source authoritative state reuse | Planned | Shared handles/snapshots/revisions; derived observations only, no duplicate physical variables in consumers |
| PHY-002 | Define pressure/vibration/load coupling boundaries | Planned | Separate airborne pressure, ground/structure vibration and contact/mechanical loads; no PCM volume as force |
| TEST-009 | Build emergent player-triggered snowpack event scene | Planned | Player movement/load triggers an avalanche only under weak-layer/terrain conditions |
| TEST-010 | Build creature-call indirect-cascade scene | Planned | Call affects AI/movement; herd load may trigger instability; direct acoustic force needs explicit evidence/model |
| TEST-011 | Build shared evidence/no-duplicate-state test | Planned | Player, creatures and devices reuse same world truth/propagation fields with derived local observations |
| MEM-001 | Define receiver-local acoustic memory contract | Planned | Only perceived/encoded observations become individual traces; support unknown source, compressed features, context and bounded storage |
| MEM-002 | Define memory salience, retention, retrieval and association rules | Planned | Separate age, attention, salience, confidence, habituation, sensitization, interference and AI response |
| AI-001 | Define memory-informed creature response policy boundary | Planned | AI consumes retrieved memory and current/social context; memory does not directly command flee/attack/investigate |
| TEST-012 | Build individual acoustic memory divergence scene | Planned | Same-species individuals retain/retrieve a shared sound differently due to attention, experience and individual traits |
| TEST-013 | Build social-cue-without-hearing scene | Planned | Creature observes herd panic and reacts without receiving or remembering the original sound |
| TEST-014 | Build unknown-source recall and ambiguous-match tests | Planned | Remember an acoustic pattern without source identity; later similar cue retrieves memory with bounded confidence |
| INVEST-001 | Define event/evidence causal graph and investigation contract | Planned | Typed causal/inferential/coincidence links, evidence provenance, confidence and unresolved/contradicted states |
| TRACE-001 | Define per-creature AI decision provenance contract | Planned | Policy version, receiver observations, retrieved memories, context factors, candidate actions, constraints and selected action |
| INVEST-002 | Define player/developer investigation access tiers | Planned | Player sees discovered evidence/hypotheses; developer tools can inspect recorded simulation and AI provenance |
| TRACE-002 | Define bounded trace persistence and deterministic replay | Planned | Event-triggered snapshots, ring buffers, persistence tiers, budgets and rules/data versioning |
| TEST-015 | Build gunshot/avalanche misleading-correlation investigation scene | Planned | Shot coincides with slide but direct physical trigger is herd loading/ground motion; preserve uncertainty in player view |
| TEST-016 | Build divergent herd decisions and explanation scene | Planned | Individuals hear/ignore/remember differently, select distinct actions and produce independently inspectable traces |
| TEST-017 | Build incomplete-evidence and hypothesis-revision scene | Planned | Player cannot know a hidden cause until evidence is found; later evidence can revise a prior hypothesis |
| WINFO-001 | Define acoustic-world information lifecycle and consumer contracts | Planned | Shared IDs/provenance/revisions across world facts, emissions, propagation, observations, memories, decisions and presentation |
| WINFO-002 | Define map/content-tool integration for acoustic data | Planned | Geometry/material manifests, offline bake/probe results, validation views and local re-bake/invalidation |
| WINFO-003 | Define consumer-specific information access | Planned | Separate map, World Simulation, developer, player/equipment and creature views; prevent omniscient knowledge leakage |
| WORLD-001 | Define persistent event/state history for inactive regions | Planned | Time/LOD policy, event summaries, re-entry updates and no replay of historical PCM |
| TEST-018 | Build shared-world multi-consumer consistency scene | Planned | Map tools, developer diagnostics, player sensors and creatures reuse one authoritative event/propagation source |
| TEST-019 | Build map-edit and acoustic-data invalidation scene | Planned | Change geometry/material locally, invalidate only dependent baked/derived data and preserve unrelated region data |
| TEST-020 | Build inactive-region persistence/re-entry scene | Planned | Region evolves during absence; return loads state/evidence without replaying past sound or creating player-centric events |
| TEST-003 | Build multiplayer receiver-difference reference scene | Planned | Same world event with distinct player positions/profiles and a shared authoritative event identity |
| TEST-004 | Build cascading natural-disturbance reference scene | Planned | No listener at origin; vibration-driven state change; secondary tree/rock impact; nearby receiver detection |
| RES-001 | Study digital audio and PCM fundamentals | Planned | Before implementation |
| RES-002 | Research propagation, materials, reflection and diffraction | Planned | Validate models and limitations |
| RES-003 | Audit Carnivores audio assets across versions | Planned | C1, C2 and Ice Age |
| ARCH-001 | Agree world units and coordinate conventions | Planned | Requires broader engine/world decision |
| ARCH-002 | Design public C API and module boundaries | Planned | After research and requirement review |
| ARCH-003 | Select config format and parser strategy | Planned | TOML/JSON candidates; no final choice |
| PROTO-001 | Build offline PCM/mixer prototype | Planned | Deterministic output preferred |
| PROTO-002 | Build Windows device output prototype | Planned | Backend comparison first |
| GEO-001 | Specify geometry ray/material/medium queries | Planned | Work from document 02 |
| GEO-002 | Specify acoustic spaces and portals | Planned | Requires world topology design |
| GEO-003 | Prototype dynamic excavation invalidation | Planned | After geometry adapter |
| TEST-001 | Create acoustic reference scenes | Planned | Open space, wall, room, cave, tunnel |
| TEST-002 | Create offline render and comparison harness | Planned | No hardware dependency for core tests |
| RND-004 | Research non-terrestrial media and signal domains | Planned | Separate physical acoustics from sensor/data sonification |
| RND-005 | Define optional domain-adapter and sonification mapping contract | Deferred | Only after core audio architecture stabilizes |
| RND-006 | Evaluate fractional/fractal porous-medium acoustics | Planned | Select one model and validate its assumptions against material data |
| PROTO-003 | Build offline fractional material-response reference prototype | Deferred | Only after baseline material and propagation models; no real-time solver initially |
| BAKE-001 | Define neutral static-world export for audio bake | Planned | Requires world units, material IDs and geometry revision/hash |
| BAKE-002 | Prototype acoustic region/space/portal preprocessing | Planned | Offline tool; static geometry first |
| BAKE-003 | Generate adaptive acoustic probes | Planned | Ensure probes lie in valid free space; density follows geometry complexity |
| BAKE-004 | Define acoustic bake package and validation metadata | Planned | Map hash, schema/baker/model versions and dependencies |
| BAKE-005 | Prototype runtime loader, region lookup and probe interpolation | Planned | Validate no interpolation across walls/disconnected spaces |
| BAKE-006 | Prototype local invalidation after excavation | Deferred | Must update dependent portals/routes, not only the modified cell |
| ECS-001 | Define audio/world ECS component ownership | Planned | Separate World ECS and Audio subsystem responsibilities |
| ECS-002 | Define compact acoustic stimulus/event schema | Planned | Not a PCM waveform; include origin, time, levels/bands and propagation metadata |
| ECS-003 | Prototype event propagation over region/portal graph | Planned | Support remote events and travel-time estimates |
| ECS-004 | Prototype creature hearing/perception independent of player output | Planned | Hearing profiles and AI reaction stay in AI/gameplay |
| ECS-005 | Define regional simulation LOD and event wake-up rules | Planned | Detailed, regional, dormant levels without dropping significant events |
| ECS-006 | Benchmark SoA/AoSoA component storage | Deferred | Measure real component iteration and memory behavior first |
| HEAR-001 | Define spectral source-emission profiles | Planned | Preserve frequency/time characteristics; model quiet sources and suppressor variants as data |
| HEAR-002 | Define receiver sensitivity and detection curves | Planned | Player and each creature profile use independent frequency-dependent thresholds |
| HEAR-003 | Define masking and local noise summaries | Planned | Frequency-dependent environmental noise and temporal masking |
| HEAR-004 | Define player acoustic sensor profiles | Planned | Sensor bandwidth, sensitivity, noise floor, dynamic range and directionality |
| HEAR-005 | Prototype inaudible-signal translation modes | Deferred | Translate captured signals to audio/visual/haptic representations without altering world physics |
| INDIV-001 | Separate stable hearing traits from current attention state | Planned | Same-species individuals may differ without conflating acuity and vigilance |
| INDIV-002 | Define habituation and novelty response | Planned | Repeated stable sounds may lose salience; meaningful deviations restore attention |
| INDIV-003 | Define acoustic familiarity and recognition memory | Planned | Experienced listeners distinguish learned soundscape patterns without supernatural range increases |
| XMOD-001 | Define acoustic-to-visual sensor mapping | Planned | Direction/source overlays preserve sensor uncertainty and capture limits |
| XMOD-002 | Define optical-to-audio sensor mapping | Planned | Sound representation is derived only from captured optical features |
| XMOD-003 | Distinguish passive localization and active sonar | Planned | Active pulses and their exposure/echo limits are modeled explicitly |
| XMOD-004 | Define environment-specific modality effectiveness | Planned | Absorption, masking, no-medium and low-visibility conditions affect sensors separately |
| ASSET-001 | Define environmental asset participation types | Planned | Point, area, distributed region field, recorded field and non-world audio; no required creature entities |
| ASSET-002 | Build offline asset metadata and waveform analyzer | Planned | Technical metadata and windowed spectral/temporal features; never run in Audio Callback |
| ASSET-003 | Define audio asset calibration/provenance metadata | Planned | Distinguish dBFS/LUFS, calibrated SPL, authored simulation levels and uncalibrated recordings |
| ASSET-004 | Define recorded-field spatialization and dry/wet handling | Planned | Preserve channel layout and avoid false point localization or double reverberation |
| ASSET-005 | Define optional time-aligned Acoustic Cue Track | Planned | Explicit events may create AI Stimuli; ambience never creates creature entities automatically |
| ASSET-006 | Prototype ambient region field playback and transitions | Deferred | Streaming, looping, deterministic variation, region boundaries and masking contribution |
| SRC-001 | Define AcousticSourceProfile data contract | Planned | Keep source-authored emission metadata separate from analyzer-generated asset statistics |
| SRC-002 | Define frequency/time emission and calibration fields | Planned | Distinguish physical calibrated levels, authored simulation levels and relative-only data |
| SRC-003 | Define optional authoring range semantics | Planned | Hints/LOD envelopes must not bypass propagation or become arbitrary hard cutoffs |
| SRC-004 | Define semantic cue vocabulary and provenance | Planned | Tags aid recognition but do not dictate AI actions |
| VIB-001 | Define supported vibration emission modalities | Planned | Ground/structure/contact channels distinct from airborne audio |
| HYB-001 | Prototype Recorded/Procedural/Hybrid source construction | Deferred | Compare localized recorded feature, large distributed procedural source, and layered hybrid source |
| PROF-001 | Implement unified AcousticSourceProfile schema and validator | Planned | Versioned fields, typed units, conditional Recorded/Procedural/Hybrid sections and profile/instance separation |
| PROF-002 | Define dynamic input binding contract | Planned | World state values use typed model-specific inputs; no generic per-frame file parsing |
| SYN-001 | Prototype reduced-order impulsive/transient source model | Planned | Calibrate temporal/spectral signature and distinct event components against references |
| SYN-005 | Specify and prototype weapon-bound procedural source model | Planned | Bind weapon archetype to AcousticSourceProfile; use authored acoustic proxy and timestamped discharge events; separate muzzle, mechanism, projectile, vibration and world-impact contributions |
| SYN-006 | Define composed weapon/ammunition/projectile/device profiles and optional recorded/hybrid paths | Planned | Keep reusable typed profiles separate, resolve configurations at runtime, consume authoritative Ballistics state, and support Recorded/Procedural/Hybrid for realistic and fictional weapons |
| SYN-002 | Prototype anatomy-informed creature vocal model | Planned | Source/filter, resonances, nonlinear/aperiodic features and individual variation |
| SYN-003 | Prototype procedural water/river sound model | Planned | Flow, turbulence, bubbles, impacts and separately modeled ground/underwater paths |
| SYN-004 | Prototype volcanic source family | Deferred | Gas/jet, bubble, impact/fracture and infrasound/vibration channels kept distinct |

## 4. Completed work evidence

### 2026-12-17 — Repository reconnaissance

- Confirmed repository exists and is writable by the connected GitHub session.
- Confirmed default branch is main.
- Inspected the recursive root tree.
- Read the existing Audio Engine.md and README.md.
- Created branch docs/audio-engine-foundation.
- Updated Audio Engine.md through successive architecture revisions; the current branch specification is v0.9.0.
- Added the supplementary specification set in this branch.

- Added the acoustic preprocessing/baking specification and linked it to the master design, geometry contract, roadmap and README.
- Added receiver-dependent hearing and acoustic sensor specification: spectral source signatures, environment-dependent propagation, distinct listener profiles, masking and player-only sensor translation.
- Added individual perception and cross-modal sensing specification: stable individual traits, attention/vigilance, habituation, acoustic learning, passive/active localization, and bounded audio/visual remapping.
- Added environmental asset and recorded soundscape specification: virtual/distributed region sources, offline metadata and waveform analysis, calibration/provenance, masking contribution, looping, and optional time-aligned AI cue annotations.
- Added declarative source profile specification: pre-authored emission data, separate vibration channels, semantic cue labels, authoring range semantics, and Recorded/Procedural/Hybrid construction with a volcanic-flow example.
- Added a unified profile schema proposal with a TOML illustration, profile-versus-instance data contract, unit/calibration rules, validation/fallback behavior, and reduced-order natural synthesis models for impulse, creature vocal, river/liquid and volcanic sources.
- Added heterogeneous propagation-field and sensor-query architecture: separate arrival velocity, attenuation, spectral transmission, boundary response and receiver audibility; sparse medium-specific map fields; dynamic overlays; and ground-motion/seismic device queries.
- Added shared hazard early-warning and biological sensing architecture: authoritative world-state reuse, multimodal hazard evidence, confidence-aware alerts, sensor localization limits, creature environmental perception and locomotion-derived sound/vibration.
- Added the World Hazard Evidence and Warning Contract: time-horizon separation, earthquake probability versus prediction, rolling volcanic forecasts, shared evidence provenance, and sudden/unclassified incident detection for unknown creatures, impacts and explosions.
- Added emergent-world-event and single-source-data principles: shared authoritative physical state, bounded derived observations, unscripted causal transitions, physical coupling constraints and causal diagnostics.

**Important:** This records documentation operations only. It does not claim audio code, acoustic algorithms, device output or tests have been implemented.

## 5. Engineering decision log

### DEC-001 — Modular subsystem architecture

**Status:** Accepted as design direction  
**Decision:** Use a runtime coordinator and logically independent subsystems with explicit interfaces. Avoid one monolithic engine and avoid excessive fragmentation into tiny tightly coupled components.  
**Reason:** Independent development, testing and future replacement of implementation details.

### DEC-002 — Data-driven configuration

**Status:** Accepted as design direction; format unresolved  
**Decision:** Engine settings and content definitions should live in structured external text data with schema validation and versioning.  
**Candidates:** TOML and JSON.  
**Constraint:** Parsing and file I/O must remain outside the audio callback. A new parameter or supported content definition should not require a rebuild; a genuinely new algorithm or DSP node requires code once.

### DEC-003 — Nature-inspired, geometry-aware audio

**Status:** Accepted as design direction  
**Decision:** Use general propagation and acoustic models driven by source, listener, medium, geometry, material and space connectivity. Do not hard-code per-map cave/tunnel cases.  
**Constraint:** Approximate real-time models first; full wave simulation is not a baseline requirement.

### DEC-004 — World/audio ownership boundary

**Status:** Accepted as design direction; API unresolved  
**Decision:** World Engine owns solid geometry, carving and material identities. Audio Engine queries geometry through an adapter and interprets the data acoustically.  
**Reason:** Audio should remain independent of voxel/SDF/mesh storage decisions.

### DEC-005 — Dynamic geometry invalidation

**Status:** Accepted as requirement; implementation unresolved  
**Decision:** Excavation/building changes must invalidate only affected acoustic results where practical, using revisions and dirty regions. Never block audio output waiting for geometry recomputation.

### DEC-006 — Separate AI perception from player output

**Status:** Accepted as requirement  
**Decision:** AI hearing uses acoustic stimulus/propagation data, not master volume, mute, device volume or player-only effects.

### DEC-007 — Windows first, Android later

**Status:** Accepted as initial order; APIs unresolved  
**Decision:** Validate a portable core on Windows first, then implement an Android backend after core boundaries are stable.

### DEC-008 — Initial asset format

**Status:** Proposed  
**Decision:** Start experiments with WAV/PCM for transparency and testability. Add compressed formats after resource interfaces are stable and licensing/maintenance are reviewed.

### DEC-009 — Separate scientific sonification from physical acoustic propagation

**Status:** Proposed / Deferred  
**Decision:** Keep planetary/plasma/seismic/astronomical data sonification in an optional Phenomenon and Signal Sonification extension. Do not represent sensor data as if it were ordinary sound traveling through vacuum.  
**Reason:** Preserve physical correctness and keep the core engine focused. A reusable mapping/adapter may still be valuable to future non-Carnivores projects.

### DEC-010 — Fractional material response inside 3D acoustics

**Status:** Proposed / Deferred prototype  
**Decision:** Permit a future optional material-response adapter for porous/fractal media. Keep world geometry and propagation coordinates at 3D. Do not set a universal fractal dimension such as 2.5; use a value only when a selected model defines it and material data supports its calibration. Begin offline and use precomputed response data if a runtime benefit is demonstrated.  
**Reason:** Fractional models may describe frequency-dependent interactions within some porous materials, but their validity is model- and material-specific. The macro geometry of caves/tunnels remains the primary acoustic input.

### DEC-011 — Hybrid acoustic bake and runtime update pipeline

**Status:** Proposed architecture  
**Decision:** Precompute static geometry-derived acoustic data during map authoring/build where possible; validate and load it at map load; use probes/regions/portals for runtime lookup; update only affected dependencies after dynamic geometry changes. Do not precompute every possible moving source/listener pair.  
**Reason:** Move expensive static work out of gameplay while avoiding excessive all-pairs bake size and preserving support for moving actors and excavatable terrain. No bake or solve may block Audio Callback.

### DEC-012 — ECS/DOD with player-independent acoustic world events

**Status:** Proposed architecture  
**Decision:** Integrate with World ECS/DOD through explicit data contracts. Separate visual visibility, player audibility and world simulation relevance. Acoustic events may affect creatures and world state when the player is absent or cannot hear them. Use compact stimulus records and regional propagation; keep AI decisions outside Audio Engine.  
**Reason:** The world should remain a coherent ecosystem rather than activate only for the player. Use simulation LOD and region summaries to control cost without discarding significant events.

### DEC-013 — Receiver-dependent spectral perception and acoustic sensors

**Status:** Proposed architecture  
**Decision:** Represent source emission, environmental propagation, receiver response and perceptual/output mapping as separate stages. Use frequency-dependent source and path descriptions, independent biological hearing profiles for player and creatures, and separate sensor profiles for in-game devices. Detection must be evaluated per receiver and account for masking, sensitivity, duration and direction where supported. Devices may translate captured inaudible signals into audio/visual/haptic output but must not change world emission, propagation or creature hearing.  
**Reason:** The same physical event may be detected by one listener and missed by another; a player device is a bounded measuring instrument, not a magical change to the world or to biological hearing.

### DEC-014 — Separate individual traits, attention, habituation and learned recognition

**Status:** Proposed architecture  
**Decision:** Model stable biological hearing capability, temporary attentional/vigilance state, habituation/novelty response, learned acoustic familiarity, and AI interpretation/action as distinct layers. Individuals of the same species and age may differ in baseline traits and in their current state. Familiarity improves recognition of known sound patterns; it does not automatically increase physical hearing range or sensitivity. A detected event may be ignored or interpreted without triggering a reaction.  
**Reason:** Natural behavioral diversity requires more than a single hearing statistic. Separating these factors makes behavior explainable, testable and tunable.

### DEC-018 — Unified versioned source profile and model-specific procedural generation

**Status:** Proposed architecture  
**Decision:** Use one versioned, validated AcousticSourceProfile contract for Recorded, Procedural and Hybrid sources. Keep analyzer-derived asset metadata, authored source-emission data and semantic cues logically distinct. Keep reusable profile data separate from hot per-instance state. Allow source-specific generator extensions through registered model IDs and typed dynamic inputs from World Simulation. Model source physics with appropriate reduced-order families rather than one universal synthesizer. The procedural/physical model is the default for dynamic world phenomena; recorded assets remain an explicit optional content path, while hybrid is selected where it provides measurable value. Do not solve full fluid/biomechanical/combustion physics at audio sample rate.  
**Reason:** A common contract makes authoring and runtime consistent while preserving the different physical mechanisms of impulsive, vocal, liquid and volcanic sounds and avoiding a recording-centric world.

**Status:** Proposed architecture  
**Decision:** Allow designers/tools to provide a declarative AcousticSourceProfile describing source emission spectrum and level, temporal behavior, spatial distribution/directivity, optional vibration modalities, calibration/provenance, authoring range hints, construction mode and semantic cue tags. Keep asset-analysis results, source-emission metadata and semantic annotations logically separate. Semantic tags aid AI recognition but never force a reaction; detection, recognition, interpretation and behavior remain separate. Keep ground-/structure-/contact-borne vibration distinct from airborne sound. Support Recorded, Procedural and Hybrid source construction with shared propagation and receiver contracts. A range hint may guide authoring or LOD but does not replace computed propagation or create an unjustified hard cutoff.  
**Reason:** Pre-authored knowledge reduces repeated runtime inference and lets small sources use recordings while large dynamic distributed phenomena use models or hybrid layers, without making Audio Runtime responsible for reconstructing all source semantics or physics.

**Status:** Proposed architecture  
**Decision:** Permit external audio files and composite recordings to represent ambient beds, distributed region fields, point/area sources or recorded spatial fields without requiring matching World ECS creature/entities. Analyze supported technical metadata and selected waveform features offline, store versioned profiles keyed by asset hash, and consume those profiles in Runtime. Distinguish digital levels (dBFS/LUFS) from calibrated physical SPL; never infer physical source level from uncalibrated PCM. Preserve channel layout and recording provenance, and avoid double spatialization/reverberation for wet/field recordings. An optional time-aligned Acoustic Cue Track may produce explicitly defined AI Stimuli, but ambient files do not automatically spawn entities or semantic events.  
**Reason:** Recorded ambience can make the world feel alive without filling it with simulated actors, while accurate acoustic use requires known spatial extent, temporal/spectral properties and honest calibration limits.

### DEC-019 — Composed weapon acoustic profiles and optional recorded/hybrid sources

**Status:** Proposed architecture  
**Decision:** Keep Weapon, Ammunition, Projectile and Muzzle Device acoustic descriptors as separate typed/versioned reusable profiles, then resolve them into a runtime configuration. Take projectile position/velocity/path from the authoritative World/Ballistics state rather than recomputing ballistics in Audio. Do not collapse the source into one ambiguous weapon-power scalar. Represent muzzle devices through role-specific acoustic modifiers rather than a universal gain control. Support Recorded, Procedural and Hybrid construction under the same propagation and receiver contracts, including authored-relative fictional weapon profiles and optional external recordings.  
**Reason:** This preserves component reuse, makes physical causality explicit, supports varied weapon configurations without profile duplication, and lets fictional designs have intentional sound identities without forcing false real-world measurements.


### DEC-020 — One source tree with build-time and runtime feature selection

**Status:** Proposed architecture  
**Decision:** Maintain one shared source tree divided into Core, optional Feature Modules, Platform Backends, Offline Tools and Content/Data. Select compiled modules centrally at build time through a manifest/build configuration, and independently select which compiled modules initialize and run through Runtime configuration. Allow source/region profiles to select only models supported by the build and current runtime configuration. Require declared module IDs, interface versions, dependencies, conflicts, platform support, runtime scope, resource budgets and fallbacks. Keep the dependency graph acyclic, avoid scattered feature macros, and perform module lifecycle changes safely outside Audio Callback. Initially prefer static/internal modules; defer dynamic plugin loading until a concrete need justifies its ABI and lifecycle complexity.  
**Reason:** This avoids multiple engine forks while allowing advanced features to be developed once and included only in builds that need them. It separates binary footprint from runtime CPU/memory cost and makes unavailable capabilities explicit rather than silently substituting behavior.

### DEC-021 — Separate build inclusion, scoped activation and demand-driven invocation

**Status:** Proposed architecture  
**Decision:** Treat source-tree availability, build-time module inclusion, runtime registration/activation, scoped applicability and demand-driven invocation as distinct stages. Resolve build inclusion from the capabilities required by the target game's shipped content and its toolchain, while keeping optional capabilities in the shared source tree. Allow runtime enabling at engine/world/region/material/source/receiver scope, but invoke algorithms only for relevant events or queries unless a module explicitly declares bounded continuous work. Classify execution domains as offline_tool, runtime or offline_and_runtime. Permit heavy models to run in an Offline Baker and ship compact baked data/runtime adapters instead of the heavy solver when valid. Do not use map-name branches; consume capability and material metadata.  
**Reason:** A terrestrial build should not carry ocean/space modules it never needs; a module present in an extended build should not run in unrelated regions; and an enabled capability should not waste CPU in the absence of a relevant event/query. Offline preprocessing can preserve advanced results without taxing the shipping runtime.

### DEC-022 — Data-driven world capability manifests and load-once preparation

**Status:** Proposed architecture  
**Decision:** Describe build targets, worlds, regions/acoustic spaces, materials, sources and receivers through versioned data manifests. Separate required, optional and present capabilities. Resolve target content requirements during the build pipeline; at runtime, parse and validate immutable authoring data on load/control threads, resolve references to typed handles/indices, prepare region/material capability sets and reuse them. Stream detailed region data as needed, process dynamic changes through revisions/deltas and invalidate only affected caches/bakes. Route work through typed events/queries and capability registries rather than repeated map-specific branches or full-world scans. Keep parsing, string lookup and dependency resolution out of real-time hot paths.  
**Reason:** Content data should tell the engine what is present, what is needed and where it applies. Preparing this information once per appropriate load boundary reduces repeated inference and unnecessary CPU/memory work while preserving local updates for dynamic worlds.

### DEC-023 — Shared Core with specialized, independently testable sub-engines

**Status:** Proposed architecture  
**Decision:** Keep one source tree divided into shared Audio Core/Runtime, specialized sub-engines, platform backends, offline tools, data and tests. Give each sub-engine clear file ownership, typed interfaces, dependency declarations, lifecycle/resource ownership rules and independent tests. Keep common output device management, mixer, scheduling and memory/resource ownership in shared services where justified; do not create duplicate full engine runtimes for each sub-engine. Create separate build targets where dependency and test boundaries justify them, not mechanically for every folder. Maintain an acyclic dependency graph.  
**Reason:** Specialized sub-engines make work easier to locate, evolve and test, while a shared Core prevents duplicated lifecycle, resource management and cross-engine synchronization.

### DEC-024 — Architecture baseline gate before production implementation

**Status:** Proposed process rule  
**Decision:** Before beginning production feature implementation, review and baseline the stable architecture contracts: Core ownership, sub-engine map, dependency direction, public interfaces, data schemas, capability semantics, build/runtime lifecycle, streaming/cache invalidation, threading/resource ownership, fallbacks, build matrix and acceptance tests. Do not freeze research-dependent physical equations, unvalidated model parameters or premature low-level data layouts; keep those versioned and extensible, and allow prototypes to test them without silently turning them into production contracts. Any change to a baselined contract requires an explicit change record and schema/interface migration plan where applicable.  
**Reason:** Stable interfaces should be designed once and extended rather than repeatedly rewritten, while unproven scientific and performance details must remain open to evidence.

### DEC-025 — Cooperative sub-engine workers with shared Runtime coordination

**Status:** Proposed architecture  
**Decision:** Sub-engines may execute independent tasks in parallel under a shared Audio Runtime/Task Scheduler. Each module retains ownership of its implementation and private state, receives typed immutable inputs or lifetime-safe handles, and returns revision-tagged result messages. Runtime coordinates dependencies, priorities, deadlines, cancellation, validation, deterministic commit points and routing of results. This is cooperative decentralized execution within one process, not a peer-to-peer network across machines. No module writes directly into another module's private state or World ECS. General worker tasks never block Audio Callback.  
**Reason:** This permits specialized systems to work independently and concurrently while preserving consistent ownership, synchronization, deterministic behavior and real-time safety.

### DEC-026 — Precomputed static acoustic map data with sparse runtime preparation

**Status:** Proposed architecture  
**Decision:** Prefer computing static geometry/material/acoustic-space data during offline content cooking/baking, then validate and load compact manifests/indices/region data at runtime. Do not assume a dense record for every world coordinate. Select region, portal, material and adaptive/sparse probe representations according to geometry complexity and benchmark results. Use compression, shared immutable profiles, region streaming, bounded caches and local revision-based invalidation. Dynamic entities, moving barriers, excavation, flowing media and new events remain runtime inputs and update affected regions only. A valid bake must identify its source geometry/material hashes and schema/baker/model versions.  
**Reason:** Reusing static precomputed results avoids repeated analysis and large per-frame scans, while sparse/streamed data controls working memory and local invalidation preserves correctness in a dynamic world.

### DEC-027 — World events, propagation, receiver detection and player output are separate

**Status:** Proposed architecture  
**Decision:** Represent event occurrence as a world fact independent of player presence, camera visibility or player output. Propagation advances event/signal summaries through the world over time. Each receiver then gets its own arrival result and detection/recognition outcome according to location, modality, hearing/sensor profile, masking and attention; AI/Gameplay owns the reaction decision. Player rendering independently generates/mixes only the signal arriving at the player. Player Master/Mute/output-device state must not alter event occurrence, propagation or creature perception. Do not generate PCM for every world event or every distant receiver when a compact stimulus/propagation representation is sufficient.  
**Reason:** The player is one receiver among many, not the cause or center of world simulation. Distant low-level sound may reach the player while nearby creatures receive stronger stimuli, and events must still affect creatures when the player cannot hear them.

### DEC-015 — Cross-modal sensing preserves the original physical signal domain

**Status:** Proposed architecture  
**Decision:** Permit sensor/creature mappings from acoustic information to visual/haptic output and from optical information to audio-like representations. Treat these as sensing, feature extraction and sonification/visualization, not as physical conversion of light into pressure waves or sound into light in the world. Distinguish passive acoustic localization from active echolocation/sonar; model emitted pulses, usable echoes, medium requirements, absorption, noise and the possibility that pulses reveal the emitter.  
**Reason:** Environment-specific sensory strategies can add meaningful gameplay while preserving physical causality and honest sensor limitations.

### DEC-028 — Physical world events and acoustic propagation form a causal chain without sharing ownership

**Status:** Proposed architecture  
**Decision:** Represent physical disturbances, propagation channels, receiver outcomes and secondary world events as related but distinct records. World Physics/Gameplay owns object state transitions such as fracture, tree fall and slope collapse. Audio/propagation systems provide typed pressure/vibration estimates and receiver results but do not mutate object state directly. Each important secondary event receives a new identity and parent/causal-chain reference.  
**Reason:** An event may cause physical change even when no listener exists, and the resulting impact may create a new audible event. Keeping ownership separate prevents volume/PCM playback from becoming an accidental physics command and enables natural-disaster chains.

### DEC-029 — Multiplayer shares world causality but not receiver perception

**Status:** Proposed architecture  
**Decision:** Maintain one authoritative shared event/world state. Evaluate arrival, detection, recognition and attention for each player/creature/sensor using that receiver's position, profile and current state. Separate stable sensory traits from temporary condition, attention, habituation and learned familiarity. Shared world changes and gameplay-relevant perception require authority validation; PCM and output-device behavior remain client-local.  
**Reason:** Players can receive different outcomes from the same event without duplicating the world simulation or allowing local audio settings to alter shared gameplay.

### DEC-030 — Acoustic bake is a spatial prior for sensors, not a live measurement

**Status:** Proposed architecture  
**Decision:** Permit instruments to reuse baked geometry/material/portal/probe data when interpreting live acoustic or vibration measurements. A device remains a bounded receiver or active emitter/receiver with explicit bandwidth, sensitivity, noise, dynamic range, directionality, calibration and uncertainty. Dynamic world revisions must be reflected in sensor queries.  
**Reason:** Prepared map data can support future player equipment without granting omniscient knowledge or bypassing sensor physics and limitations.

### DEC-031 — Propagation velocity, attenuation, spectrum and audibility are separate

**Status:** Proposed architecture  
**Decision:** Represent propagation speed/arrival time, energy attenuation, frequency-dependent transmission, boundary interaction and receiver detection as separate but connected quantities. Use medium- and modality-specific fields. Do not assume that ordinary air propagation speed varies strongly across audible frequencies; only model dispersive speed when the selected medium model supports it.  
**Reason:** A low-frequency component may survive a path better in a given environment without being faster or automatically clearer. Receiver bandwidth, hearing thresholds and masking determine detection after propagation.

### DEC-032 — Reuse authoritative world state; keep sensor estimates derived

**Status:** Proposed architecture  
**Decision:** Hazard tools, receivers and creatures reference the same authoritative World/Environment state and shared propagation fields. They may retain observations, baselines, estimates, confidence and warning/perception state, but must not duplicate physical variables such as water level, snowpack state, wind or volcanic pressure inside Audio or each device. Missing world variables must be added to the authoritative owning system if approved.  
**Reason:** One consistent world truth prevents devices, AI and audio from simulating contradictory environments.

### DEC-033 — Early warnings are multimodal estimates, not omniscient predictions

**Status:** Proposed architecture  
**Decision:** Separate hazard state, precursor/event generation, propagation, sensor observations, feature extraction, hazard inference, warning policy and response. Combine only evidence actually available to each sensor/system; communicate confidence, uncertainty, limited lead time, false alarms and unavailable data. Distinguish early detection of an event already underway from prediction before an event begins.  
**Reason:** A sound or vibration alone cannot measure every hazard variable or guarantee an exact future event.

### DEC-034 — Creatures use shared environmental signals and locomotion-derived stimuli

**Status:** Proposed architecture  
**Decision:** Creatures consume the same world propagation fields as players/devices with species- and individual-specific receiver profiles. Player and creature movement emissions derive from authoritative locomotion/contact/material state, not camera visibility. AI/Gameplay owns behavioral response.  
**Reason:** This supports natural detection and different creature behavior without duplicating simulation or making world events player-centric.

### DEC-035 — Separate hazard probability, forecast, early warning and incident detection

**Status:** Proposed architecture  
**Decision:** Treat long-term hazard assessment, probabilistic forecast within a time window, unrest/anomaly monitoring, early warning after event onset, and immediate incident detection as distinct products. Earthquake plate/fault data may inform long-term probabilities but must not be presented as reliable deterministic prediction of date/time/location/magnitude. Volcanic forecasts may update probabilistically from multi-channel unrest monitoring.  
**Reason:** Different phenomena have different precursor visibility and forecast horizons; mixing them creates false certainty and misleading warnings.

### DEC-036 — Preserve a sudden-incident path when no forecast evidence exists

**Status:** Proposed architecture  
**Decision:** Unknown creatures, sudden explosions/collapses and late-detected external impacts may enter through incident detection after the first observable event. The system must not invent a prior warning without evidence; it must distribute the actual event and its propagated consequences as soon as available.  
**Reason:** Preparedness and monitoring reduce risk but cannot eliminate surprises or guarantee advance notice.

### DEC-037 — One authoritative world state; consumers share references and derive observations

**Status:** Proposed architecture  
**Decision:** World/Environment/Physics remain the owners of physical facts, while Acoustic/Physical Propagation owns propagation fields. Sensors, AI and player equipment reuse handles/snapshots/queries and may retain bounded derived observations, feature summaries, estimates and warnings with provenance/revisions. They must not maintain duplicate copies of physical variables or a parallel environment simulation.  
**Reason:** Reuse should reduce contradictory state and work, not prohibit the small derived results needed to interpret data.

### DEC-038 — Consequential events should emerge from rules and physical state, not require authored sequences

**Status:** Proposed architecture  
**Decision:** Permit unplanned world events when general simulation rules and current material/force/state conditions cross valid transitions. Preserve event IDs and causal lineage. Content may define world/material/source parameters and rules, but need not script the event at an exact time/location.  
**Reason:** This creates believable surprises and meaningful consequences from player, creature and environmental actions.

### DEC-039 — Sound energy, vibration and mechanical loading remain distinct causal channels

**Status:** Proposed architecture  
**Decision:** No physical collapse may be triggered solely by PCM/mixer loudness. Any acoustic/mechanical effect must be supported by source energy, pressure/vibration coupling through the medium, and body/material thresholds. Ordinary creature calls are not treated as reliable avalanche triggers; indirect locomotion/loading chains are supported. Exceptional fictional sources may use explicit physical emission profiles.  
**Reason:** Keep emergent gameplay grounded in cause and effect without equating presentation volume with physical force.

### DEC-040 — Creature acoustic memory is individual, receiver-local and separate from AI action

**Status:** Proposed architecture  
**Decision:** A world event is not automatically stored by every creature. A durable memory trace may form only from what that receiver detected/attended/encoded; the trace may preserve an acoustic pattern while source identity and cause remain unknown. Memory retention/retrieval depends on salience, context, attention, repetition, learned outcomes and individual traits, not age alone. Retrieval informs AI but does not dictate behavior. Observed group panic is a separate social cue, not proof that the observer heard the original sound.  
**Reason:** Preserve individual experience, uncertainty and behavioral diversity without granting creatures omniscient world history or uniform species-wide reactions.

### DEC-041 — Event investigation preserves causal uncertainty and decision provenance

**Status:** Proposed architecture  
**Decision:** Keep authoritative world-event causality, receiver observations, individual memory, AI decision provenance and investigator hypotheses as distinct linked records. Record structured factors/reason codes and policy/data versions rather than invented internal monologues. Distinguish confirmed causal links from coincidence, inference, unresolved hypotheses and contradicted claims. Player access is limited to discovered evidence; developer diagnostics may inspect recorded simulation traces. Use bounded event-triggered capture and persistence.
**Reason:** Make emergent events and divergent creature decisions understandable and debuggable without granting omniscient knowledge or falsely attributing causes.

### DEC-042 — Acoustic data is a reusable world-information product for multiple consumers

**Status:** Proposed architecture  
**Decision:** Treat source emissions, propagation fields, event history, receiver observations, memory traces and investigation results as valuable but distinct information products. Map/content tools, World/Environment/Physics, developer diagnostics, players/equipment and creature receivers may reuse shared authoritative IDs/handles/snapshots/revisions, but receive different scoped information. Audio does not own geometry, material state, creature memory or AI decisions. Preserve provenance, uncertainty, access boundaries, inactive-region persistence and bounded storage/queries.
**Reason:** Make acoustic simulation useful to the full world and its inhabitants without turning Audio into the owner of every subsystem or duplicating physical truth.

## 6. Observations and hypotheses

This section preserves important ideas that require investigation.

### OBS-001 — Acoustic world should follow excavated geometry

**Observation:** The planned map system may represent the world as a solid 3D volume that can be carved to form trenches, caves, mines and tunnels.  
**Implication:** Geometry changes should affect acoustic paths, spaces, portals and reverberation automatically.  
**Status:** Accepted architectural requirement; dependent on World Engine design.

### OBS-002 — Sound propagation and AI hearing should share a model

**Observation:** The same source event may be heard by the player and detected by creatures.  
**Implication:** Share propagation estimates while keeping listener perception and output rendering separate.  
**Status:** Accepted requirement.

### OBS-003 — Carnivores ambient audio needs archival analysis

**Observation:** Original games contain ambient sounds and sound resources whose use and differences between versions may reveal intended soundscape behavior.  
**Action:** Audit Soundfx/Huntdat resources and map/event references across Carnivores 1998, Carnivores 2 and Ice Age.  
**Status:** Planned research; no conclusions recorded here yet.

### OBS-004 — Multiple physical and derived signal domains

**Observation:** Planetary atmospheres, plasma measurements, seismic events, stellar oscillations and astronomical datasets can produce either physical acoustic waves or signals that are converted into audible representations. These categories are not interchangeable. Fractional-dimensional models also appear in research on fractal porous acoustic media.  
**Action:** Research and document an optional adapter/sonification architecture without expanding the core implementation scope.  
**Status:** Exploratory; see document 05. Core Carnivores work remains 3D terrestrial and enclosed-space acoustics.

### OBS-005 — Fractional material properties as a bounded 3D extension

**Observation:** Fractional/fractal acoustic models exist for certain porous media, including research using fractional-order wave models and studies comparing fractal-medium predictions with measurements on open-cell polyurethane foams. This does not make a generic 2.5D setting valid for arbitrary rocks or cave walls.  
**Action:** Define an optional material-response adapter and an offline proof of concept; require an explicit model, parameter meaning, calibration range and reference data.  
**Status:** Proposed / Deferred; see document 06.

### OBS-006 — Precomputed acoustic map data

**Observation:** Static geometry-derived reflections/reverb and spatial acoustic information may be expensive to calculate repeatedly during gameplay. Probe-based baking provides a practical precedent, while dynamic sources and excavatable geometry still require runtime updates.  
**Action:** Design a bake pipeline that creates static acoustic regions/spaces/portals/probes and validated response data, followed by runtime lookup and local invalidation.  
**Status:** Proposed architecture; see document 07. No implementation or performance gain is claimed yet.

### OBS-007 — Player-independent acoustic ecology

**Observation:** Events outside the player's view or hearing range may still be detected by creatures and alter world state. Rendering culling must not be confused with simulation culling.  
**Action:** Specify world acoustic stimuli, regional propagation, hearing profiles and simulation LOD under ECS/DOD.  
**Status:** Proposed architecture; see document 08.

### OBS-008 — Receiver-dependent hearing and sensor-mediated perception

**Observation:** A sound event is not universally audible. The player and each creature may have different frequency sensitivities and detection thresholds; some signals may be missed by all biological listeners but measured by a dedicated device. Local materials, media, geometry and noise conditions also alter the spectrum that reaches each receiver.  
**Action:** Define spectral source profiles, frequency-dependent propagation summaries, listener response curves, masking and bounded sensor profiles with documented translation to player-readable output.  
**Status:** Proposed architecture; see document 09.

### OBS-009 — Individual sensory diversity and acoustic familiarity

**Observation:** Individuals of the same species and age may vary in hearing traits, vigilance, task load, habituation and experience. An experienced resident may distinguish familiar environmental patterns that a newcomer cannot classify, even when both receive comparable acoustic signals.  
**Action:** Separate stable hearing traits from current attention, habituation, learned recognition and AI response policy; test each layer independently.  
**Status:** Proposed architecture; see document 10.

### OBS-013 — Natural source sounds require different mechanism-specific models

**Observation:** Realistic-sounding world audio cannot be generated by one universal algorithm. Impulsive sources, biological calls, flowing water and volcanic processes arise from different source mechanisms and may excite different physical media. Research literature provides reduced-order approaches such as source-filter vocal models, bubble oscillator fluid synthesis, transient source signatures and volcanic infrasound characterization.  
**Action:** Define a shared source-profile contract, then prototype and validate distinct generator families against reference recordings/measurements. Start with bounded models and measure perceptual/physical errors before increasing complexity.  
**Status:** Proposed research/prototype; see document 13. No generators have been implemented or calibrated yet.

**Observation:** A source can have known emission properties and authored semantic significance before it is played. Large phenomena may be better represented by distributed procedural fields, small localized features by recordings, and complex changing environments by a hybrid of procedural beds and recorded details. One event may also couple to airborne and ground/structure vibration channels.  
**Action:** Define source-emission profiles separately from measured asset profiles, semantic tags with provenance, receiver-specific interpretation, authoring range hints, and a common Recorded/Procedural/Hybrid source contract.  
**Status:** Proposed architecture; see document 12. No runtime profile loader, procedural source model or hybrid mixer implementation exists yet.

**Observation:** A region may use one or more recorded/composite assets (for example, forest ambience) to create a living atmosphere without creating corresponding creature entities. A single file may represent a distributed field or recorded acoustic scene rather than a point emitter.  
**Action:** Define asset inspection and offline feature analysis, calibration/provenance, region-field spatialization, loop/streaming behavior, and optional explicitly reviewed event annotations for AI. Keep PCM playback separate from compact AI Stimuli.  
**Status:** Proposed architecture; see document 11. No parser/analyzer/playback implementation exists yet.

### OBS-010 — Cross-modal perception and environment-specific sensory strategies

**Observation:** Low visibility, strong masking, highly absorptive spaces or lack of an acoustic medium may favor different sensing strategies. Acoustic information may be visualized; optical information may be sonified; some creatures may use passive localization or active echolocation. These mappings do not change the original physical signal domain.  
**Action:** Define modality-specific sensor inputs, mapping profiles, uncertainty and environment limits. Distinguish anechoic/high-absorption spaces from vacuum/no-medium conditions.  
**Status:** Proposed architecture; see document 10.

### OBS-014 — Weapon design as a procedural acoustic source

**Observation:** A weapon's sound can be generated from a source model bound to its design and runtime discharge state, rather than requiring one launch recording per weapon. The visible model can provide anchors and selected geometry, but needs an authored acoustic proxy/descriptor for mechanical behavior, material response, resonance and directivity; visual triangles alone are not a sufficient physical/acoustic description.

**Action:** Specify a weapon-bound AcousticSourceProfile extension and a timestamped discharge event contract. Decompose the event into muzzle impulse, optional mechanical action, conditionally applicable moving projectile wave, optional contact vibration, and separate world impacts. Pass each contribution through the common propagation/receiver system.

**Status:** Proposed architecture; documented in document 13, section 8.1. No parser, weapon acoustic proxy tool or procedural generator has been implemented.

### OBS-015 — Composed weapon acoustics and optional recorded/hybrid identities

**Observation:** A weapon's acoustic result can depend on the weapon design, ammunition, projectile and muzzle-mounted device, while the projectile's moving acoustic contribution depends on the authoritative runtime ballistic state. These inputs must remain independently reusable rather than be collapsed into one generic weapon-power value. Muzzle devices also have different acoustic roles and cannot be represented as a universal gain adjustment.

**Action:** Define typed Weapon, Ammunition, Projectile and Muzzle Device Acoustic Profiles, then resolve compatible references into a runtime weapon acoustic configuration. Preserve a common propagation/receiver path for Procedural, Recorded and Hybrid source modes. Permit fictional weapons to use authored-relative procedural parameters and/or distinctive external recordings without pretending they have real-world calibration.

**Status:** Proposed architecture; documented in document 13, section 8.1.6–8.1.8. No configuration resolver or generator has been implemented.

### OBS-016 — Unified source tree with selectable capabilities

**Observation:** The engine may grow to include advanced procedural source models, acoustic propagation extensions, recorded/hybrid paths, specialized sensors, research models and offline tools. Requiring all of them in every game build would create unnecessary binary size, dependencies and potential runtime cost; maintaining separate engine source variants would create duplication and drift.

**Action:** Keep one modular source tree. Define Core and optional Feature Module contracts, central build-time inclusion, runtime activation/deactivation, per-source/per-region model selection, dependency validation, lifecycle safety and measured resource budgets. Distinguish a module being absent from a build, present but disabled, initialized, and active.

**Status:** Proposed architecture; documented in document 14 and summarized in the main specification. No module manager, manifest resolver or build profiles have been implemented.

### OBS-017 — Build inclusion, scoped activation and on-demand invocation are separate decisions

**Observation:** A capability can exist in the source tree, be excluded or included in a particular build, be initialized or enabled at runtime, apply only to particular worlds/regions/materials/sources, and still need to be invoked only when an event or query requires it. These stages have distinct resource and content implications. Some expensive capabilities may be needed only by offline preprocessing, with Runtime consuming baked data.

**Action:** Define content capability inventories and required/optional capability metadata; resolve build inclusion from target content; separate runtime lifecycle from scoped applicability; define demand-driven invocation contracts; and classify execution domains as offline_tool, runtime or offline_and_runtime.

**Status:** Proposed architecture; documented in document 14 v0.2.0 and main specification v1.3.0. No capability inventory tool, manifest resolver, scoped registry or dispatcher has been implemented.

### OBS-018 — World data should drive capability preparation and modular work routing

**Observation:** Repeatedly asking every subsystem which map, cave, material or region it is processing would create unnecessary checks and duplicate knowledge. A versioned content/world/region/material manifest can describe what is present and which capabilities are required, while runtime state supplies dynamic changes. Preparing this data at load boundaries and retaining handles/indices/capability sets allows the engine to route actual events and queries to only the relevant sub-engine. Specialized code modules also need clear ownership boundaries to avoid a monolithic implementation or duplicated mini-runtimes.

**Action:** Define data schemas and content inventory, build requirement resolution, runtime snapshots/indices/streaming, local invalidation, typed dispatch and a shared-Core/sub-engine ownership map. Add an architecture review gate before production implementation.

**Status:** Proposed architecture; documented in document 15 and integrated into main specification v1.4.0. No data resolver, runtime module registry, dispatcher or sub-engine implementation exists.

### OBS-019 — Sub-engines should cooperate through scheduled tasks and revision-safe results

**Observation:** Specialized sub-engines need independent ownership and may run on separate workers, but uncoordinated direct calls/writes create races, stale state and dependency cycles. A shared scheduler can dispatch independent work and integrate results using immutable inputs, task IDs, revisions, timestamps and commit rules.

**Action:** Define task classes/priorities, dependency graph, result messages, cancellation/back-pressure, deterministic commit points, and worker ownership boundaries. Keep Audio Callback isolated from general worker completion.

**Status:** Proposed architecture; documented in document 15 v0.3.0 and main specification v1.5.0. No task scheduler or worker/result protocol is implemented.

### OBS-020 — World events exist independently of player audibility and rendering

**Observation:** A sound event can occur far from the player, propagate through the world, and be detected by nearby creatures even if the player hears nothing. The same event may reach the player only as a faint distant residue. Event occurrence, propagation, receiver arrival/detection, AI reaction and player PCM output are distinct states and must not be controlled by one player-centric audibility flag.

**Action:** Preserve a world event/stimulus record, propagate compact summaries over the relevant region/medium model, evaluate each receiver independently, and branch player rendering separately. Maintain player-independent simulation LOD and event persistence for unloaded/dormant regions.

**Status:** Proposed architecture; expanded in document 08 v0.3.0 and document 15 v0.3.0. No propagation/event runtime is implemented.

### OBS-021 — Physical disturbance can matter without audible perception

**Observation:** A seismic or other mechanical disturbance may alter a tree, rock, slope or structure even if no player or creature hears it. A later fracture/fall/impact can generate a separate sound event that nearby receivers do hear.  
**Action:** Define the physical-to-acoustic coupling boundary, supported vibration channels, body-response inputs, event lineage and secondary-event lifecycle. Never use PCM volume alone as a physical force.  
**Status:** Proposed architecture; documented in documents 08 and 16. No World Physics coupling or cascade runtime is implemented.

### OBS-022 — Multiplayer listeners share events but not necessarily perception

**Observation:** Players at different positions or with different hearing traits, equipment, attention and regional experience may detect or recognize the same event differently. A resident may understand a familiar sound pattern better than a newcomer without receiving a physically stronger signal.  
**Action:** Define server-authoritative world/event state, per-player Receiver Profiles, shared propagation reuse, validated perception results and client-local rendering.  
**Status:** Proposed architecture; documented in document 16. No multiplayer or receiver runtime is implemented.

### OBS-023 — The same acoustic map can contain very different propagation environments

**Observation:** Different regions and media can produce different arrival times, energy loss, spectral filtering, boundary interactions and wave modes. A high/low frequency component may be preserved or weakened according to the path, while different players, creatures and instruments detect the result according to their own receiver models. A seismic device must query ground-motion channels rather than player PCM.  
**Action:** Define sparse heterogeneous propagation fields, medium-specific query contracts, environmental overlays, and receiver/sensor stages. Validate speed and attenuation separately.  
**Status:** Proposed architecture; documented in document 17 and integrated into documents 15, 16 and the main specification. No propagation field solver or sensor implementation exists.

### OBS-024 — Shared simulation data can support multiple hazard tools and biological receivers

**Observation:** A single authoritative world state and set of propagation fields can support warning devices, player receivers and creature sensing. Sensor observations and hazard estimates are derived states, not duplicate physical variables. Different hazards require different evidence; audio/vibration may corroborate water, snow, wind or volcanic state but cannot substitute for variables that only World/Environment systems know.  
**Action:** Define shared handles/revisions, hazard evidence fusion, warning confidence, localization limits, receiver profiles and locomotion-derived stimuli.  
**Status:** Proposed architecture; documented in document 18 and linked to documents 08, 09, 15, 16 and 17. No hazard warning or creature sensing runtime exists.

### OBS-025 — Hazard knowledge has multiple time horizons and must retain an unheralded-event path

**Observation:** Geologic/tectonic history and plate/fault motion can inform long-term earthquake probabilities, while current volcanic unrest can support rolling probabilistic forecasts from continuous multi-sensor monitoring. Neither should be confused with post-onset early warning. External impacts, explosions or unknown creatures may provide no detectable precursor and need an immediate incident path. Players and creatures can consume the same underlying evidence while receiving different subsets and forming different estimates.  
**Action:** Define the World Hazard Evidence Contract, per-family adapters, evidence provenance, confidence, time horizon, receiver access and sudden-incident handling.  
**Status:** Proposed architecture; documented in document 19 and linked to document 18. No hazard assessment or warning runtime exists.

### OBS-026 — Data reuse can produce new information without duplicating the world simulation

**Observation:** The same authoritative world variables and propagation fields can be reused by multiple consumers. Each consumer can derive a local reading, feature summary, estimate or warning without creating a second physical model. Unexpected events may emerge from player/creature actions and environmental/material state even when no scripted event was authored for that time and place.  
**Action:** Define shared references, derived-result lifetime/provenance, emergent physical transitions, causal diagnostics and distinct force/pressure/vibration channels.  
**Status:** Proposed architecture; documented in document 20 and integrated into documents 19, the main specification and roadmap. No runtime implementation exists.

### OBS-027 — Heard events and remembered events are not the same; memory is individual

**Observation:** Two conspecifics may receive the same acoustic stimulus yet differ in attention, encoding, retention, later retrieval and behavior. One individual may retain a salient unknown sound for many days, while another does not form a durable trace from a more recent exposure. Seeing other creatures flee can change behavior without the observer hearing the original source.  
**Action:** Define receiver-local acoustic observations, episodic traces, generalized patterns, learned associations, confidence/unknown-source handling, bounded retention and separate social observations. Keep AI action separate from memory retrieval.  
**Status:** Proposed architecture; specified in document 10 v0.2.0 and integrated into the main specification and roadmap. No individual-memory or learning runtime is implemented.

### OBS-028 — Investigation must distinguish event truth, individual knowledge and inferred explanation

**Observation:** Players may mistake temporal coincidence for physical causation, while developers may need to inspect the actual recorded world/AI chain. Different creatures can hear, ignore, remember and react differently; their individual decisions may produce collective outcomes without a uniform group policy. A player should be able to build and revise hypotheses from discovered evidence, including cases where the cause remains unknown.
**Action:** Define an event/evidence graph, per-receiver observation traces, AI decision provenance, investigation access tiers, causal confidence/status and bounded trace retention. Test misleading correlations, incomplete evidence, contradictory observations and different audience views.
**Status:** Proposed architecture; specified in document 21 and integrated into the main specification, Doc10, roadmap and status log. No investigation or decision-trace runtime exists.

### OBS-029 — Acoustic simulation provides shared information to multiple world consumers

**Observation:** Acoustic source/propagation data and its derived observations are useful beyond player audio. Map/content tools can use geometry/material inputs and baked acoustic results; World/Environment/Physics can use explicitly typed disturbance evidence; developers can inspect causal and decision traces; players can investigate discovered evidence; and creatures form receiver-local observations and memories. These consumers share world truth but must not receive identical knowledge.
**Action:** Define a common information lifecycle and consumer-specific access contracts with provenance, revisions, uncertainty, persistence/LOD and bounded cost. Preserve subsystem ownership and distinguish authoritative facts from observations, memories, estimates, hypotheses and presentation.
**Status:** Proposed architecture; documented in document 22 and integrated into the main specification, roadmap and status log. No multi-consumer data pipeline or runtime integration exists.

## 7. Open questions

- What C standard and compiler matrix will be the baseline?
- What is the engine's coordinate convention and world-unit scale?
- Which Windows audio backend best fits the core?
- Which Android backend should be evaluated later?
- TOML or JSON, or both with distinct purposes?
- What PCM internal format and channel strategy?
- How many frequency bands are sufficient for the first acoustic model?
- Should source and receiver response profiles use continuous curves, lookup tables or hybrid representations?
- Which species-specific hearing ranges and threshold curves can be grounded in references, and which are deliberate gameplay choices?
- Which acoustic sensor devices and inaudible-signal translation modes belong in the initial gameplay scope?
- What minimal individual-attention and habituation model produces believable reactions without becoming a costly neural simulation?
- How should learned acoustic familiarity and memory decay be represented and bounded?
- What compact feature set supports receiver-local episodic acoustic memory without retaining raw PCM?
- How should memory encoding depend on detection, attention, salience, context and individual traits?
- How should uncertain acoustic matches retrieve memories without falsely revealing source identity or cause?
- How should AI combine retrieved memory, current needs, risk state and social observations?
- Which social cues should influence a creature that did not hear the original event, and how is that observation kept separate from acoustic memory?
- Which event/cause links can World Physics assert authoritatively, and which must remain inference or unknown?
- What decision factors/reason codes provide useful AI explanation without locking the engine to one AI algorithm?
- Which traces are available to the player, and which are reserved for developer diagnostics?
- How should causal hypotheses retain supporting and contradictory evidence over time?
- What persistence and per-region/per-individual budget is justified for event and decision traces?
- Which snapshots, random seeds and policy/data versions are required for meaningful deterministic replay?
- Which acoustic/propagation data should be exposed to map-authoring tools, and in what representation?
- What are the consumer-specific access rules for map tools, World Simulation, developer diagnostics, players and creatures?
- Which world/event histories must persist across inactive regions, and what summary/LOD policy preserves important causal outcomes?
- Which shared identifiers, revisions and invalidation rules unify static bake data, dynamic world changes and receiver observations?
- What data can be retained as compact evidence without retaining raw sound or duplicating authoritative world state?
- Which regions should support active sonar, passive localization, acoustic-to-visual or optical-to-audio strategies?
- How should uncertainty be presented when sensors localize sources through snow, fog, reflections or strong absorption?
- How will World Engine expose spaces and portals?
- Which approximation is suitable for irregular caves and long tunnels?
- What is the per-frame geometry query budget?
- Which audio assets require streaming versus full decode?
- Which asset types should use point, area, region-field or recorded-field spatialization?
- Which waveform features and analysis-window sizes are useful for masking and AI without excessive sidecar size?
- How will calibrated physical levels be represented separately from digital loudness and authored simulation levels?
- How should wet/field recordings avoid double reverberation and incorrect point localization?
- Should Acoustic Cue Tracks be hand-authored, imported or generated and reviewed?
- Which semantic cue vocabulary is stable enough for content, and which tags remain game-specific?
- How should source emission profiles express calibrated physical values versus authored levels?
- Which vibration modalities can the initial World Engine expose reliably?
- How should hybrid procedural/recorded layers avoid correlated duplicate energy and event duplication?
- How should source range hints interact with acoustic LOD without suppressing physically plausible propagation?
- Which source generator should be prototyped first, and what reference assets/measurements are available?
- Which source mechanisms can World Simulation expose as stable typed inputs (flow, impacts, creature vocal effort, volcanic activity)?
- What acceptable error/perceptual targets distinguish a game-quality reduced-order model from a research-grade coupled simulation?
- Which build tool and module manifest format should implement build-time feature selection?
- Which capabilities belong in mandatory Core, and which should be optional Feature Modules?
- Which modules can be enabled/disabled live, and which require source, region or engine reinitialization?
- What build matrix gives useful coverage without multiplying CI time unnecessarily?
- How will world/level content declare required versus optional capabilities?
- Should build inclusion be derived automatically from content inventory, explicitly selected by a product profile, or combine both with validation?
- Which modules require only engine/world initialization, and which need per-region/material/source activation?
- Which modules are event-driven, query-driven, continuous/bounded-rate, or bake/lookup-only?
- Which advanced models should run exclusively in Offline Tools, with baked results consumed by the game?
- Which schemas and stable architecture contracts must be baselined before production implementation?
- What minimum Core responsibilities are shared by all sub-engines?
- Which sub-engine boundaries justify independent build targets, and which should remain internal file groups?
- How should manifests be versioned and migrated without forcing a full-world recook for every compatible extension?
- What are measurable quality and latency targets?

- What queue capacities and overflow policies preserve important world events under load?
- Which results can be merged/coalesced, and which event identities must remain distinct?
- What receiver spatial-index strategy finds relevant creatures without testing every event against every entity?
- Which player-hearing presentation threshold belongs to game audio design, separate from device Master/Mute controls?
- What compact propagation summary is sufficient for dormant regions without retaining PCM waveforms?
- Which physical disturbance quantities must World Physics expose to evaluate tree fracture, rockfall and slope instability?
- Which secondary events require unique IDs, and which small repeated disturbances can be coalesced safely?
- What event/cascade budgets and hysteresis policies preserve important world outcomes under load?
- Which multiplayer perception outcomes affect authoritative Gameplay and which remain client-local presentation?
- How should per-player hearing traits, temporary conditions, equipment and learned regional familiarity be persisted and replicated?
- Which first acoustic instrument should consume baked map data, and what uncertainty/calibration fields must it expose?
- Which propagation channels and wave modes should the first heterogeneous field model support?
- Which environmental variables materially affect each selected propagation model, and which should remain out of scope?
- How should arrival-time error and per-band attenuation error be measured independently?
- Which representation balances sparse field accuracy, cache size, streaming and query latency?
- What ground-motion units and calibration reference should a first seismic instrument use?
- Which hazard-relevant world variables are already simulated, and which would require an authoritative World/Environment feature?
- Which evidence channels are sufficient for each warning type, and how should confidence/false alarms be handled?
- What localization can one handheld receiver support versus a multi-station network?
- Which environmental signal modalities can each creature species/individual perceive?
- How should each hazard family distinguish long-term probability, rolling forecast, unrest and post-onset early warning?
- Which hazards can enter only through incident detection because no reliable precursor exists?
- What evidence/provenance fields are required to audit a warning decision?
- Which world variables and propagation fields can be reused by reference, and which derived observations require bounded storage?
- Which material/force transitions should create emergent events in the first prototype?
- What physical coupling evidence is required before sound or vibration can influence structural/snowpack failure?
- Which locomotion/contact parameters should affect movement emissions on each surface?

Every resolved question should become a numbered decision in this document.

## 8. New task / change request template

Copy this template when adding work:

### TASK-XXX — Short title

- **Status:** Captured / Planned / In Progress / Review / Done / Blocked / Deferred
- **Date added:**
- **Origin:** User observation / research / bug / architecture / test
- **Goal:**
- **Context and evidence:**
- **Affected subsystem(s):**
- **Dependencies:**
- **Proposed approach:**
- **Alternatives considered:**
- **Acceptance criteria:**
- **Tests / verification:**
- **Related files / commits / PRs:**
- **Outcome and follow-up:**

## 9. Update policy

Update this file whenever:
- a task changes state;
- a test is run and its result matters;
- a design choice is accepted or rejected;
- a hypothesis gains or loses evidence;
- an implementation or benchmark is completed;
- a dependency blocks progress;
- a new feature or expansion is approved.

Prefer adding a dated entry rather than silently replacing historical context. Correct errors explicitly and retain the reason for important reversals.

---



---

## Final repository and documentation baseline — 2026-12-20

**Closure scope:** Repository organization, canonical project-tree consolidation, journal placement, branch topology and documentation navigation. This does not mean that all acoustic research or Audio Engine design work is complete.

### Verified closure results

- main is the only remaining branch.
- PR #1 is closed and merged; the former docs/audio-engine-foundation reference was subsequently deleted.
- The merge commit preserves both histories; deleting the redundant branch name did not remove the commits reachable through main.
- The canonical project tree and ownership boundaries are in place.
- The Audio Engine specification and all 22 supporting documents are in their canonical directory and indexed.
- The Project Journal and Audio Engine Journal have distinct scopes and canonical locations.
- The root README, directory indexes and project workflow references are present.
- 44 Markdown files were inspected for conventional inline relative links. All 86 discovered local path targets resolved. External URLs and heading-fragment targets were not part of this path-existence check.
- The implementation status remains honest: no runtime, device backend, resource decoder, mixer, acoustic solver or production test suite is claimed as implemented.

### Work that remains intentionally outside this closure

- Audio fundamentals research and technical review of draft models.
- Selection and verification of the C language standard, compiler and build system.
- Public/internal API design, runtime lifecycle and module boundaries.
- Windows output proof of concept, resource handling, mixing, spatial audio and acoustic propagation.
- Platform expansion, including Android, after the initial backend boundary is proven.

### Phase decision

**M0 — Repository and documentation foundation: Done / Verified.**

The next phase is **Audio Engine Development Environment and Executable Foundation**. It begins with toolchain and build-system evaluation, followed by the source/header layout, runtime lifecycle, test foundation and a minimal buildable executable. Research tasks not required to block this foundation remain tracked in the roadmap and are not silently marked complete.


## 20. Layered testing and evidence policy — DEC-TEST-001

**Recorded:** 2026-12-20  
**Decision:** Adopted as a development-process rule.  
**Implementation status:** Documentation only; no test harness, test result or runtime test is claimed by this decision.

Audio Engine verification is divided into four distinct layers:

1. **Code Structure and Quality Review:** continuous review of source organization, API boundaries, dependency direction, ownership/lifetime, errors, compiler diagnostics and static analysis. It is not evidence of runtime correctness.
2. **Experimental and Exploratory Tests:** isolated, hypothesis-driven prototypes and measurements. These are recorded as `EXP-AUDIO-NNNN` under `journal/experiments/`; a prototype result does not automatically become an accepted production feature.
3. **Build and Execution Verification:** incremental, component-scoped build/run checks after a runnable artifact exists. It may include lifecycle, resource, backend, output, focused unit and post-fix checks. It does not authorize a full-engine test campaign before 1.0.
4. **Comprehensive Audio Engine Qualification:** starts on an integrated usable release candidate `1.0.0-rc1`, covering the in-scope system, integration, regression, performance, resource, stability, compatibility and reference-scene criteria. The official `1.0.0` baseline is accepted only after blocking findings are resolved and acceptance evidence is recorded.

All execution checks and formal test runs receive `TST-AUDIO-NNNN` records under `journal/tests/`. Defects receive linked `INC-AUDIO-NNNN` records when an incident record is warranted. Daily work and decisions remain chronological in the Audio Engine Journal; this status log keeps the concise current state and cross-references.

The result vocabulary is Pass, Fail, Blocked, Inconclusive, Not Run and Not Applicable. Original failures and unsuccessful attempts must remain in the history; fixes and retests are appended and linked rather than replacing the evidence.

The full policy and minimum evidence fields are maintained in [Document 23 — Testing and Verification Strategy](23-testing-strategy-and-evidence.md).


## 21. Development environment and executable foundation — DEC-ENV-001

**Recorded:** 2026-12-20  
**Decision status:** Initial toolchain recommendation recorded; local adoption pending.

The current recommended Windows-first setup is MSYS2 **UCRT64**, GCC 16.x as the primary Windows C compiler using `-std=c23` after the local probe succeeds, CMake as the canonical build description, Ninja as the initial build executor and GDB as the debugger. Clang/LLVM CLANG64 is retained as a secondary candidate for portability and sanitizer work; each sanitizer must be tested against its compiler/runtime.

The recommendation reflects the recorded Windows 10 x64 host. Visual Studio 2026 requirements do not list Windows 10, and MSVC's documented C modes list C11/C17/`clatest`, not an explicit stable C23 mode. MSYS2 supports Windows 10 x64 1809+ and offers UCRT64 packages. GCC supports `-std=c23`; current MSYS2 package listings show GCC 16.x. GCC-based MinGW builds should not be assumed to support sanitizer runtimes; MSYS2 documents ASan in its LLVM/Clang environment. CMake's C23 target standard is available from 3.21; Android portability will later use the official NDK CMake toolchain file and NDK Clang.

The initial tool versions, target triple and exact pacman package records have now been captured on the developer's UCRT64 host; see DEC-ENV-002 and DEC-ENV-003 below. The C23 compile/link/run probe remains pending.

Detailed setup commands, source layout, lifecycle proposal and open decisions are in [Document 24 — Development Environment and Executable Foundation](24-development-environment-and-executable-foundation.md).

**Immediate next step:** finish the C23 compile/link/run probe. Do not implement the final C API or backend before this language-mode gate is complete.


## 22. Shared cross-platform source tree and target ABI matrix — DEC-PLATFORM-001

**Recorded:** 2026-12-20  
**Decision status:** Architectural direction adopted; implementation and target verification not started.

The project adopts **Unified Source Tree with Build-Time Platform and ABI Selection**. The authoritative project-wide contract is `shared/platform/README.md`.

Planned platform families:
- Windows Desktop.
- Linux.
- macOS.
- iOS.
- iPadOS.
- Android.
- HarmonyOS.
- Windows Phone / Windows 10 Mobile as an isolated legacy/archival research target.

The project does not promise every bitness/architecture combination for every OS. The per-platform matrix is:
- Windows Desktop: x86, x86_64, ARM64; ARM32 only as a product-specific legacy/IoT profile.
- Linux: x86, x86_64, ARMv7-A, AArch64, with distro/libc/ABI constraints explicitly identified.
- macOS: x86_64 and arm64; no current 32-bit target.
- iOS/iPadOS: arm64 device targets; simulator ABIs are separate non-shipping targets.
- Android: armeabi-v7a, arm64-v8a, x86, x86_64.
- HarmonyOS: armeabi-v7a, arm64-v8a, x86_64, subject to SDK/DevEco/CMake validation.
- Windows Phone/Windows 10 Mobile: legacy device ABI/toolchain profile only; not a modern production commitment.

The build target is a tuple of OS/platform, CPU architecture, ABI, SDK/minimum OS, toolchain, configuration and selected product features. CMake chooses shared source plus only the adapter/overrides for the selected target; adapters for other platforms are not compiled into that target. OS selection, architecture/ABI selection, runtime hardware capabilities and product feature selection remain separate decisions.

Common platform services used by multiple engines belong in `shared/platform/`. Audio/graphics/input device APIs remain owned by their engines. POSIX-like APIs or shared Apple foundations may be reused only where behavior and ABI contracts have been verified; kernel or CPU similarities alone do not prove interchangeability.

Support maturity is explicit: Architecture Planned, Configure Verified, Compile Verified, Runtime Verified, Integration Verified and Distribution Verified. Windows x86_64 remains the first implementation target. Linux/Android follow as early portability targets; Apple and HarmonyOS require their native SDK/toolchain environments; secondary ABIs and Windows Phone legacy follow when justified.

Official constraints reviewed:
- Apple macOS no longer runs 32-bit apps from Catalina 10.15.
- Xcode 14 builds 64-bit apps only; iOS 11 ended 32-bit app execution.
- Android NDK lists armeabi-v7a, arm64-v8a, x86 and x86_64; Google Play requires 64-bit support for apps containing native code.
- Huawei HarmonyOS NDK documents armeabi-v7a, arm64-v8a and x86_64.
- Windows 10 Mobile support ended 2019-12-10.
- Windows on ARM supports native ARM64 apps; x86/x64 emulation is not equivalent to a native ARM64 build.

No platform adapter, target preset, target-specific build, runtime test, device integration or distribution path is claimed as implemented by this decision.


---

## 23. Hosted, emulated and remote-device validation — DEC-PLATFORM-002

**Recorded:** 2026-12-20  
**Decision status:** Validation strategy researched and adopted; implementation not started.

The project will use official hosted CI runners, platform emulators/simulators and cloud-hosted physical devices to extend platform coverage beyond hardware available locally. These environments are complementary and must not be treated as equivalent.

Evidence boundaries:
- Cross-compilation proves target configuration and compile/link only; it does not prove target execution.
- A hosted OS VM proves only the exact OS/architecture image and checks actually run there. A container is not a substitute for a full OS VM when kernel or device behavior matters.
- An emulator/simulator can verify supported functional APIs and lifecycle behavior; it does not establish real device performance, power, hardware routing, drivers or production audio latency.
- A remote physical device can establish bounded integration behavior on that model; it does not establish coverage for every device in the family.
- Distribution verification remains separate and requires the relevant packaging, signing, installation and distribution flow.

Initial provider/target direction:
- GitHub-hosted Windows, Linux and macOS runners are candidates for configure/build checks and bounded native execution. The current published runner catalogue includes x64 and selected ARM64 images; the exact label, image, SDK and billing/usage terms must be captured at job time.
- Apple Simulator is hosted by macOS/Xcode and is useful for selected iOS/iPadOS functional checks, but Apple's documentation explicitly distinguishes simulated and physical-device capabilities and performance. Real-device checks remain required for hardware-dependent/audio integration.
- Android Studio Emulator is the local virtual-device path. Google Cloud Developer Device Platform is the forward cloud-device candidate but is currently Preview; its documented platform and workflow coverage, billing and availability must be rechecked before CI adoption. Firebase Test Lab remains transitional only because Google has announced shutdown on 2027-09-30.
- DevEco Studio supplies HarmonyOS emulation, and Huawei documents remote cloud-hosted physical-device sessions. Emulator limitations must be considered; use remote/physical devices for hardware-dependent evidence.
- Windows Phone / Windows 10 Mobile remains archival/legacy research only, not a modern CI or release target.

For Audio Engine, each test must record whether it exercised a native API, a virtual/emulated endpoint or a real physical audio endpoint. Simulator/CI timing must not be used as a claim for acoustic quality, production latency, underrun rate, power consumption or thermal behavior.

The detailed matrix, official links and required evidence metadata are maintained in [Document 24](24-development-environment-and-executable-foundation.md) and [Shared Platform Layer](../../../shared/platform/README.md).

PR #2 was merged into `main` on 2026-12-20 using merge commit `de43c023213009f530fde9c1d505de54c4b264fb`. This integrates the environment/toolchain plan and unified platform matrix. It does not mean the compiler is installed or any build/emulator/device test has run.

**Next execution gate:** install/update MSYS2 UCRT64 on the Windows x64 host, capture actual tool/package versions and target triple, then run the documented C23 probe. Keep the order in Document 24; do not start CMake or final C API implementation before that evidence is recorded.

---

---

## 24. Initial Windows UCRT64 toolchain evidence — DEC-ENV-002

**Recorded:** 2026-12-20  
**Evidence source:** Terminal output supplied by the developer from the MSYS2 UCRT64 shell.  
**Status:** Tool installation and package/version baseline verified; C23 probe pending.

Observed command output:

| Command | Result |
|---|---|
| gcc --version | GCC 16.2.0 (Rev7, Built by MSYS2 project) |
| gcc -dumpmachine | x86_64-w64-mingw32 |
| cmake --version | CMake 4.5.2 |
| ninja --version | Ninja 1.13.2 |
| gdb --version | GDB 18.1 |

Interpretation:
- The GCC, CMake, Ninja and GDB executables are callable from the UCRT64 shell.
- GCC reports the intended Windows x86_64 MinGW target triple.
- These observations establish an initial toolchain baseline only. They do not prove that C23 compilation succeeds or that the repository configures/builds.
- Exact package-manager records were subsequently supplied:
  - mingw-w64-ucrt-x86_64-gcc 16.2.0-7
  - mingw-w64-ucrt-x86_64-cmake 4.5.2-1
  - mingw-w64-ucrt-x86_64-ninja 1.13.2-1
  - mingw-w64-ucrt-x86_64-gdb 18.1-4

Task state:
- ENV-002: Done / Verified — tool executables, versions, target triple and installed package records captured.
- ENV-003: Done / Verified — developer supplied `C23_COMPILE=PASS` and `C23_RUN_EXIT=0`. The result validates the documented feature probe only, not the full C23 standard or an Audio Engine build.

**Next action:** begin BUILD-001 by establishing the minimal CMake/Ninja project skeleton and obtaining a clean configure/build result.

---

## 25. C23 compiler probe status — DEC-ENV-003

**Recorded:** 2026-12-20  
**Status:** Passed — compile, link and run result supplied by the developer.

The developer subsequently supplied the final probe output:

- `C23_COMPILE=PASS`
- `C23_RUN_EXIT=0`

This establishes that GCC accepted the documented `-std=c23` probe with the selected strict diagnostic flags, linked the executable, and ran it successfully under the native Windows x86_64 UCRT64 environment. The probe tests a limited set of C23 features; it is not a full standard-conformance suite and is not an Audio Engine project build.

ENV-003 is therefore **Done / Verified** for the documented probe and target tuple. The combined environment gate ENV-001/002/003 is complete for the initial Windows x86_64 toolchain.

**Next execution task:** BUILD-001 — create the minimal CMake/Ninja skeleton, then verify a clean configure/build from a fresh build directory.

## 26. PR #3 integration — platform-validation plan and Windows toolchain evidence

**Recorded:** 2026-12-20  
**Integration commit:** `374cce8b607323c34ae2d60f5e616768cb56aa4d`

PR [#3 — Document hosted, emulated, and remote platform validation](https://github.com/mrkalthenroyman/Carnivores_Remake/pull/3) was merged into `main` using a merge commit. GitHub subsequently reported the pull request as closed and merged, and the `main` ref was verified at the same merge commit.

The integrated documentation records:
- the platform-validation distinctions among cross-compilation, hosted OS runners/VMs, containers, emulators/simulators, remote physical devices and local physical devices;
- the platform-specific candidate environments and the limits of evidence they can provide;
- the Windows UCRT64 toolchain baseline: GCC 16.2.0, target `x86_64-w64-mingw32`, CMake 4.5.2, Ninja 1.13.2 and GDB 18.1, with exact MSYS2 package versions;
- the developer-supplied C23 probe result: `C23_COMPILE=PASS` and `C23_RUN_EXIT=0`.

The C23 result is limited to the documented feature probe and native Windows x86_64 execution. It is not full C23 conformance evidence and is not an Audio Engine repository build. PR #3 did not configure CI, build the project, run an emulator or exercise an audio device.

## 27. BUILD-001 — CMake/Ninja project foundation started

**Recorded:** 2026-12-20  
**Status:** In Progress — repository configure/build evidence not yet received.

A focused temporary branch, `build/audio-engine-cmake-foundation`, was created directly from the PR #3 merge commit. The initial scaffold adds:
- `engines/audio-engine/CMakeLists.txt`;
- `engines/audio-engine/CMakePresets.json`;
- `engines/audio-engine/src/build_probe.c`, a temporary C23 compile sentinel and not engine runtime code.

The CMake target applies C23 at target level with required standard mode and extensions disabled. The two initial presets use Ninja for Windows x86_64 Debug and Release; their independent binary directories are placed under the repository-root `out/audio-engine/` path, already ignored by Git.

No CMake configure/build has yet been executed or claimed. The task remains In Progress until a clean configure and build from a freshly removed Debug build directory succeeds on the developer's MSYS2 UCRT64 host and the actual output is recorded. The result will establish only the initial native Windows x86_64 project-build baseline, not API, runtime, audio backend, device integration or comprehensive qualification.

---

## 28. BUILD-001 — Initial CMake/Ninja build verified

**Recorded:** 2026-12-20  
**Status:** Done / Verified — Windows x86_64 UCRT64 Debug configure/build.

The developer cloned `build/audio-engine-cmake-foundation` and ran the preset after removing `out/audio-engine/windows-x86_64-debug`.

Observed evidence:
- CMake identified GNU 16.2.0, completed compiler ABI and C feature detection, then completed configure and generation.
- Ninja executed both steps successfully: compiled `src/build_probe.c` with `-std=c2x`, then created `libaudio_engine_build_probe.a` using `ar` and `ranlib`.
- The command returned to the shell prompt with no reported compiler or archive-creation error. A separate numeric shell exit-code line was not included in the supplied transcript.

The GCC 16.2 documentation identifies `-std=c2x` as a deprecated alias for ISO C23. CMake's GNU compiler mapping emits this spelling for `C_STANDARD 23`; the command therefore selected C23, not an older language mode.

A second invocation included a redundant `cd engines/audio-engine` while already in that directory. That `cd` failed, but Bash continued and the subsequent clean configure/build commands again ran from the correct directory and completed without reported errors.

BUILD-001 is closed for the initial Windows x86_64 Debug configure/build gate. The Release preset, executable/runtime behavior, audio output, other OS/ABI targets and comprehensive qualification remain unverified. Next: ARCH-001, followed by API-001 and RT-001 as documented.

---

**End of CRE-AUDIO-005 — Version 1.19.0**
