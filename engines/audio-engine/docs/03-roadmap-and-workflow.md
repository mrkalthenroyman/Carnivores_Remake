# Audio Engine Roadmap and Workflow

**Document ID:** CRE-AUDIO-004  
**Version:** 1.13.0  
**Status:** Active planning document  
**Last updated:** 2026-12-20

---

## 1. Development philosophy

نطوّر المحرك على شكل مراحل صغيرة يمكن بناؤها واختبارها ومراجعتها بصورة مستقلة. لا نبدأ نظاماً فرعياً قبل وضوح متطلباته وواجهته واختبار قبوله، إلا إذا كان نموذجاً استكشافياً قصير العمر موثقاً.

يجب أن تكون الوثائق جزءاً من العمل وليست عملاً جانبياً:
- كل نظام له هدف وحدود ومسؤوليات.
- كل واجهة لها مالك ومستهلكون واضحون.
- كل ميزة لها معيار قبول.
- كل قرار معماري مهم له سجل.
- كل اختبار له مدخلات ونتيجة قابلة لإعادة الإنتاج.

## 2. Roadmap

الحالات الابتدائية تعكس حالة المستودع عند 2026-12-17، لا التوقعات المستقبلية.

| ID | Phase | Deliverable | Initial status |
|---|---|---|---|
| P0 | Research & Specification | وثائق المتطلبات والصوتيات والهندسة | In Progress |
| P1 | Development Environment & Executable Foundation | C toolchain, CMake/Ninja build, source/API boundaries and runtime bootstrap | In Progress |
| P2 | Backend Proof of Concept | إخراج صوتي أولي على Windows | Planned |
| P3 | Resource System | تحميل WAV/PCM وفك الترميز والذاكرة | Planned |
| P4 | Voices & Mixer | الأصوات النشطة والمزج والقنوات | Planned |
| P5 | Spatial Audio | المصدر والمستمع والاتجاه والمسافة | Planned |
| P6 | Geometry Adapter | ray queries والمواد وmedium/revision | Planned |
| P7 | Acoustic Spaces | portals والفراغات والكهوف والأنفاق | Planned |
| P8 | DSP & Effects | Audio Graph والمرشحات والارتداد | Planned |
| P9 | Soundscape & Music | البيئة الديناميكية والموسيقى | Planned |
| P10 | AI Perception | Stimulus صوتي مستقل عن خرج اللاعب | Planned |
| P11 | Diagnostics & Optimization | profiler وcapture وoffline tests | Planned |
| P12 | Platform Expansion | Windows/Linux/Android/Apple/HarmonyOS adapters and ABI validation; Windows Phone legacy feasibility kept separate | Deferred |
| P13 | Extended Phenomena & Sonification | محولات بيانات البلازما/القياسات والبيانات الفلكية إلى صوت | Deferred / Optional |
| P14 | Fractional Material Response | دراسة ونموذج أولي محدود لاستجابة مادة مسامية/كسرية داخل العالم 3D | Deferred / Optional |
| P15 | ECS/DOD World Acoustic Integration | بيانات المناطق، أحداث العالم، إدراك المخلوقات، والاستقلال عن اللاعب | Planned architecture / Prototype later |
| P16 | Individual Perception & Cross-Modal Sensing | الانتباه والتعوّد والذاكرة الصوتية الحدثية والأنماط/الارتباطات المكتسبة والاستجابة الفردية والإشارات الاجتماعية والسونار والتحويل بين الحواس | Proposed architecture / Research later |
| P17 | Environmental Asset Analysis & Recorded Soundscapes | تحليل الملفات المسجلة، المصادر البيئية الافتراضية والموزعة، المعايرة، ووسوم الأحداث الصوتية | Proposed architecture / Research later |
| P18 | Declarative Source Profiles & Hybrid Emitters | توصيف الانبعاث والاهتزاز والوسوم الدلالية، واختيار التسجيل أو التوليد أو المزج الهجين | Proposed architecture / Research later |
| P19 | Natural Source Modeling & Procedural Synthesis | نماذج انبعاث مختزلة للأسلحة والنداءات البيولوجية والمياه والحمم مع معايرة وقياس | Proposed architecture / Research later |
| P20 | Modular Capability and Build/Runtime Selection | عقد الوحدات والاعتماديات، اختيار البناء، التفعيل الآمن وقت التشغيل، وقياس كلفة كل تركيبة | Proposed architecture / Planned |
| P21 | Data-Driven World Manifests & Sub-Engine Architecture | مخططات العالم والمناطق والمواد، جرد القدرات، التحضير والتخزين المؤقت، وحدود المحركات الفرعية وبوابة تثبيت المعمارية | Proposed architecture / Planned |
| P22 | Cooperative Sub-Engine Scheduling & Player-Independent Events | جدولة مهام المحركات الفرعية، رسائل النتائج ذات الإصدارات، تجهيز الخريطة مسبقاً، وفصل الحدث عن إدراك المستمع وخرج اللاعب | Proposed architecture / Planned |

