# Unified Acoustic Source Profile Schema and Natural Sound Generation Models

**Document ID:** CRE-AUDIO-014  
**Version:** 0.3.0  
**Status:** Proposed schema and research architecture  
**Last updated:** 2026-12-17  
**Parent:** Audio Engine — Technical Design Specification  
**Related:** Documents 01, 02, 08, 09, 10, 11 and 12

> تقدم هذه الوثيقة عقد بيانات موحداً مقترحاً للمصادر الصوتية، ثم توضح كيف يمكن إنشاء أصوات طبيعية بإجراءات/نماذج مختزلة بدلاً من الاعتماد دائماً على ملفات تسجيل. المثال بصيغة TOML توضيحي؛ لم يُحسم تنسيق الإعدادات النهائي ولم يُنفذ parser أو generator.

---

## 1. Goals and non-goals

نريد ملف توصيف موحداً يستطيع وصف مصادر مسجلة أو إجرائية أو هجينة، سواء كانت مصدراً حياً أو ظاهرة طبيعية أو مؤثراً اختيارياً. يجب ألا يحول ذلك العالم إلى مجموعة ملفات صوتية؛ النموذج الإجرائي/المحاكى هو الاختيار الطبيعي للمصادر التي يجب أن تتفاعل مع حالة العالم، أما التسجيل فهو خيار محتوى عندما يبرره الاحتياج.

أهداف المخطط:
- تعريف واحد قابل للتحقق عبر أنواع مصادر مختلفة.
- حقول مشتركة مستقرة مع امتدادات خاصة بنموذج التوليد.
- فصل تحليل الملف الرقمي عن خصائص انبعاث المصدر وعن الوسوم الدلالية.
- السماح بغياب قسم assets بالكامل عند استخدام مصدر إجرائي صرف.
- عدم فرض ملف تسجيل لكل مصدر في العالم.
- عدم فرض محاكاة إجرائية معقدة لمصدر صغير يمكن أن يؤديه تسجيل مناسب.
- تمكين الهجين دون مضاعفة الطاقة أو الأحداث.
- منع Audio Runtime من استنتاج معلومات ثابتة متاحة مسبقاً.
- إبقاء الانتشار وإدراك المستمع وحالة العالم خارج ملف التعريف الثابت.

ليس الهدف:
- وصف كل مصدر بملف فريد منفصل؛ يمكن إعادة استخدام profiles كقوالب لأنواع/فئات مصادر.
- تخزين الموقع الحالي أو السرعة أو حالة المصدر المتغيرة في ملف Profile.
- تحديد سلوك AI النهائي داخل Audio Engine.
- تشغيل محلل الموجة أو المحاكاة عالية التكلفة داخل Audio Callback.
- الادعاء بأن approximation تساوي محاكاة علمية كاملة.

---

## 2. Three complementary records — never collapse their meaning

يجب أن تبقى ثلاثة سجلات منطقية منفصلة حتى لو خُزنت في bundle واحدة.

### 2.1 Asset analysis record

نتائج آلية مشتقة من ملف فعلي:
- codec/container, sample rate, channels, layout, duration and content hash.
- digital peak/RMS/loudness.
- time-window spectral bands, transients, envelope and loop suitability.
- analyzer/schema version.

لا يستطيع هذا السجل أن يخبرنا وحده إن كان الصوت يمثل خطراً أو نداء تزاوج أو مستوى ضغط فيزيائياً حقيقياً ما لم تتوفر metadata/calibration خارجية موثوقة.

### 2.2 Source profile record

بيانات authored أو مستنتجة من نموذج المصدر:
- نوع التمثيل Recorded / Procedural / Hybrid.
- طريقة التوزيع المكاني.
- نموذج الانبعاث الطيفي والزمني والاتجاهي.
- وحدة مستوى الانبعاث وحالة المعايرة.
- قنوات الاقتران الصوتي/الميكانيكي.
- مدخلات ديناميكية اختيارية قادمة من World Simulation.
- قيود/تلميحات LOD أو authoring.
- references إلى asset analysis أو model configs.

### 2.3 Semantic cue record

دلالة الحدث أو المصدر:
- ambient, ordinary, noticeable, alert, warning, distress, hazard, possible-threat, social-call وغيرها.
- مصدر annotation (مصمم، مستورد من metadata، أداة آلية تمت مراجعتها).
- confidence أو certainty عند الحاجة.
- أنواع/سياقات الكائنات التي تعرف هذه العلامة، إذا كان ذلك جزءاً من بيانات AI.

الوسم لا يساوي كشفاً سمعياً ولا أمراً سلوكياً. يجب أن يكتشف المستمع الإشارة أولاً، ثم يتعرف عليها إن كانت لديه خبرة/معرفة مناسبة، ثم يقرر AI ما العمل.

---

## 3. Profile versus runtime instance

الملف وصف ثابت قابل لإعادة الاستخدام. لا يجب إنشاء نسخة كاملة منه لكل إطار أو لكل فرد.

### 3.1 Profile (cold, reusable data)

يحوي:
- profile ID/revision/schema version.
- construction mode and source model.
- emission defaults and physical unit metadata.
- spectral/temporal model refs.
- optional asset layers.
- vibration modalities.
- semantic cues.
- dynamic input contract and valid ranges.
- authoring/LOD hints and fallback policy.

### 3.2 Runtime instance (hot, changing data)

يرسل World/Game systems:
- Profile handle/ID.
- position/orientation/velocity.
- active/disabled state.
- current physical state inputs (for example flow speed, flow activity, creature vocal effort, impact magnitude).
- current geometry/region binding and world revision.
- deterministic seed/variation state.
- event triggers with timestamps.
- owner/entity handle only when a real gameplay entity exists.

A recorded ambient region field may have a region handle but no creature entity. A procedural river source may be owned by a water/terrain feature, not by an actor. A creature call may reference the creature entity. Ownership follows world semantics, not whether audio is present.

---

## 4. Unified profile schema v1