يمكن إعادة ترتيب بعض المراحل عند ظهور اعتماد تقني، لكن يجب تسجيل السبب.

## 3. Work breakdown

### P0 — Research and specification
- دراسة الصوت الرقمي وPCM.
- مراجعة الأصول البيئية المسجلة والمركبة وكيفية استخدامها في Soundscape.
- دراسة مستويات الصوت والمعايرة والوحدات.
- دراسة انتشار الصوت والتوهين والامتصاص.
- دراسة المواد والانتقال والانعكاس والارتداد.
- دراسة الفراغات والفتحات والهندسة الصوتية.
- جرد ملفات الصوت الأصلية من Carnivores 1998 وCarnivores 2 وIce Age.
- مقارنة الاستخدام الفعلي للموارد بين الإصدارات.
- توثيق متطلبات C والمنصات والمترجمات.

### P1 — Development environment and executable foundation
تُطبق قاعدة المصدر الموحد واختيار OS/ABI وقت البناء وفق [Shared Platform Layer](../../../shared/platform/README.md). لا يعني ذلك تنفيذ كل Adapter الآن؛ أول هدف فعلي يبقى Windows x86_64.
راجع الوثيقة 24: [Development Environment and Executable Foundation](24-development-environment-and-executable-foundation.md). تم التحقق من أدوات Windows UCRT64 وC23 probe، كما اجتاز BUILD-001 إعداد CMake وبناء Ninja لملف Debug على Windows x86_64. لا يعني ذلك اكتمال تصميم المصدر أو API أو دورة الحياة أو Backend.

- تحديد وحدات C العامة والداخلية.
- تحديد Core boundary وFeature Module contract وmodule registry.
- تعريف build manifest/dependency validation وruntime activation lifecycle قبل تكاثر الوحدات الاختيارية.
- تحديد أنواع الأخطاء والقيم المرجعة.
- تحديد دورة الحياة والتبعيات.
- تحديد allocator strategy وresource ownership.
- تحديد وحدات القياس والتحويلات.
- تصميم command queues.
- تصميم mock backend واختبارات دون جهاز.

### P2 — Backend proof of concept
- اختيار أول Windows API بعد مقارنة موثقة.
- فتح جهاز وإعداد تدفق.
- إنتاج tone/PCM test signal.
- اختبار pause/resume/device loss.
- قياس callback stability وunderruns.

### P3 — Resource system
- تصميم WAV/PCM parser آمن.
- اختبار الملفات التالفة والحدود.
- تصميم decoder interface.
- تحليل metadata: channels, layout, sample rate, bit depth, frame count and duration.
- إنشاء offline asset analyzer وAcoustic Asset Profile بنافذة زمنية، مرتبطين بـ content hash وإصدار analyzer.
- فصل dBFS/LUFS عن dB SPL والتحقق من حالة calibration.
- تصميم streaming/cache policy.
- وضع ownership/lifetime rules.

### P4 — Voices and mixer
- source/voice handles.
- play/stop/pause/seek.
- gain/pan/bus.
- channel mixing.
- clipping policy.
- voice limits and prioritization.

### P5 — Spatial audio
- listener transforms.
- source transforms and velocity.
- distance model.
- direction and channel layout.
- deterministic spatial test scenes.

### P6 — Geometry adapter
- units and coordinate agreement.
- line/ray query.
- surface material IDs.
- medium query.
- geometry revision and dirty bounds.
- async query result handling.
- static geometry snapshot/export contract for an audio bake tool.
- map hash/revision and material-ID compatibility.
- separate static, dynamic and destructible geometry.

### P6A — Acoustic preprocessing and baking
- preprocess static map geometry outside gameplay.
- derive acoustic regions, spaces, portals and material references.
- generate adaptive acoustic probes in valid free space.
- bake selected environmental responses and acceleration data.
- package results with baker/schema/model versions and geometry hashes.
- validate/load baked data at map load; generate low-quality fallback if missing or stale.
- use spatial lookup and valid interpolation at runtime.
- never interpolate blindly across walls or disconnected spaces.
- invalidate/rebuild local dependent data after excavation or geometry changes.

### P15 — ECS/DOD and world acoustic ecology
- define the boundary between Audio Engine, World ECS and AI/gameplay systems.
- define AcousticEmitter, HearingProfile, AcousticMemory and RegionMembership data.
- prototype SoA/AoSoA layouts only after measuring real access patterns.
- define compact AcousticStimulus records separate from PCM waveforms.
- propagate events through region/space/portal summaries with travel-time and attenuation estimates.
- implement player output and creature/world perception as independent consumers.
- define simulation LOD for detailed, regional and dormant areas.
- preserve event routing when detailed region data is streamed out.
- test events outside camera/player hearing range, including creature-only perception.