الحقول التالية عقد منطقي مقترح. الأسماء والأنواع قابلة للتنقيح قبل اعتماد parser، لكن الدلالات والحدود ينبغي أن تبقى.

### 4.1 Root fields

| Field | Required | Meaning |
|---|---:|---|
| schema_id | Yes | معرف مخطط معروف، مثل corp.audio.acoustic-source |
| schema_version | Yes | إصدار المخطط |
| profile_id | Yes | معرف ثابت قابل لإعادة الاستخدام |
| profile_revision | Yes | نسخة المحتوى لهذا الملف |
| display_name | Recommended | اسم مفهوم للمحرر |
| description | Optional | شرح |
| tags | Optional | تصنيفات محتوى غير ملزمة |
| construction.mode | Yes | procedural / recorded / hybrid |
| source.spatial_model | Yes | point / moving_point / area / volume / distributed_region / recorded_field / non_spatial |
| emission | Yes | توصيف قناة/قنوات الانبعاث |
| semantics | Optional | semantic cues مع provenance |
| assets | Conditional | مطلوب فقط عندما يحتاج mode إلى تسجيل |
| procedural | Conditional | مطلوب فقط عندما يحتاج mode إلى مولد |
| runtime_hints | Optional | تلميحات LOD/التحديث/الميزانية |
| fallback | Optional | سلوك عند نقص أصل أو بيانات، حسب السياسة |

### 4.2 Required semantics

- **procedural:** يجب أن يحدد generator/model ID معروفاً وإعداداته المسموحة.
- **recorded:** يجب أن يحتوي layer واحداً أو أكثر مع asset reference صالح.
- **hybrid:** يجب أن يحتوي مساراً إجرائياً وطبقة مسجلة واحدة على الأقل، مع سياسة واضحة للأدوار والكسب والتزامن ومنع تكرار الأحداث.
- **spatial_model:** يصف امتداد المصدر وتوزيعه، ولا يحدد موقع instance الحالي.
- **emission:** يصف المصدر قبل انتقاله عبر العالم. لا يحتوي نتائج الحجب/الانتشار إلى مستمع.
- **range_hint:** لا يكون hard cutoff تلقائياً.
- **semantic tags:** لا تجبر AI على الخوف أو الهرب أو الهجوم.

### 4.3 Illustrative TOML template

الصيغة التالية مثال توضيحي لمخطط موحد. TOML لم يُعتمد نهائياً، والأقسام optional/conditional بحسب construction mode.

~~~toml
schema_id = "corp.audio.acoustic-source"
schema_version = 1
profile_id = "environment.river.medium"
profile_revision = 1
display_name = "Medium River Flow"
description = "Distributed flowing-water sound source"

[construction]
mode = "procedural" # procedural | recorded | hybrid

[source]
spatial_model = "distributed_region" # point | moving_point | area | volume | distributed_region | recorded_field | non_spatial
medium_coupling = ["airborne", "waterborne", "ground_borne"]

[emission.airborne]
model_id = "fluid.bubble_turbulence.v1"
calibration = "authored_simulation_level"
spectrum_profile = "spectrum.river.medium"
temporal_profile = "temporal.flow.continuous"
directivity_profile = "directivity.distributed"
level_reference = "relative_model_units"

[emission.waterborne]
model_id = "fluid.underwater_bubbles.v1"
spectrum_profile = "spectrum.river.submerged"
level_reference = "relative_model_units"

[emission.vibration.ground_borne]
model_id = "fluid.bed_turbulence.v1"
enabled = true
spectrum_profile = "spectrum.riverbed.v1"

[procedural]
generator_id = "fluid.river_soundscape.v1"
quality_tier = "balanced"

[procedural.inputs.flow_speed]
binding = "world.flow.mean_speed"
unit = "m/s"
minimum = 0.0
maximum = 20.0

[procedural.inputs.flow_activity]
binding = "world.flow.turbulence"
unit = "normalized"
minimum = 0.0
maximum = 1.0

[semantics]
annotation_source = "designer_authored"
tags = ["environmental.ambient", "perceptual.noticeable"]
confidence = 1.0

[runtime_hints]
authoring_range_hint_m = 160.0
max_update_hz = 20
detail_lod = "regional"

# No [assets] table is required for a procedural-only source.
~~~

### 4.4 Optional recorded and hybrid layer example

هذه الطبقات تضاف فقط إذا اختير Recorded أو Hybrid:

~~~toml
[assets]
analysis_profile = "asset_profiles/river_detail_a.json"

[[assets.layers]]
layer_id = "bubble_details"
asset_id = "audio/river_bubbles_01.wav"
role = "detail"
spatial_binding = "distributed_region"
gain = 0.25
loop_policy = "randomized_crossfade"
cue_track = "cues/river_bubbles.json"

[[assets.layers]]
layer_id = "shore_impact"
asset_id = "audio/water_on_rocks_02.wav"
role = "event_detail"
spatial_binding = "area"
gain = 0.18
trigger = "world.flow.rock_impact"
~~~

يجب أن يكون gain هنا mixing/authoring gain ضمن الوحدة الرقمية/الداخلية المحددة، لا تغييراً سرياً لمستوى المصدر الفيزيائي. كما يجب توثيق ما إذا كان الملف Dry أو Processed أو Field Recording في Asset Analysis/Provenance Profile.

### 4.5 Dynamic instance input example

ملف المصدر لا يخزن سرعة النهر الحالية أو موقعه. يرسلها World Simulation وقت التشغيل بمخطط typed مستقل، مثال مفاهيمي:

~~~c
typedef struct AcousticSourceInstanceState {
    AcousticProfileHandle profile;
    WorldTransform transform;
    WorldVelocity velocity;
    float activity;
    float flow_speed_mps;
    float turbulence;
    uint64_t world_revision;
    uint64_t deterministic_seed;
} AcousticSourceInstanceState;
~~~

هذا مثال واجهة توضيحي فقط؛ ليس تعريف C نهائياً. يجب ألا تُضاف حقول خاصة بنهر إلى كل مصدر عام في C API. سيستخدم التنفيذ typed parameter blocks أو model-specific state مع validation.