### P7 — Acoustic spaces
- space representation.
- portal representation.
- portal graph updates.
- cave/tunnel reference scenes.
- local invalidation after excavation.
- smooth transition between old/new results.

### P8 — DSP and effects
- processing node contract.
- filter and gain nodes.
- reverb prototype.
- graph validation.
- graph swap without audio interruption.

### P9 — Soundscape and music
- ambient emitter model.
- region/area/distributed ambient fields that do not require creature entities.
- define source spatial model: point, area, region field, recorded spatial field or non-spatial.
- preserve channel layout and recording provenance; prevent unintended double reverb.
- use offline spectral/temporal profiles for masking and soundscape scheduling.
- optional time-aligned Acoustic Cue Track for explicitly enabled AI stimuli.
- deterministic random seed option for tests.
- scheduling and density controls.
- variation and anti-repetition.
- music state and crossfade.

### P10 — AI and receiver perception
- acoustic stimulus contract.
- propagation estimate for each receiver.
- frequency-dependent hearing profiles and detection thresholds as external data.
- environmental noise and masking summaries.
- separate detection, localization, classification and recognition.
- AI threshold/recognition remains outside playback mixer.
- verification with player output muted and with player-only sensor devices active.
- define bounded sensor profiles and inaudible-signal translation for player equipment.

### P16 — Individual perception and cross-modal sensing (supporting research/prototype)
- separate species baseline and stable individual hearing traits.
- define a bounded current attention/vigilance/task-load state.
- define habituation and novelty response for predictable soundscape patterns.
- define learned acoustic familiarity, recognition templates and memory decay.
- keep detection, attended perception, recognition and AI action as separate states.
- define acoustic-to-visual presentation with directional/localization uncertainty.
- define optical-to-audio sonification from actual captured sensor features.
- distinguish passive acoustic localization from active echolocation/sonar.
- model sonar medium requirements, echo quality, absorption, noise and emitter exposure.
- define environmental sensory affordances without hardcoded SnowMode/SilentCaveMode branches.

### P17 — Environmental asset analysis and recorded soundscapes (supporting research/prototype)
- classify ambient assets as point, area, region field, recorded sound field or non-world audio.
- implement safe container metadata inspection and decode interfaces.
- generate windowed offline feature summaries and versioned sidecar profiles.
- define calibration provenance and prohibit inferred physical SPL for uncalibrated files.
- distinguish dry, processed and field recordings to avoid double spatialization/reverberation.
- define region placement, boundary transitions, loop points and deterministic variations.
- define optional time-aligned cue annotations; do not spawn creature entities from recorded ambience.
- test masking contribution, duplicate-noise prevention, cue timing, streaming and asset invalidation.

### P18 — Declarative source profiles and hybrid emitters (supporting research/prototype)
- define AcousticSourceProfile separately from the analyzer-generated AcousticAssetProfile.
- define source emission levels, spectral/time profiles, directivity and calibration semantics.
- define authoring range hints and keep them distinct from computed propagation/detection range.
- define independent airborne, waterborne, ground-borne, structure-borne and contact-vibration emission channels as supported by the world model.
- define semantic cue tags with provenance/confidence; keep recognition and reaction policies in AI/gameplay.
- define Recorded, Procedural and Hybrid construction modes under one propagation/receiver contract.
- prototype a localized recorded-only environmental source, a large distributed procedural source, and a hybrid source with continuous bed plus event recordings.
- verify no duplicate energy/events, no false point-source localization, and no semantic reaction without detection/recognition.

### P19 — Natural source modeling and procedural synthesis (research/prototype)
- implement the versioned unified AcousticSourceProfile schema and validator before generator proliferation.
- keep profile data (cold/reusable) separate from per-instance dynamic state (hot/runtime).
- begin with one reduced-order transient source model for impulsive events; test against reference recordings.
- prototype a weapon-bound generator driven by the weapon archetype, an authored acoustic proxy and timestamped discharge events; keep muzzle impulse, mechanical action, projectile-associated wave, contact vibration and world impacts as distinct contributions.
- define reusable typed Weapon, Ammunition, Projectile and Muzzle Device acoustic profiles and resolve compatible references without duplicating every combination.
- consume authoritative Ballistics state for moving projectile acoustics; do not duplicate trajectory simulation inside Audio.
- preserve optional Recorded/Procedural/Hybrid weapon source modes, including authored-relative fictional weapon identities.
- prototype anatomy-informed source/filter creature-call synthesis, with explicit uncertainty for extinct/fictional species.
- prototype a reduced-order liquid sound model using flow-state, bubble oscillation, turbulence and impact cues.
- distinguish airborne water sound, underwater sound and riverbed/structure vibration.
- prototype a volcanic source family with separate gas/jet, bubble, rockfall/fracture and vibration event paths; do not assume a constant lava roar.
- compare procedural-only, recorded-only and hybrid modes for quality, CPU, memory and determinism.
- calibrate/tune using measured or licensed reference recordings; record limitations and do not claim research-grade fidelity without validation.

### P20 — Modular capability and build/runtime selection

- define one shared source tree with clear Core, optional Feature Modules, Platform Backends, Offline Tools and Content/Data boundaries.
- define module IDs, interface versions, dependencies, conflicts, platform support, runtime scope, budgets and fallback contracts.
- prototype a centralized build manifest that selects compiled modules without scattering feature macros through algorithms.
- define build profiles separately from runtime activation presets, scoped applicability and per-event/query invocation.
- implement or prototype a capability registry that reports NotBuilt, BuiltDisabled, Initialized, Active, Suspended, Failed and Shutdown states.
- define lifecycle requirements for live-safe, source-recreate, region-reload and engine-restart transitions.
- define world/level/region/material/source capability metadata with required, optional and present capability sets.
- build a content-capability inventory so each target game build includes only modules required by its shipped worlds, plus required dependencies.
- separate module activation at engine/world/region/material/source scope from invocation of its algorithm on a real event or query.
- classify module work as event-driven, query-driven, continuous/bounded-rate or baked lookup; require CPU/memory budgets for continuous work.
- define execution domains (offline_tool, runtime, offline_and_runtime) and keep heavy preprocessing/baking solvers out of shipping runtime builds when baked data is sufficient.
- ensure module initialization and release occur outside Audio Callback through safe control-thread commands/snapshots.
- verify that BuiltDisabled modules create no voices, periodic jobs or large working-memory allocations.
- compare minimal, standard, extended and research build configurations for binary size, static data, runtime memory, CPU and platform compatibility.
- validate dependencies, conflicts, unavailable source generators and declared fallback behavior.
- test that terrestrial-only content excludes ocean/space-specific modules, while mixed content includes only the capabilities actually required by its worlds.
- test that region/material applicability prevents unrelated modules from doing work and that actual invocation occurs only when a relevant event/query arrives.
- keep dynamic plugin loading deferred until there is a demonstrated need for a stable plugin ABI.
- derive an explicit source-level module/folder map from the approved sub-engine boundary document.

### P21 — Data-driven world manifests and modular sub-engines

- define versioned schemas for Build Target/Content Set, World, Region/Acoustic Space, Material and capability metadata.
- define stable capability IDs and the meanings of required, optional and present capabilities.
- define content inventory and dependency resolution from target worlds/levels/materials/sources/tools.
- define runtime preparation: parse/validate once at appropriate load boundaries, resolve strings to handles, create immutable snapshots and region/material indices.
- define region streaming, shared profile handles, memory budgets and resource release rules.
- define dynamic revision/delta contracts and local cache/bake invalidation after geometry/material/source changes.
- define data-driven dispatch through registries and typed event/query contracts rather than map-name branches.
- define minimum Audio Core responsibilities and sub-engine ownership boundaries.
- define the sub-engine source tree, header/public API policy, dependency DAG and mockable test interfaces.
- define which sub-engines are separate build targets versus internal source groups; avoid over-fragmentation.
- define architecture baseline/freeze gate for stable contracts while leaving unvalidated physical models and optimization details extensible.
- produce valid/invalid example manifests and schema migration tests.
- verify no file parsing, string lookup, dependency resolution or full-world scan occurs in hot paths.

### P22 — Cooperative sub-engine scheduling and player-independent world events

- define the task graph/dispatcher and scheduling contract for cooperative sub-engines inside one engine process; do not mistake this for a distributed network protocol.
- define task classes, priorities, deadlines, cancellation and back-pressure between audio-critical, world simulation, interactive query and background/offline work.
- define immutable task inputs and result envelopes containing request/event IDs, module versions, simulation timestamps and world/region/material revisions.
- define deterministic commit points, stale-result rejection, idempotency and worker ownership rules.
- ensure no sub-engine writes directly into another module's private state or World ECS outside its owner contract.
- define the static acoustic map content-cooking/baking stage and validate its hashes/schema/model versions at runtime load.
- choose region/portal/material/probe-based sparse or adaptive prepared data instead of assuming a dense record for every world coordinate.
- define compact storage, streaming, cache budgets, shared profiles and unload/release behavior; measure peak memory rather than claiming zero memory use.
- define local invalidation after excavation, collapse, door/portal changes, material changes or dynamic medium changes.
- formalize the lifecycle: world event occurrence → propagation → receiver-specific arrival/detection/recognition/attention → AI reaction and separate player rendering/output.
- ensure world events propagate and affect creatures without player presence, camera visibility or player PCM rendering.
- verify faint distant player output can coexist with stronger nearby creature stimuli from the same source event.
- test parallel and serial task execution for deterministic/equivalent results and stale revision safety.
- verify no general worker job blocks Audio Callback and no event is lost solely because its region has no active player audio output.