---

## 5. Units, calibration and spectral resolution

كل رقم في Source Profile يجب أن يحمل وحدة/معنى واضحاً:
- dB SPL أو acoustic power only when physically calibrated and the model specifies the reference.
- dBFS/RMS/LUFS for digital asset measurements, not source physical level.
- normalized 0..1 only for explicitly dimensionless controls.
- meters, seconds, m/s, Pa or other SI units where applicable.
- bands must reference a versioned shared band definition or explicit frequency boundaries.

لا نخزن "volume = 0.8" ثم ندعي أنه قوة صوت طبيعية. قد تكون القيمة gain في المازج، أو شدة/قدرة نسبية لمولد، أو قيمة authoring، ويجب ألا تختلط.

تبدأ النواة بمجموعة نطاقات ترددية مشتركة ومحدودة قابلة للضبط. يجب أن تتوافق حدود النطاقات بين المصدر والانتشار وملف المستمع والـ masker. يمكن أن تختلف الدقة داخلياً بين النماذج، لكن تحويلها إلى النطاقات المشتركة يجب أن يكون موثقاً.

---

## 6. Semantic cue design

يجب أن تكون tags:
- مستقلة عن آلية توليد waveform.
- قابلة للامتداد/التخصص.
- مرتبطة بمصدر annotation وconfidence.
- قابلة للتفسير بحسب النوع والفرد والخبرة.
- غير ملزمة لاستجابة واحدة.

مثلاً hazard.geological قد يكون مهماً لمخلوق يعيش قرب براكين، بينما لا يحمل المعنى نفسه لمخلوق آخر. وقد يسمع مخلوق خبير صوتاً مألوفاً فيتعرف عليه بلا خوف، بينما لا يستطيع جديد تفسيره.

لا ينبغي تمرير كل taxonomy إلى Audio Rendering أو حساب الانتشار. هذه metadata تذهب إلى مسار AI/Perception بعد تحقق الكشف والتعرف.

---

## 7. Natural sound generation: shared pipeline, different source physics

لا يوجد مولد واحد يحول كل الظواهر إلى أصوات طبيعية. ما يمكن توحيده هو خط المعالجة والواجهات، أما نموذج الانبعاث فيختلف بحسب الآلية الفيزيائية:

1. World Simulation produces physical/game state.
2. Source model maps that state to excitation and vibration events.
3. A reduced-order acoustic model generates waveform or spectral control signals.
4. Source radiation/directivity and medium coupling are applied.
5. World acoustic propagation applies distance, geometry, material, weather and medium effects.
6. Receiver profile computes what reaches each listener/sensor.
7. AI interprets recognized semantic cues and chooses behavior; Player Output renders only the player-facing signal.

لا نحل Navier–Stokes أو المعادلات المرنة أو النماذج البيولوجية المعقدة عند audio sample rate لكل عنصر في العالم. نستخدم reduced-order models، precomputed tables، event-driven updates، modal/bubble oscillators، filters and procedural noise، مع validation بواسطة قياسات/تسجيلات مرجعية.

---

## 8. Weapon-like impulsive sources: event composition, not one generic bang

يجب أن يكون المصدر الحدثي مركباً وفق الآلية التي يمثلها التصميم:
- Mechanical action/contact layer عندما يكون مسموعاً.
- Main pressure/impulse event للمصدر نفسه.
- Optional moving projectile wave event عندما تكون شروطه الفيزيائية ممثلة (على سبيل المثال موجة صدمة مقذوف فوق صوتي).
- Casing/object impact or nearby surface interactions إذا كانت أحداثاً موجودة في المحاكاة.
- Room/terrain reflections and occlusion تُحسب في مرحلة الانتشار ولا تُخبز تلقائياً في المصدر الجاف.

لا نستخدم مجرد نسخة WAV واحدة مع تغيير pitch لكل سلاح ثم نعد ذلك محاكاة طبيعية. يمكن استخدام measured/source recordings كمرجع أو layer، لكن مصدر الانبعاث يحتاج إلى بيانات عن شكل النبضة والطيف والاتجاهية وحالة الكاتم أو التعديل. تخفيض الانبعاث ليس مجرد خفض Master Volume: قد يتغير شكل النبضة والطيف والذيل الزمني، وقد تبقى مصادر أخرى مستقلة مثل صوت حركة الآلية أو موجة الصدمة للمقذوف فوق الصوتي. توضح أبحاث القياس أن الإشارة المستقبلة تتغير أيضاً باختلاف المسافة والاتجاه والانعكاسات.

للمحرك، البداية العملية هي نموذج transient/impulse مختزل قابل للمعايرة، مع طبقات حدثية مستقلة. لا نحتاج إلى CFD أو محاكاة احتراق داخل Audio Runtime.

---

### 8.1 Weapon-bound source model: the weapon is the emitter, not a WAV trigger

الفكرة المقترحة هي ربط السلاح نفسه بملف AcousticSourceProfile إجرائي. عند وقوع حدث إطلاق موثوق من Weapon/World Simulation، يستقبل Audio Engine الحدث وحالة السلاح، ثم ينشئ الانبعاثات المناسبة من نموذج السلاح وآليته. بذلك لا يحتاج كل سلاح إلى ملف إطلاق ثابت؛ بل يصبح شكل الصوت نتيجة بيانات السلاح وحالة الحدث، ثم نتيجة انتشار الصوت في البيئة.