### P23 — Multiplayer receiver perception and cascading world events

- define a shared world-event identity and causal-lineage contract for primary and secondary events.
- specify the boundary between World Physics state transitions and Audio Engine pressure/vibration propagation estimates.
- define separate physical channels for airborne, waterborne, ground-borne, structure-borne and contact disturbances where supported.
- model secondary events as new events with new origin/time/source and parent/causal-chain IDs.
- define threshold/state-transition inputs for fracture, tree fall, rockfall and slope collapse with World Physics as owner.
- define bounded event budgets, coalescing rules, hysteresis and persistence for distant/dormant regions without erasing important causal outcomes.
- define player-specific receiver profiles for stable hearing traits, temporary condition/equipment, attention, habituation and learned regional familiarity.
- keep exposure/familiarity separate from physical hearing sensitivity and propagation energy.
- define shared-world authority and the client/server boundary: authoritative event/world state, validated gameplay-relevant perception, client-local PCM/output.
- define how players reuse shared map/propagation data while evaluating arrival and perception at individual positions.
- define passive and active sensor contracts that consume baked map information plus live world/field state, with bandwidth, sensitivity, noise, directionality, calibration and uncertainty.
- verify earthquake/volcano multi-channel cascades, a no-listener-at-origin scenario, secondary tree/rock impacts and distinct multiplayer hearing outcomes.
- verify local audio device volume/mute cannot change shared event identity, physical outcomes or other players' perception.

### P24 — Heterogeneous propagation fields and sensor queries

- define separate models/contracts for propagation velocity, arrival time, attenuation, spectral filtering, boundary response and receiver audibility.
- define supported media and modalities: airborne, waterborne, ground-borne, structure-borne and contact; do not treat them as interchangeable PCM channels.
- specify how temperature, humidity, wind, water flow, geological layers and material state affect only the models they physically support.
- distinguish frequency-dependent attenuation from frequency-dependent propagation velocity; use dispersive velocity only when a selected medium model supports it.
- define sparse/adaptive propagation fields and bake metadata for regions, materials, boundaries, portals and probes.
- define dynamic overlays/revisions for weather, fluid state, geometry, fractures and moving boundaries with local invalidation.
- define a shared query contract for arrival-time estimates, per-band energy/transmission summaries, path confidence and revision validation.
- define sensor-specific access to the relevant signal domain; seismic devices query ground-motion/wave estimates rather than player PCM.
- define receiver thresholds and masking as a later perception stage, separate from physical propagation.
- verify that slower arrival is not interpreted as louder/clearer, and that different receivers can detect different components of the same propagated field.
- benchmark bake size, peak memory, cache behavior, query latency and query cost using sparse fields rather than dense all-point/all-band storage.

### P25 — Shared hazard early warning and biological environmental sensing

- define authoritative ownership for the hazard-relevant World/Environment state; do not create duplicate physical variables in Audio or equipment modules.
- define derived sensor observations, baselines, confidence, warning state and their world revision/provenance.
- define a multi-stage pipeline: hazard state → precursor/event → propagation → receiver observation → feature extraction → hazard inference → warning/AI response.
- define multimodal evidence contracts for volcanic activity, flood/water surge, avalanche/snow movement and severe wind/water storms.
- distinguish signal detection from hazard prediction and confirmed-event reporting; define confidence, false-alarm, stale-data and unavailable-sensor behavior.
- define equipment profiles, simplified player-facing interpretation, warning display and accessibility without changing physical propagation or device capability.
- define bearing/range/localization contracts; distinguish a single-device bearing from multi-station triangulation and account for clock/propagation uncertainty.
- define creature environmental receiver profiles, early-wave/vibration reactions and species/individual differences.
- bind footsteps and locomotion-derived airborne/ground/structure/water emissions to authoritative movement, contact and material state rather than camera visibility.
- keep behavioral action in AI/Gameplay and local player presentation in the client; preserve shared-world authority in multiplayer.
- verify sensor false positives/negatives, warning confidence, limited lead time, player skill/accessibility, creature responses and locomotion signals across materials.

### P26 — World Hazard Evidence and Warning Contract