لكن يجب التمييز بين **النموذج المرئي** و**النموذج الصوتي**:
- لا تكفي شبكة المضلعات أو خامات العرض وحدها لتحديد الصوت. فهي لا تصف بالضرورة حركة الأجزاء أو الرنين أو الضغط أو التوقيت.
- يرفق السلاح ببيانات صوتية authored أو مشتقة من تصميمه: نقاط/مراجع الانبعاث، خصائص ميكانيكية مجردة، خصائص الرنين والمواد المؤثرة، الاتجاهية، ومعلمات النموذج الإجرائي.
- يمكن إنشاء Acoustic Proxy مبسط من أجزاء مختارة من نموذج السلاح، مع sockets/anchors مسماة مثل muzzle أو receiver أو body. لا نحلل كل مثلث في النموذج المرئي داخل Audio Runtime، ولا نفترض أن كل تفصيل بصري له أثر صوتي مهم.
- يحتفظ Weapon Definition بمعرف Acoustic Profile المناسب، بينما يحتفظ Weapon Runtime State بحالة النسخة الحالية. ويبقى World/Weapon Simulation هو المالك للحقيقة الزمنية للأحداث؛ فلا يستنتج Audio Engine إطلاق النار من حركة الرسوم أو Animation وحدها.

#### 8.1.1 Decompose one discharge into related acoustic events

يُعامل إطلاق النار كـ Discharge Event جامع، لكنه قد يصدر عدة مساهمات صوتية مستقلة، لكل منها مرساة مكانية وتوقيت واتجاه وخصائص انبعاث خاصة بها:

1. **Muzzle impulse:** انبعاث النبضة/الضغط الأساسي من موضع الفوهة واتجاهها، مع ملف طيفي وزمني واتجاهية خاصة بالسلاح وحالته.
2. **Mechanical action:** أصوات التلامس والحركة الميكانيكية القريبة عندما تكون ممثلة في المحاكاة ومسموعة فعلاً؛ قد تقع قبل الحدث الأساسي أو بعده، ويحدد النموذج توقيتها النسبي.
3. **Projectile-associated wave:** مساهمة متحركة على مسار المقذوف إذا كانت سرعة المقذوف وشروط الوسط تجعل موجة الصدمة ممكنة. ليست صوتاً ثابتاً عند السلاح، ويجب أن يحسب كل مستقبِل ما إذا كان المسار/الموجة يمر به.
4. **Body/contact vibration:** اهتزازات تنتقل إلى اليد أو الحامل أو سطح التلامس، إذا كان World Simulation يمثل هذا الاقتران. لا تدمج تلقائياً مع الانبعاث الهوائي.
5. **Casing and world impacts:** اصطدامات الأجسام أو الأسطح التي تحدث فعلاً في العالم. تنشأ من World Events الخاصة بها، لا من تشغيل صوت إطلاق إضافي مركب داخل ملف السلاح.

ليست كل هذه المكونات إلزامية لكل سلاح أو لكل طلقة. يحدد النموذج ما ينطبق، وقد يحذف مكوناً عندما لا يكون موجوداً في محاكاة اللعبة.

#### 8.1.2 Static weapon descriptor versus runtime discharge event

**Static weapon/acoustic descriptor** يصف ما لا يتغير في كل طلقة، مثل:
- نوع نموذج التوليد وإصداره.
- المراجع الصوتية/الميكانيكية المجردة وAcoustic Proxy.
- muzzle socket ومراسي الأجزاء التي قد تصدر أصواتاً.
- خصائص الرنين والمواد والاتجاهية ومعايرة الانبعاث.
- مخطط المكونات الممكنة وسياسة اختلافها بحسب حالة السلاح أو الملحقات.

**Runtime Discharge Event** يصف ما حدث في هذه اللحظة، مثل:
- هوية السلاح/نسخته ومرجع الملف الصوتي.
- الطابع الزمني الدقيق وموقع/اتجاه الفوهة وقت الحدث.
- حالة التشغيل والملحقات الفعلية ذات الصلة صوتياً.
- مرجع المقذوف أو بيانات الحركة التي يحتاجها نموذج الموجة المتحركة.
- بذرة التنويع الحتمية ومعرف الحدث، لمنع التكرار أو اختلاف نتائج إعادة التشغيل.

لا ننسخ الملف الثابت إلى كل طلقة ولا نعيد تحليل النموذج المرئي في كل إطار. يمر الحدث إلى مولد مختزل bounded-cost، ثم تنتقل الانبعاثات الناتجة إلى نظام الانتشار والمواد والطقس والفراغات والمستقبلات.

#### 8.1.3 How weapon geometry and design should contribute

تؤثر بنية السلاح في النموذج بقدر ما تتوفر معلومات صوتية ذات معنى، لا بمجرد عدد المضلعات:
- موضع الفوهة واتجاه محور السبطانة يحددان موضع واتجاه الانبعاث الأساسي.
- الأبعاد/الخصائص الهندسية والمواد والرنين يمكن أن تؤثر في استجابة المصدر واتجاهيته عندما يدعم النموذج ذلك.
- الأجزاء المتحركة أو نقاط التلامس تُسجل كقنوات/أحداث ميكانيكية منفصلة عند الحاجة.
- الملحقات والتغييرات في إعداد السلاح تغيّر الخصائص ذات الصلة في النموذج، ولا تُترجم آلياً إلى خفض موحد لـ Master Gain.
- لا يُسمح لملف الصوت بوضع انعكاسات غرفة أو صدى خريطة ثابت داخله إذا كان Audio Propagation سيحسب ذلك من هندسة العالم؛ وإلا سنكرر الأثر مرتين.

نقطة مهمة: النموذج الصوتي لا يحتاج إلى محاكاة كاملة للاحتراق أو الموائع أو مرونة كل جزء. نبدأ بنموذج transient مختزل ذي معلمات واضحة، ونضيف دقة فقط عندما تثبت المقارنة المرجعية أنها تحسن النتيجة.

#### 8.1.4 Illustrative profile fragment (not a finalized schema)

المقطع التالي يوضح الفكرة فقط؛ لم تُحسم أسماء الحقول أو بنية TOML النهائية:

~~~toml
[construction]
mode = "procedural"

[procedural]
generator_id = "impulse.weapon_discharge.v1"

[procedural.weapon]
acoustic_proxy_id = "weapon_proxy.rifle_variant_a"
muzzle_anchor = "muzzle"
mechanical_profile = "weapon_mechanism.variant_a"
body_resonance_profile = "weapon_body.variant_a"