- define shared evidence identity, provenance, timestamps, units, modality, quality, uncertainty and world/environment/propagation revisions.
- distinguish long-term hazard assessment, probabilistic forecast, unrest/anomaly watch, early warning after event onset, and immediate incident detection.
- define time horizons and update cadence per hazard family; do not combine probability, severity, confidence and lead time into one value.
- define earthquake long-term probabilities from tectonic/fault/geological data without claiming deterministic date/time/magnitude prediction; model early warning as post-onset wave detection.
- define volcanic baseline monitoring and probabilistic scenario/event-tree updates from seismic, deformation, gas, thermal and other supported evidence.
- define external-body tracking and late/sudden impact cases, including unknown/untracked objects.
- define unclassified biological/environmental disturbances and sudden explosions/collapses without requiring a forecast precursor.
- define evidence adapters for flood, avalanche, severe wind/water storm and other approved hazard families.
- define a shared evidence source with receiver-specific availability, perception, confidence and local output for players/devices/creatures.
- define warning policy, stale/missing coverage, false-positive/false-negative handling, multiplayer authority and response ownership.
- verify long-term probabilities, rolling forecasts, post-onset early warning, late-detected events, and completely unheralded incidents.

### P27 — Emergent World Events and Shared Evidence Reuse

- establish single authoritative ownership for physical/environment state; do not duplicate variables inside Audio, sensors, equipment or AI.
- distinguish authoritative facts from derived observations, feature summaries, estimates, confidence and warning states; define provenance/revisions/lifetimes.
- define shared query/reuse across player, creature and sensor consumers while preserving receiver-specific access and perception.
- formalize emergent event transitions from general rules/material state/load/impact/pressure/vibration rather than pre-scripted event sequences.
- ensure every consequential emergent event receives identity, origin/time and parent/causal-chain links.
- define physical coupling APIs for sound pressure, ground/structure vibration and mechanical loads; never trigger collapses from PCM/mixer volume alone.
- prototype player movement/load causing a snowpack failure only when terrain and layer stability permit it.
- test creature calls separately from creature locomotion; calls may provoke herd movement and indirect loading, while exceptional fictional mechanical emitters require explicit energy/medium coupling.
- preserve sudden, unplanned outcomes and incident alerts without inventing prior forecasts.
- add event-causality diagnostics that explain known evidence and uncertainty after an unexpected result.
- verify no duplicate world state, stale derived observations, scripted-only dependencies, or false causal attribution.

### P28 — Individual Acoustic Event Memory and Learned Creature Response

- separate world-event history from each creature's receiver-local memory; no memory is created merely because an event exists globally.
- define the stages of signal arrival, sensory detection, attention, encoding, retention, retrieval, recognition and AI response.
- represent an episodic acoustic trace with compressed features, time/context, confidence and salience; do not store full PCM recordings for every creature.
- allow source identity to remain unknown even when an acoustic pattern is remembered; do not leak world-event cause or source tags that the creature did not perceive.
- distinguish transient sensory traces, episodic event memories, generalized acoustic pattern memories and learned associations with outcomes.
- define individual-specific retention, retrieval, forgetting/interference, habituation and sensitization without using age alone as the memory-strength rule.
- separate memory retrieval from AI decisions such as ignoring, vigilance, avoidance, flight, investigation, tracking and social warning.
- model observed herd panic/alarm posture as a social cue independent of hearing or remembering the original event.
- verify old high-salience memory versus recent low-salience exposure, conspecific divergence, ambiguous pattern matches, social cues without original hearing and bounded deterministic memory updates.

### P29 — World Event Investigation and AI Decision Provenance

- define distinct world-event, receiver-observation, individual-memory, AI-decision and investigator-evidence records.
- formalize typed causal/evidence edges and statuses for confirmed simulation causes, supported inference, plausible hypothesis, unknown and contradicted.
- record compact per-decision provenance: policy version, relevant context, observations, retrieved memories, confidence, candidate actions, constraints/reason codes, selected action and outcome.
- preserve individual decision traces rather than inventing one uniform herd decision; represent social observations separately from hearing the originating event.
- separate player-facing evidence and hypotheses from developer diagnostics and authoritative simulation knowledge.
- build a misleading-correlation avalanche scenario where a gunshot is temporally nearby but herd loading/ground motion is the actual direct trigger.
- define event-triggered capture, ring-buffer budgets, persistence tiers, trace sampling and deterministic replay/version requirements.
- verify incomplete evidence, contradictory hypotheses, decision-bug diagnosis, causal uncertainty, different audience views and bounded overhead.

### P30 — Acoustic World Information and Multi-Consumer Data Architecture

- consolidate the shared information lifecycle from world facts/events through emissions, propagation, receiver observations, individual memories, AI decisions, investigation and presentation.
- define authoritative ownership for world/map/environment/physics, acoustic propagation, receivers, creature/player memory, AI decisions and investigator hypotheses.
- define consumer-specific information views for map/content tools, World Simulation, developer diagnostics, player/equipment and creature receivers.
- ensure all consumers reuse common IDs, handles/snapshots, provenance, time windows and revisions without duplicating physical/world simulation.
- define offline baking and map-tool feedback separately from runtime live measurements and dynamic overlays.
- define persistent state/event history for inactive regions, streaming/LOD updates and re-entry without replaying historical PCM.
- distinguish world truth, derived observations, estimates, memory, hypotheses and presentation; prevent knowledge leakage between audiences.
- verify same-world-source/multiple-consumer consistency, permissions, stale-data invalidation, bounded storage/query costs and inactive-region evolution.