[procedural.weapon.event_components]
muzzle_impulse = true
mechanical_action = "when_world_event_occurs"
projectile_wave = "when_physical_conditions_apply"
body_contact_vibration = "optional"
world_impacts = "consume_separate_world_events"
~~~

يجب أن تتحقق أداة Profile Validator من وجود المراسي والمراجع، وصحة الوحدات والمديات، واتساق المكونات مع generator ID. أما القيم الديناميكية مثل الاتجاه والسرعة والموقع والتوقيت فتأتي من Runtime Event، لا من ملف Profile.

#### 8.1.5 Acceptance tests for a weapon-bound generator

- تغيير نوع/نسخة السلاح أو Acoustic Proxy يغيّر البصمة المولدة وفق المعلمات الموثقة، لا عبر تبديل WAV فقط.
- إطلاق السلاح نفسه في اتجاهات مختلفة يغيّر ما يصل إلى المستقبلات تبعاً للاتجاهية والانتشار.
- تغيير موضع المستقبِل أو العوائق أو المكان المفتوح/المغلق يغيّر الإشارة المستقبلة عبر Propagation، من دون تعديل Source Profile.
- لا تُنشأ موجة مقذوف متحركة إلا عندما تتحقق شروط النموذج والوسط؛ وتصل إلى المستقبلات وفق المسار والتوقيت، لا كطبقة عامة ملازمة لكل طلقة.
- لا تصدر أصوات الآلية أو الاصطدامات إلا عند وقوع أحداث العالم الممثلة.
- إعادة الحدث نفسه بالبذرة والمدخلات نفسيهما تعطي النتيجة الحتمية نفسها ضمن إعدادات الاختبار.
- لا يتسبب Animation أو rendering culling وحده في إنشاء/حذف إطلاق صوتي.
- لا يجري Audio Callback تحليلاً هندسياً للنموذج أو حلاً فيزيائياً مرتفع الكلفة أو I/O أو تخصيصاً غير محدود.
- تتم مقارنة النموذج بتسجيلات/قياسات مرجعية من زوايا ومسافات مختلفة، مع تسجيل مجال صلاحيته وأخطائه.

---

#### 8.1.6 Composed weapon configuration: weapon, ammunition, projectile and muzzle device

يجب ألا نحشر كل مواصفات التركيبة داخل Weapon Profile واحد. نقترح أربعة أوصاف مستقلة، ثم تكويناً runtime يربطها معاً:

**A. Weapon Acoustic Profile**
- Acoustic Proxy ومراسي الأجزاء ذات الصلة.
- وصف مجرد لآلية التشغيل والأحداث الميكانيكية المسموعة.
- خصائص المصدر الأساسية، والرنين والاتجاهية.
- الخصائص الهندسية التي يحتاجها النموذج فعلياً، مثل مرجع محور الفوهة ووصف هندسي مناسب للسبطانة.
- لا يُفترض أن كل قياس أو مضلع في المجسم المرئي يغيّر الصوت تلقائياً.

**B. Ammunition Acoustic Profile**
- فئة الذخيرة ووصف excitation/source envelope الذي يستهلكه نموذج الانبعاث.
- خصائص حدث الإطلاق التي تخص الذخيرة، مع فصلها عن أصوات آلية السلاح.
- لا تكرر هذه البيانات معلومات لا يملكها إلا نظام Ballistics، ولا تحول وصف الذخيرة إلى مجموعة حقول غير موثقة أو قيم رقمية بلا وحدات.

**C. Projectile Acoustic Profile**
- مرجع الشكل أو الفئة الهندسية للمقذوف.
- خصائص المقذوف التي يستخدمها نموذج الصوت، مثل الكتلة/الوصف الهندسي حيث تكون ذات صلة.
- خصائص الحركة الحالية، مثل متجه السرعة والمسار، تأتي من نظام Ballistics وقت التشغيل.
- يستهلك Audio Engine حالة المقذوف التي ينتجها World/Ballistics؛ ولا ينشئ محاكاة مقذوفات ثانية أو يخمن سرعته من الرسوم.
- لا تنشأ المساهمة الصوتية المتحركة تلقائياً لمجرد وجود مقذوف؛ بل تعتمد على شروط النموذج والوسط وسرعة الحركة الفعلية.

**D. Muzzle Device Acoustic Profile**
- يصف فئة الملحق المركب وتعديلاته الصوتية الموثقة.
- يربط التعديلات بقنوات الانبعاث المناسبة: الطيف، الغلاف الزمني، الاتجاهية، أو اقتران الانبعاث بالوسط.
- لا يعامل كل ملحق كـ gain موحد أو كمفتاح mute/unmute.
- الفئات ليست مترادفات: suppressor، muzzle brake/compensator، flash hider، وblast diverter تمثل وظائف مختلفة. لا نسمّيها كلها "مضخم صوت". وإذا كان المقصود جهاز تضخيم إلكتروني لخرج السماعات، فهذا ينتمي إلى Player Output وليس إلى تكوين السلاح الفيزيائي.

**Resolved Weapon Acoustic Configuration** هو تجميع للمراجع والإصدارات المتوافقة لهذه الملفات الأربعة، مع حالة الملحقات الفعلية. يمكن للسلاح نفسه استخدام ملفات ذخيرة/مقذوف مختلفة بحسب اللعبة، ويمكن استخدام فئة ذخيرة مشتركة مع أسلحة متعددة. لا ننشئ Profile جديداً يكرر البيانات لكل تركيبة؛ بل نتحقق من المراجع والقيود ثم ننشئ تكويناً محلولاً reusable.

##### لا يوجد متغير واحد اسمه weapon_power يكفي للصوت

لا نختزل أداء السلاح أو صوت الطلقة في قيمة عامة مثل `weapon_power = 0.8`. مصدر الصوت يعتمد على عدة مدخلات مستقلة، كما أن مصطلح "قوة السلاح" قد يعني أشياء مختلفة في أنظمة اللعبة. يجب أن يحدد كل model input معناه ووحدته ومصدره. خصائص الذخيرة/المقذوف الثابتة تأتي من ملفاتها، أما حالة الحركة والتوقيت الفعلية فتأتي من World/Ballistics. وتبقى قيم المعايرة الصوتية منفصلة عن قيم gameplay المجردة.

##### Illustrative composition (not a finalized schema)

~~~toml
[weapon_configuration]
weapon_profile = "weapon.rifle.family_a"
ammunition_profile = "ammunition.type_a"
projectile_profile = "projectile.profile_a"
muzzle_device_profile = "muzzle_device.none"

[weapon_configuration.generation]
mode = "procedural"
generator_id = "impulse.weapon_discharge.v1"

# A different valid configuration can reference another ammunition,
# projectile, or muzzle-device profile without duplicating weapon data.
~~~

هذا وصف تكوين فقط، وليس مجموعة مواصفات تصنيع أو قيم أداء لسلاح حقيقي. يجب أن تكون المراجع typed/versioned وأن يتحقق Profile Validator من وجودها وتوافقها.

#### 8.1.7 Optional Recorded and Hybrid weapon sources

يبقى مسار التسجيل الخارجي خياراً مشروعاً ضمن المخطط الموحد، وليس خروجاً عن معمارية المحرك:

- **Procedural:** يولد النموذج الانبعاث من ملفات السلاح والذخيرة والمقذوف والملحقات وحالة الحدث.
- **Recorded:** يستخدم ملفاً أو عدة ملفات كصوت مصدر authored. يظل المصدر مرتبطاً بموقع واتجاه الحدث ويمر عبر عقود الانتشار والمستقبلات المشتركة.
- **Hybrid:** يجمع مولداً إجرائياً مع طبقة/طبقات مسجلة ذات أدوار واضحة. قد يعطي التسجيل هوية صوتية مميزة، بينما يضيف النموذج تغيرات الحدث أو الطبقات الإجرائية التي تتفاعل مع حالة العالم. يجب تحديد التزامن ومنع تكرار الحدث أو الطاقة.

للأسلحة الخيالية، لا نحتاج إلى ادعاء أن لها نظيراً فيزيائياً حقيقياً أو إجبارها على قيم سلاح واقعي. يمكن للمصمم اختيار:
- نموذج Procedural خيالي ذي معلمات authored ومعلنة بأنها simulation-relative.
- ملف Recorded يعطي هوية صوتية مميزة.
- Hybrid يستخدم التسجيل كطبقة شخصية/نسيج صوتي، مع مكونات إجرائية مرتبطة بحركة المقذوف والحدث والعالم، إذا كان ذلك مفيداً.

حتى عند استخدام التسجيل، يجب توثيق ما إذا كان Dry أو Processed أو Field Recording. لا نعيد إضافة صدى أو اتجاهية/Spatialization مخبوزة في التسجيل إذا كانت مرحلة Propagation ستنتجها من العالم، إلا إذا عُرّفت طبقة المعالجة صراحةً.

#### 8.1.8 Additional acceptance tests for composed weapon configurations

- يمكن لسلاح واحد استخدام تكوينات ذخيرة/مقذوف مختلفة دون تكرار Weapon Acoustic Profile.
- يمكن لذخيرة واحدة أن ترتبط بأكثر من Weapon Profile عندما تسمح قواعد المحتوى بذلك.
- يغير Muzzle Device Profile القنوات التي ينص عليها فقط؛ لا يتحول إلى خفض/رفع شامل غير مفسر.
- لا تعتمد موجة المقذوف المتحركة على فئة المقذوف وحدها؛ يجب أن تستخدم حالة Ballistics الفعلية والوسط وشروط النموذج.
- لا يؤدي اختلاف المجسم المرئي وحده إلى فرق صوتي إلا إذا كان الاختلاف مربوطاً بمدخل acoustic proxy موثق.
- تعمل مصادر Recorded وProcedural وHybrid عبر عقد انتشار/مستقبل واحد، مع منع double reverb وdouble-trigger.
- يمكن لسلاح خيالي استخدام قيماً authored-relative دون الادعاء بأنها قياسات SPL أو خصائص سلاح حقيقي.
- يرفض Validator المراجع المفقودة أو إصدارات Profiles غير المتوافقة أو الوحدات الملتبسة.

---

## 9. Creature vocalizations: anatomy-informed source/filter models

نداءات المخلوقات تحتاج إلى نموذج مختلف عن إطلاقات النبضات. يمكن أن يستخدم المصدر:
- Oscillator أو نمط اهتزاز يمثل عضو الصوت.
- Airflow/pressure control أو طاقة المصدر.
- Resonant filter يمثل الجهاز الصوتي/الممرات الرنانة.
- Noise component للتنفس والاضطراب.
- Nonlinear behavior اختياري: subharmonics, roughness, irregular oscillation or biphonation.
- Temporal call contour: rise/fall, pulse trains, repeated bouts, breath gaps.
- Individual variation في الحجم/العضو/التحكم والحالة.

في الحيوانات المعروفة، يمكن استلهام source-filter theory من بيانات التشريح والقياسات الصوتية. لكن لا يجوز افتراض أن الصوت الدقيق لديناصور منقرض معروف؛ في هذه الحالات نبني profile خيالياً/تصميمياً مع وسم واضح بأنه artistic/speculative، ونستخدم الأدلة المقارنة بحذر.

ينبغي أن يتحكم AI/Creature Simulation في نية النداء وحالته (تحذير/تواصل/استغاثة...)، ثم يحول Vocal Source Model تلك المتغيرات إلى انبعاث. المعنى الاجتماعي ليس مجرد pitch؛ إنه نمط صوتي وسياق وهوية وعلاقة بين الأفراد.

---

## 10. Rivers and flowing water: flow fields, bubbles, impacts and spatial distribution