### P11 — Diagnostics and optimization
- counters and telemetry.
- audio capture.
- offline deterministic render.
- profiling.
- stress tests.
- performance budgets.

### P12 — Platform expansion
- Validate target tuples incrementally using hosted native OS runners, cross toolchains, emulators/simulators and remote physical-device services where available.
- Keep configure/compile, emulator runtime, remote physical-device integration and distribution evidence as separate maturity levels.
- Use GitHub-hosted Windows/Linux/macOS runners for the specific published OS/architecture images available at execution time; capture runner labels and image versions.
- Use Xcode Simulator on macOS for selected iOS/iPadOS functional checks, followed by physical-device validation for hardware-dependent behavior.
- Use Android Studio Emulator for bounded Android API/lifecycle checks; evaluate Google Cloud Developer Device Platform for cloud devices after reviewing its Preview status, device matrix and billing. Do not make Firebase Test Lab a long-term dependency due to its announced 2027-09-30 shutdown.
- Use DevEco Emulator for supported HarmonyOS functionality and Huawei Remote Device sessions for cloud-hosted physical-device integration.
- Keep Windows Phone/Windows 10 Mobile on a separate archival/legacy research track.
- Implement native device/output adapters only after the backend contract and required device behavior are understood.
- Verify mobile memory, power and performance on physical devices; do not infer them from emulator/CI timing.

### P13 — Extended phenomena and sonification (optional)
- distinguish physical acoustic waves from instrument measurements and derived data.
- define a domain-adapter contract.
- define a documented, deterministic sonification mapping schema.
- preserve units, provenance, time scaling and frequency scaling.
- prototype one sample dataset only after the core engine is stable.
- keep plasma/EM/astronomical sonification outside the physical propagation solver.
- evaluate whether the feature belongs in the reusable engine, a tool, or a separate plugin.

### P14 — Fractional material response (optional)
- select one published porous/fractal acoustic material model and document its assumptions.
- define exactly what its fractional-dimension parameter represents; do not assume 2.5 by default.
- identify required material properties, calibration scale and valid frequency range.
- implement an offline reference calculation first.
- compare its frequency-dependent response with a conventional baseline and reference data.
- if useful, bake response curves/tables and expose an optional material adapter to runtime.
- preserve ordinary material behavior as fallback; never run a complex fractional solver in the audio callback.
- prototype only after the baseline material, geometry and propagation interfaces exist.

## 4. Standard task lifecycle

كل مهمة تمر بالمراحل التالية:
1. **Captured:** سجلت الحاجة أو الملاحظة.
2. **Triaged:** حُددت أهميتها ونطاقها واعتمادياتها.
3. **Specified:** عُرفت المدخلات والمخرجات والقيود ومعيار القبول.
4. **Ready:** لا توجد أسئلة مانعة للبدء.
5. **In Progress:** تنفيذ أو بحث نشط.
6. **Review:** مراجعة التصميم أو التنفيذ والاختبارات.
7. **Verified:** تحقق معيار القبول وسجلت الأدلة.
8. **Closed:** أغلقت المهمة وربطت بالوثائق/الالتزام المناسب.

يمكن إرجاع المهمة إلى In Progress إذا فشل التحقق أو ظهرت مشكلة جديدة.

## 5. Git workflow

- لا نكتب مباشرة على main أثناء تطوير ميزات أو إعادة تنظيم كبيرة.
- نستخدم branch قصير وواضح لكل مجموعة متماسكة.
- أمثلة: docs/audio-..., feature/audio-..., fix/audio-..., research/audio-...
- كل commit له رسالة تصف التغيير.
- عند اكتمال مجموعة، نفتح Pull Request إلى main.
- نراجع التغييرات والاختبارات والوثائق قبل الدمج.
- لا ندمج تغييرات غير متحققة على أنها مكتملة.
- التوثيق يمكن أن يسبق التنفيذ، لكن يوسم بوضوح بأنه Proposed/Planned.

## 6. Coding standards to decide before implementation

- اختيار معيار C بعد فحص المترجمات المستهدفة.
- strict warnings وsanitizers أثناء التطوير.
- عدم استخدام global mutable state غير مبرر.
- تحديد ownership لكل pointer/resource.
- واجهات C واضحة مع opaque handles حيث تفيد.
- توثيق thread-safety لكل API.
- فصل public headers عن implementation headers.
- تجنب allocations في callback.
- عدم إخفاء أخطاء الموارد أو تحويلها إلى نجاح صامت.
- لا تدخل مكتبة خارجية قبل مراجعة الترخيص والحجم والصيانة والملاءمة.