الصوت المسموع لتدفق الماء ليس ناتجاً من سرعة النهر وحدها. يعتمد على:
- سرعة وعمق ومعدل تدفق الماء.
- اضطراب الجريان والدوامات.
- احتجاز/دخول الهواء والفقاعات.
- اصطدام الماء بالصخور والأسطح.
- السقوط والشلالات والرش/التناثر.
- شكل القناة وخشونة القاع والعوائق.
- انتقال الصوت في الماء والهواء والاهتزاز إلى قاع النهر/الصخور.

قد يُستخدم نموذج procedural يعتمد على أحداث/جسيمات فقاعات رنانة واصطدامات، مع عدة مصادر موزعة على أجزاء التدفق. يمكن تخزين مجموعة oscillator states مختارة أو أخذ عينات منها بدلاً من محاكاة كل فقاعة وجزيء فعلي.

الصوت الهوائي للماء، والصوت المحمول داخل الماء، والاهتزاز الأرضي الناتج عن تفاعل التدفق مع القاع ليست مساراً واحداً. قد ينتج التدفق turbulent bed vibration/seismic noise بصورة مستقلة عن الموجة الصوتية الهوائية.

للنهر الممتد، نستخدم Region/Area source مع local subregions أو representative emitters. لا ننشئ emitter على كل voxel أو particle. يتغير soundscape مع flow state لكن عدد الأصوات المحسوبة يظل ضمن ميزانية.

---

## 11. Lava and volcanic sources: do not assume a generic constant roar

الصوت المرتبط بالحمم البركانية يجب أن ينقسم إلى آليات مختلفة، لا إلى ملف "lava.wav" دائم:
- Gas release and turbulent jets.
- Bubble oscillation/bursting on lava lakes.
- Lava fountain or gas-rich eruptive activity.
- Rockfall and solid impacts.
- Crust fracture/thermal cracking if the world simulation models those events.
- Steam/water interaction if contact with water is explicitly represented.
- Ground-borne seismic vibration and airborne infrasound/audible signals.

قد تكون بعض الإشارات منخفضة جداً (infrasound) ولا يسمعها الإنسان طبيعياً لكنها قابلة للقياس بمستشعر مناسب. وتظهر القياسات البركانية أن الفقاعات والغاز والتدفقات/النافورات البركانية قد تنتج إشارات مختلفة في الطيف والزمن، وقد تتغير مع تغير ديناميكيات المصدر. لا ينبغي تعميم نتائج بحيرة حمم أو نافورة بركانية على كل تدفق حمم هادئ.

### 11.1 Suggested model composition

- Continuous low/variable source bed فقط عندما تكون هناك آلية مصدر مستمرة في حالة العالم.
- Procedural gas/turbulence component عندما تكون معدلات الغاز/الاضطراب متاحة.
- Bubble oscillator/event model للأحداث المتقطعة.
- Recorded detail layers اختيارية للتفاصيل التي يصعب توليدها جيداً.
- Rock/crust impact event models مرتبطة بحدث في World Simulation.
- Separate infrasound/ground-vibration channels عند الحاجة.

تدفق حمم بطيء وهادئ قد لا ينتج الزئير السينمائي المستمر الذي نتوقعه من الأفلام. أي صوت درامي إضافي يجب أن يوسم كاختيار فني لا كحقيقة فيزيائية.

---

## 12. Fidelity and performance tiers

نقسم التوليد والمحاكاة إلى درجات:

- **S0 — Recorded playback:** تشغيل ملف مناسب مع Source Profile وتحكم مكاني؛ يستخدم كخيار محتوى.
- **S1 — Parameterized procedural:** ضوضاء/مرشحات/مذبذبات بسيطة تتحكم بها متغيرات المصدر.
- **S2 — Reduced-order physical model:** نموذج مبسط لفقاعات/رنين/impulse/source-filter/impact/turbulence يربط متغيرات العالم بخصائص الإشارة.
- **S3 — Offline/high-fidelity model:** حسابات أو محاكاة أغنى خارج الزمن الحقيقي، تنتج جداول أو استجابات/ميزات جاهزة تستخدم في Runtime.
- **S4 — Research-grade coupled simulation:** مجال بحثي اختياري وليس هدف المحرك الأساسي.

هذه مستويات جودة للتنفيذ، لا قيمة جمال أو مقياس نجاح وحيد. يجب اعتماد المستوى لكل مصدر بحسب فائدته واختبارات السمع والأداء.

---

## 13. Profile validation and fallback rules

يرفض validator:
- schema version غير مدعوم.
- generator ID غير معروف.
- وحدات ناقصة أو متعارضة.
- نطاقات ترددية غير مرتبة أو متداخلة بلا تعريف.
- Recorded mode بلا asset references صالحة.
- Procedural mode بلا generator model.
- Hybrid mode بلا الطرفين أو بلا mix policy.
- semantic confidence خارج المجال المسموح.
- vibration profile يستخدم وحدة صوت هوائي دون تعريف coupling.
- hard range cutoff بلا سياسة/نموذج صريح.
- references إلى profiles أو assets غير موجودة.

عند نقص profile:
- يمكن تطبيق default موثق إذا كان آمناً.
- يمكن التحول إلى fallback profile محدد صراحةً.
- يمكن تعطيل المصدر مع diagnostic واضح.
- لا نخترع قيم dB SPL أو semantics أو physics بلا إعلان.
- لا ننتقل بصمت من Procedural إلى Recording أو العكس.

---

## 14. Verification plan

1. **Schema round-trip:** تحميل/تحقق/تسلسل ملف Profile مع حفظ القيم والوحدات والمراجع.
2. **Mode validation:** قبول/رفض Recorded/Procedural/Hybrid وفق الأقسام المطلوبة.
3. **Profile versus instance:** تحريك مصدرين يستخدمان Profile واحداً دون نسخ الملف أو تغيير خصائصه المشتركة.
4. **No-recording procedural source:** تشغيل مصدر إجرائي من دون قسم assets.
5. **Recorded exception:** تشغيل ملف واحد اختيارياً دون إدخال محاكاة إجرائية إضافية.
6. **Hybrid synchronization:** مزامنة bed إجرائي مع event recordings دون double-trigger أو energy duplication.
7. **Range hint:** تغيير مدى LOD لا يغير نتيجة الانتشار الفيزيائية بشكل غير مبرر.
8. **Semantic gate:** لا يستجيب AI لوسم لم يكتشفه أو يتعرف عليه.
9. **Vibration separation:** يختلف مستقبل airborne-only عن مستقبل حساس للـ ground vibration.
10. **Weapon transient:** يتغير شكل النبضة والطبقات المكونة عند تغيير profile/source state؛ لا يقتصر على Master Gain.
11. **Creature vocal model:** يمكن تغيير حجم العضو/الرنين/الجهد/الحالة لإنتاج تنوع مترابط لا pitch random فقط.
12. **River flow:** تغير معدل/اضطراب التدفق/الفقاعات/الاصطدامات يغير التوليد مكانياً وزمنياً.
13. **Lava source states:** تختلف فقاعات الحمم والنافورة الغازية وسقوط الصخور والاهتزازات كآليات مستقلة.
14. **Callback safety:** لا file I/O ولا unbounded allocation ولا high-cost physical solve داخل Audio Callback.
15. **Reference validation:** تقارن الإشارات المولدة بتسجيلات/قياسات مرجعية، مع حفظ حدود النموذج وعدم ادعاء مطابقة غير مقاسة.

---

## 15. Research references

- [Biomechanical Models to Represent Vocal Physiology: A Systematic Review](https://doi.org/10.1016/j.jvoice.2021.02.014) — مراجعة تصنف نماذج المصدر الصوتي، والمرشح/الجهاز الصوتي، والتفاعل بين تدفق الهواء والمصدر والمرشح.
- [Formant analysis of vertebrate vocalizations: achievements, pitfalls, and promises](https://pmc.ncbi.nlm.nih.gov/articles/PMC11974057/) — يشرح Source–Filter theory للحيوانات ومخاطر تعميم تحليل الفورمانت على كل النداءات.
- [Procedural Synthesis of Gunshot Sounds Based on Physically Motivated Models](https://doi.org/10.1007/978-3-319-53088-8_4) — يصف نموذج توليد إجرائياً بارامترياً موجهاً فيزيائياً، ويبين جدوى تفكيك حدث الإطلاق وربطه بمعلمات المصدر.
- [Procedural Synthesis of Gunshot Sounds Based on Physically Motivated Models](https://doi.org/10.1007/978-3-319-53088-8_4) — يعرض نموذج توليد إجرائياً بارامترياً لأصوات الإطلاق لأغراض المحتوى التفاعلي، ويستخدم خصائص عامة للسلاح والمقذوف ضمن تفكيك الحدث إلى مكوناته.
- [Model calculations and measurements of shooting sound in practical situations](https://doi.org/10.1121/10.0024752) — دراسة منشورة عام 2024 تقارن بين حسابات وقياسات صوت الفوهة وصوت المقذوف وتبين أثر الانتشار والحواجز والأرض.
- [Variations in recorded acoustic gunshot waveforms generated by small firearms](https://doi.org/10.1121/1.3557045) — دراسة تجريبية عن اختلاف الإشارات باختلاف مصدر الإطلاق والمسافة والزاوية والانعكاسات.
- [ISO 17201-2:2025 — Acoustics: Noise from shooting ranges, muzzle blast](https://www.iteh.fr/catalog/standards/iso/df1da921-c983-4309-97c8-b4f74eb1d8b3/iso-17201-2-2025) — مرجع معياري يوضح أهمية بيانات الانبعاث المعتمدة على التردد والاتجاه، وأن أجهزة الفوهة قد تغير مجال الانبعاث؛ نستخدمه كمرجع للمفاهيم والوحدات لا كقائمة تصميم للملحقات.
- [Variations in recorded acoustic gunshot waveforms generated by small firearms](https://pubmed.ncbi.nlm.nih.gov/21476632/) — يبين أن الإشارات المسجلة تتكون من أحداث متعددة وتتغير باختلاف المسافة وزاوية المستقبِل والانعكاسات.
- [Model calculations and measurements of shooting sound in practical situations](https://pubmed.ncbi.nlm.nih.gov/38341747/) — يدرس مساهمتي صوت الفوهة وصوت المقذوف وتأثير الأرض والحواجز والانتشار في الإشارة المستقبلة.
- [The reduction of gunshot noise and auditory risk through the use of firearm suppressors and low-velocity ammunition](https://pmc.ncbi.nlm.nih.gov/articles/PMC8588962/) — مرجع للتمييز بين أثر تقليل muzzle blast وبقاء مكونات صوتية أخرى بحسب الحالة.
- [Harmonic Fluids — SIGGRAPH 2009](https://www.cs.cornell.edu/projects/HarmonicFluids/) — نموذج إجرائي لفقاعات رنانة مرتبط بمحاكاة تدفق المياه، يشمل القطرات والصبّ والجريان والتناثر.
- [Liquid-solid interaction sound synthesis](https://doi.org/10.1016/j.gmod.2019.101028) — يميز صوت الفقاعات عن صوت الاصطدام بين الماء والسطح الصلب.
- [A physical model for seismic noise generation by turbulent flow in rivers](https://doi.org/10.1002/2014JF003201) — يدرس الاهتزازات الأرضية الناجمة عن اضطراب التدفق واحتكاكه بقاع النهر، ويميزها عن الموجات الصوتية في الماء والهواء.
- [USGS — Sounds we can't hear teach us about lava lakes](https://www.usgs.gov/observatories/hvo/news/volcano-watch-sounds-we-cant-hear-teach-us-about-lava-lakes) — يصف أصوات فقاعات بحيرات الحمم وتسجيلات infrasound والتمييز بين مسارات الهواء والأرض.
- [Lava fountain jet noise during the 2018 eruption of fissure 8 of Kīlauea volcano](https://doi.org/10.3389/feart.2022.1027408) — يربط خصائص نافورة الحمم وغازاتها بإشارات infrasound المقاسة.

---

**End of CRE-AUDIO-014 — Version 0.3.0**