## 7. Verification and testing policy

تُطبق أربع طبقات منفصلة، ولا يعني السماح بالتحقق المرحلي بدء التأهيل الشامل للمحرك. التفاصيل ومعرفات السجلات في الوثيقة 23: [Testing and Verification Strategy](23-testing-strategy-and-evidence.md).

### Layer 1 — Code structure and quality review
مراجعة مستمرة لتنظيم الوحدات والواجهات والاعتماديات وملكية الموارد ومعالجة الأخطاء والتحذيرات والتحليل الساكن. لا تثبت هذه المراجعة وحدها سلوك وقت التشغيل.

### Layer 2 — Experimental tests
تجارب محددة الفرضية ومعزولة لدراسة خوارزمية أو نموذج أو بيانات أو بدائل هندسية. تسجل في `journal/experiments/`، ولا تعتبر نتائجها اعتماداً إنتاجياً تلقائياً.

### Layer 3 — Build and execution verification
تحقق تدريجي من البناء والربط والتهيئة والإغلاق وتشغيل المكونات والوظائف التي أصبحت قابلة للتنفيذ. يسمح باختبارات وحدة وفحوص تشغيل محددة النطاق، دون تحويلها إلى اختبار شامل للمحرك.

### Layer 4 — Comprehensive Audio Engine qualification
تبدأ فقط على مرشح إصدار متكامل قابل للاستخدام `1.0.0-rc1`. تغطي اختبارات النظام والتكامل والانحدار والأداء والاستقرار والموارد والتوافق والمشاهد المرجعية التي تدخل في نطاق الإصدار. لا يعتمد `1.0.0` قبل معالجة النتائج المانعة واجتياز معايير القبول.

### Supporting gates
- **Design gate:** الهدف والنطاق والاعتماديات ومخطط البيانات ومعيار القبول معروف.
- **Build gate:** البناء ينجح على المترجم والإعداد المستهدف دون تحذيرات غير مقبولة.
- **Real-time gate:** لا حجب أو I/O أو تخصيصات غير محدودة في Audio Callback، وتبقى الميزانية ضمن الحدود المقاسة.
- **Documentation gate:** سجل الحالة واليوميات وأدلة التحقق تعكس الحالة الحقيقية.

### Regression policy
قبل `1.0.0`، يمكن إعادة فحص المكوّن المتأثر بعد إصلاح عيب أو تغيير مرحلي. أما مجموعة الانحدار الشاملة المعتمدة للمحرك فتُثبت خلال تأهيل `1.0.0` وتستخدم أساساً للإصدارات التالية.
## 8. Definition of done

- التنفيذ موجود في المستودع.
- البناء موثق.
- اجتاز التغيير طبقة التحقق المناسبة لنطاقه؛ ولا تشترط حملة التأهيل الشامل إلا عند بوابة الإصدار 1.0.0.
- حالات الفشل الأساسية مغطاة.
- لا توجد ملكية موارد غامضة.
- أداء النظام مقاس.
- تغيرات البيانات متوافقة أو لها migration واضح.
- الوثائق وسجل التقدم محدثان.
- التغيير مراجع وقابل للتتبع عبر commit/PR.

## 9. Risks and mitigations

| Risk | Mitigation |
|---|---|
| مبالغة في دقة المحاكاة منذ البداية | بناء مستويات جودة ونماذج تقريبية |
| ترابط Audio مع تمثيل خريطة محدد | Geometry Adapter محايد |
| كلفة إعادة حساب العالم بعد الحفر | dirty regions وlocal invalidation |
| مشاكل real-time في callback | فصل control/render والعمل غير المتزامن |
| زيادة عدد الوحدات بلا داعٍ | حدود modules منطقية لا تجزئة مفرطة |
| تضخم إعدادات البيانات | schemas، defaults، validation وإصدارات |
| نتائج صوتية تبدو جيدة لكنها غير صحيحة | reference scenes واختبارات رقمية واستماع |
| تضارب سمع اللاعب مع إدراك AI | مسار stimulus منفصل عن output volume |
| خلط الحساسية بالانتباه أو الخبرة | طبقات مستقلة واختبارات منفصلة للإدراك والذاكرة وقرار AI |
| قدرات حسية سحرية أو غير محدودة | مستشعرات ذات نطاق وضوضاء ذاتية وعدم يقين وقيود بيئية |
| استخدام sonar في وسط لا ينقل الصوت | اشتراط وسط ناقل وصدى قابل للقياس، مع فشل موثق عند غياب الشروط |

---

**End of CRE-AUDIO-004 — Version 1.13.0**
