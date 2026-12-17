# Data-Driven World Capabilities and Modular Audio Sub-Engines

**Document ID:** CRE-AUDIO-016  
**Version:** 0.6.0  
**Status:** Proposed architecture / pre-implementation design  
**Last updated:** 2026-12-17  
**Parent:** Audio Engine — Technical Design Specification  
**Related:** Documents 02, 03, 04, 07, 08, 12, 13, 14, 16, 17 and 18

> تحدد هذه الوثيقة كيف يصف محتوى العالم قدراته واحتياجاته عبر بيانات منظمة، وكيف يحول المحرك تلك البيانات إلى وحدات ومحركات فرعية متاحة ونطاقات عمل وطلبات تنفيذ. كما تحدد بنية مصدرية مقسمة إلى sub-engines متخصصة تتشارك نواة واحدة. المخططات والأمثلة توضيحية وليست قراراً نهائياً بصيغة TOML أو API أو build system. لم يُنفذ أي resolver أو registry أو sub-engine runtime بعد.

---

## 1. Purpose and governing principles

نريد أن يقرأ المحرك وصف العالم ومواده ومصادره مرة عند نقطة التحميل المناسبة، ويتعرف من خلاله على القدرات المطلوبة، ثم يستخدم هذه المعرفة لتجهيز البيانات والوحدات الضرورية فقط.

الأهداف:
- لا تهيئة شاملة لكل ميزة في كل مستوى.
- لا تحليل متكرر لملفات الإعداد أو إعادة اكتشاف خصائص المنطقة في كل إطار.
- لا شروط برمجية صلبة لكل خريطة أو كهف أو محيط أو نوع مادة.
- لا تحميل كامل لبيانات كل العالم عندما تكفي منطقة نشطة وملخصات المناطق البعيدة.
- لا تكرار لمحركات الصوت أو المازج أو إدارة الذاكرة داخل كل sub-engine.
- إمكانية تطوير واختبار وبناء كل وحدة متخصصة بصورة مستقلة ضمن شجرة مصدر واحدة.
- تحديد احتياجات المحتوى أثناء authoring/build، ثم تجهيز ما يلزم أثناء runtime، واستدعاء العمليات عند الحاجة الفعلية.
- إبقاء القرارات الفيزيائية والخوارزميات داخل الكود المختص، بينما تصف البيانات الخصائص والقدرات والمعلمات والمراجع والنطاقات.

ليس الهدف إزالة كل شروط if من البرمجيات؛ فالتحقق من صحة المدخلات والتعامل مع حالات الفشل يحتاجان تفرعات منطقية. الهدف هو التخلص من تكرار شروط خاصة بأسماء الخرائط والبيئات والمواد داخل كل نظام، واستبدالها ببيانات وقدرات عامة ومسارات dispatch واضحة.

---

## 2. Terms: do not collapse different meanings

| Term | Meaning |
|---|---|
| Source availability | وجود كود الوحدة في مستودع المصدر |
| Build inclusion | إدخال ملفات الوحدة واعتمادياتها في build مستهدف |
| Runtime registration | تسجيل الوحدة وإمكانية التعرف عليها داخل Runtime |
| Runtime activation | تهيئة الوحدة والسماح لها بالعمل في نطاق معين |
| Scoped applicability | انطباق القدرة على world/region/space/material/source/receiver |
| Invocation | طلب عملية محددة من الوحدة بسبب event/query أو تحديث مستمر معلن |
| Content capability | قدرة يعلن المحتوى أنه يحتاجها أو أن البيئة تتضمنها |
| Module capability | وظيفة تنفيذية توفرها وحدة مترجمة للمحرك |
| Baked data | نتائج محسوبة مسبقاً ومرفقة بإصدارات واعتماديات يمكن التحقق منها |
| Sub-engine | وحدة متخصصة بواجهة ومسؤولية وبيانات داخلية محددة، تعمل تحت Core/Runtime مشترك |

وجود Content Capability لا يعني أن الكود موجود في build؛ ووجود Module لا يعني أن البيئة الحالية تحتاجه؛ وانطباقه على منطقة لا يعني أن solver يجب أن يعمل باستمرار.

---

## 3. Data-driven content hierarchy

تُفصل البيانات بحسب مستوى ثباتها ونطاقها. لا ينبغي نسخ كل إعداد العالم إلى كل كيان أو خلية.

### 3.1 Build Target / Content Set Manifest

يحدد مجموعة المحتوى التي ستدخل إصداراً معيناً:
- عوالم ومستويات/خرائط مشمولة.
- منصات build المستهدفة.
- الأدوات المطلوبة لمعالجة المحتوى.
- capabilities المطلوبة والاختيارية على مستوى الحزمة.
- إصدار المخطط ونسخ البيانات المرجعية.

Build pipeline يجمع احتياجات المحتوى المستهدف بدلاً من أن يكتب المطور قائمة عشوائية من الوحدات في كل مرة. ويمكن للمطور إضافة أو استبعاد قدرات اختيارية عبر product/build profile مع validation.

### 3.2 World Manifest

يصف خصائص العالم العامة وقدراته المتوقعة:
- الوحدات والوسائط الفيزيائية الموجودة: air, water, solids, vacuum-like exterior وغيرها وفق نموذج العالم.
- أنواع البيئات ومخططات المواد المتاحة.
- معرفات المناطق/المساحات والبيانات المخبوزة.
- capabilities المطلوبة والاختيارية.
- حدود التحميل والتدفق والذاكرة العامة.
- إصدارات geometry/material/audio schema.

لا يضع هذا الملف كل حالة ديناميكية لكل كائن. إنه manifest ثابت يربط محتوى العالم بمخطط تشغيله.

### 3.3 Region / Acoustic Space Manifest

يصف نطاقاً أصغر:
- region/space ID وgeometry revision.
- الوسط أو الوسائط الموجودة وخصائصها.
- معرفات المواد والبوابات والاتصال بمناطق أخرى.
- required/optional/present capabilities.
- ملفات acoustic bake أو response lookup ذات الصلة.
- تلميحات التحميل وLOD والميزانية، وليست حدود انتشار صلبة.

قد تحتوي منطقة محيطية على water-surface/ocean capabilities، بينما منطقة يابسة لا تحتويها. وقد يحتوي كهف على مادة مسامية في بعض الجدران فقط؛ فلا تصبح كل أسطح الكهف مسامية لمجرد وجود تجويف.

### 3.4 Material Profile

يصف خصائص المادة ذات الصلة بالصوت:
- material ID/version.
- القيم المشتركة: density/porosity/roughness أو غيرها عندما يدعمها النموذج والوحدة.
- response model ID أو baked response reference.
- مجال التردد والصلاحية والمعايرة/المصدر.
- required/optional advanced response capabilities.
- fallback التقليدي عند غياب النموذج المتقدم.

Material Profile لا يستدعي solver بنفسه. يحدد response الذي ينبغي أن يستهلكه Material/Propagation sub-engine.

### 3.5 Source / Receiver Profiles

تظل الوثيقتان 12 و13 مرجعاً لخصائص المصادر والطبقات المسجلة والإجرائية والهجينة. أما Receiver Profiles وحساسية المستمعين والأجهزة فتُراجع في الوثيقتين 09 و10. تشير هذه الملفات إلى model/capability IDs وإعداداتها، لكنها لا تستطيع تفعيل كود غير موجود أو غير مسموح به.

### 3.6 Dynamic World State

الموقع والحركة والسرعة والتدفق والضغط وحالة الكائن والحوادث والتغيرات الهندسية تأتي من World/ECS/Ballistics/Physics أثناء اللعب. لا تُقرأ من manifests الثابتة في كل إطار ولا تُخزن داخل profile بارد قابل لإعادة الاستخدام.

---

## 4. Capability declarations: required, optional, present

يجب التفريق بين ثلاث قوائم:

- **required_capabilities:** غياب الوحدة أو البيانات التي تحققها يمنع تشغيل المحتوى كما صُمم. يجب إيقاف التحميل أو إظهار خطأ محتوى مفهوم.
- **optional_capabilities:** تحسن المحاكاة عند توفرها، ويجب أن يحدد المحتوى fallback مقبولاً عند غيابها.
- **present_capabilities:** تصف حقائق البيئة الموجودة فعلياً في النطاق، مثل ماء أو مادة مسامية أو وسط غازي. لا تعني وحدها أن كل النماذج المتقدمة المعرّفة لهذه الظاهرة يجب أن تعمل.

مثال مفاهيمي:

~~~toml
schema_id = "corp.audio.world-capabilities"
schema_version = 1
world_id = "temperate_terrestrial_world"

[capabilities]
required = [
    "acoustics.airborne",
    "acoustics.terrain",
    "receivers.biological_hearing"
]

optional = [
    "sources.creature_vocal",
    "sources.river_flow",
    "materials.advanced_porous_response"
]

[present]
media = ["air", "solid"]
environment_features = ["forest", "river", "caves"]
~~~

هذا المثال يصف العالم عموماً. أما طلبات المادة والنموذج فيجب أن تكون أدق على مستوى Material/Region/Source، وإلا سنحمّل العالم كله خصائص قد لا توجد إلا في موضع صغير.

### 4.1 Capability IDs

- IDs ثابتة ومؤهلة namespace، مثل sources.weapon.transient أو materials.porous.response.
- لا تستخدم أسماء الخرائط أو نصوص العرض كمعرفات تنفيذ.
- كل ID يعلن schema/interface compatibility.
- يحتفظ كل model/profile بإصداره ومراجع اعتماده.
- يجب التحقق من أن capability التي يطلبها المحتوى لها provider في build/runtime.
- optional capability الغائبة تحتاج fallback معلناً؛ required capability الغائبة خطأ لا يتحول بصمت إلى نتيجة مختلفة.

---

## 5. Build-time content capability resolution

المسار المقترح:

1. يحدد المطور Build Target / مجموعة العوالم والمستويات التي ستدخل الإصدار.
2. يفحص Content Inventory manifests والمواد والمصادر والأدوات.
3. يجمع required وoptional capability requests.
4. يحل dependency graph للوحدات ويكشف التعارضات والدورات.
5. يختار build modules التي توفر القدرات المطلوبة، مع الاعتماديات الإلزامية.
6. يفصل Offline Tools عن Runtime Modules.
7. ينتج Build Capability Manifest يذكر ما تم تضمينه وما استُبعد وسبب القرار.
8. يتحقق من كل Source/Material/Region Profile مقابل الوحدات والـ schema versions المتاحة.

أمثلة:
- منتج/حزمة أرضية بالكامل لا تضمّن ocean/space sub-engines الاختيارية.
- لعبة فيها خرائط برية ونهرية قد تضمّن liquid-flow module، دون ضرورة ocean-wave/tide modules.
- لعبة تضم مستوى محيطياً واحداً يمكن أن تبني الوحدة مرة واحدة في البرنامج المشترك، لكن لا تشغلها في الخرائط البرية.
- مادة متقدمة قد تحتاج Offline Baker في pipeline، بينما Runtime يحتاج فقط response table lookup؛ لا ضرورة لوضع solver كامل في ملف اللعبة.

يمكن للمحتوى الاختياري أن يكون غير مطلوب في build. إذا أضيف لاحقاً مستوى يحتاج capability غير موجودة، يجب إعادة بناء target متوافق أو تقديم module package مدعوم صراحة. لا يمكن للبيانات أن تنشئ خوارزمية غير مترجمة.

---

## 6. Runtime preparation: parse once, resolve once, reuse

لا نريد أن يقرأ Audio Runtime ملفات TOML/JSON أو يبحث عن النصوص أو يحلل dependencies في كل إطار.

المسار المقترح عند تحميل اللعبة/العالم:
1. قراءة manifests والبيانات على Control/Loading Thread.
2. التحقق من schema versions والـ IDs والوحدات والمراجع والـ content hashes.
3. حل النصوص والمراجع إلى handles/indices ثابتة داخل الجلسة.
4. إنشاء immutable snapshots للبيانات الثابتة المناسبة.
5. إنشاء capability masks/sets وregion/material indices وفهارس spatial/portal المناسبة.
6. تحميل/تهيئة الوحدات المطلوبة للنطاق المحمّل فقط.
7. تسليم handles/commands مختصرة إلى Runtime hot paths.

### 6.1 Do not rescan the entire world each frame

يجب تجنب:
- parsing للملفات داخل Update/Render/Audio callback.
- المرور على كل منطقة وكل مادة وكل مصدر في كل frame للتحقق مما يحتاجه.
- إعادة حل module IDs أو profile strings في hot loops.
- تخصيص buffers ضخمة لكل كيان احتياطياً.
- تشغيل كل sub-engine على كل entity حتى لو لم يطلبه.

بدلاً من ذلك:
- احتفظ بactive region lists وindices وcapability bitsets بعد التحقق.
- استخدم event/query queues لتوجيه العمل إلى الوحدة المناسبة.
- استخدم region/material/source handles بدلاً من إعادة lookup النصي.
- خزّن النتائج الثابتة أو البطيئة الحساب في cache/lookup/baked data.
- جدولة العمل المستمر فقط للوحدات التي تعلن أنها تحتاجه وبمعدل/ميزانية محددين.

Bitsets أو tables أو IDs وسائل تنفيذ محتملة وليست قرار data layout نهائياً. نختارها بعد القياس.

### 6.2 Streaming and memory

ليس المقصود تحميل كل بيانات العالم مرة واحدة. نقسم الموارد:
- global manifests وschema tables الصغيرة تحمل مرة عند إنشاء العالم.
- بيانات المنطقة تحمل عند دخول المنطقة إلى نطاق streaming المناسب.
- Material Profiles المشتركة يمكن أن تتشارك handles بدلاً من نسخ البيانات.
- runtime instances والbuffers تُخصص عند وجود مصدر/طلب فعلي، ضمن budgets.
- عند خروج المنطقة من النطاق، تحرر الموارد التي لا يحتاجها أي مستخدم آخر.
- تبقى ملخصات الأحداث/المناطق النائمة بالحد الذي تتطلبه محاكاة العالم.

### 6.3 Dynamic changes and local invalidation

البيانات التي لا تتغير يمكن قراءتها مرة والاحتفاظ بنسخة ثابتة. لكن العالم قد يتغير:
- حفر نفق أو انهيار جدار يغير geometry/portal revisions.
- تغير مادة أو سطح يغير Material binding.
- ارتفاع تدفق نهر أو جفافه يغير dynamic source state.
- تغير حالة المنطقة يغير active capability/work list.

لا نعيد تحميل كل العالم. يرسل World Engine delta/event وrevision جديدة، ثم نحدّث الجزء المتأثر: المنطقة أو المادة أو المصدر أو bake dependency. يجب أن تكون صلاحية cache مرتبطة بالإصدارات والـ hashes حتى لا نستخدم بيانات قديمة.

---

## 7. Data-driven dispatch instead of map-specific branching

المطلوب ليس إزالة if من اللغة؛ فهذا غير واقعي ولا مرغوب. المطلوب إزالة شروط المحتوى المتكررة التي تسأل عن اسم الخريطة أو نوع الكهف في عشرات الأنظمة.

نستبدل ذلك بعقد عام:
- بيانات المستوى تحدد capabilities.
- Region/Material/Source handles تشير إلى ملفاتها المحققة.
- registry يربط capability/model ID بمزود التنفيذ.
- dispatcher يتلقى event/query typed ويستدعي الوحدة التي تدعم ذلك النوع.
- الوحدة تتحقق من صلاحية النطاق والمدخلات وتعيد result/status.
- cache/indices تتجنب إعادة الاستنتاج والبحث عن نفس الحقائق في كل مرة.

تظل هناك تفرعات طبيعية داخل الخوارزميات وحالات الخطأ والfallback. لا ينبغي إخفاؤها في طبقات بيانات غامضة؛ بل توضع في الوحدة المالكة للسلوك وتختبر.

---

## 8. Modular source architecture: specialized sub-engines

تقسم الشيفرة إلى محركات فرعية/وحدات متخصصة، لكنها تتشارك Audio Core وAudio Runtime ولا تنشئ دورة حياة مستقلة مكررة لكل وحدة.

### 8.1 Shared Audio Core

يحتوي فقط على الخدمات والعقود المشتركة التي تحتاجها وحدات متعددة:
- typed handles/IDs and versioned interfaces.
- module/capability registry and dependency validation.
- event/query contracts and command queues.
- memory/resource ownership and allocator interfaces.
- lifecycle and scheduling.
- shared time/unit conventions.
- diagnostics and error/status contracts.
- real-time-safe publication/snapshot mechanisms.

يجب أن يبقى Core صغيراً ومستقراً وألا يتحول إلى مكان توضع فيه كل الخوارزميات لمجرد أنها مشتركة جزئياً.

### 8.2 Candidate sub-engines

| Sub-engine / module family | Responsibility |
|---|---|
| Source Generation | توليد انبعاث الأسلحة والنداءات والمياه والظواهر الأخرى |
| Propagation | انتقال الإشارة عبر الوسط والهواء/الماء/الاهتزاز بحسب النماذج المتاحة |
| Material Response | خصائص الانعكاس/الامتصاص/الانتقال واستجابات المواد المتقدمة |
| Acoustic Spaces | الفراغات والبوابات والمسارات والكهوف والأنفاق |
| Receiver & Perception Adapter | تحويل الإشارة الواصلة إلى خصائص استقبال قابلة للاستهلاك؛ تبقى قرارات AI في نظامها |
| DSP & Mixing | معالجة الإشارة والمزج والخرج |
| Resource & Asset | تحميل/فك الترميز/streaming للملفات المسجلة |
| Platform Output | ربط التدفق بأجهزة ومنصات الإخراج |
| Offline Analysis & Baking | تحليل الأصول وتجهيز الخريطة والاستجابات المخبوزة، خارج Runtime الإنتاجي |

هذه عائلات مرشحة؛ ليس مطلوباً أن يصبح كل صف target library مستقل. نفصل الوحدة عندما يكون لها عقد واختبارات ودورة حياة أو اعتماديات مستقلة بوضوح. وإلا يمكن أن تكون مجموعة ملفات داخل sub-engine أكبر.

### 8.3 Example source tree

هذا اقتراح تنظيمي أولي، وليس directory layout نهائياً:

~~~text
include/audio/
    audio_api.h
    audio_types.h
    audio_events.h

src/core/
    lifecycle/
    module_registry/
    capability_resolver/
    scheduler/
    memory/
    diagnostics/

src/subengines/source/
    weapon/
    creature_vocal/
    liquid/
    volcanic/

src/subengines/propagation/
    airborne/
    waterborne/
    vibration/

src/subengines/material/
    standard/
    porous_advanced/

src/subengines/spaces/
    regions/
    portals/

src/subengines/receiver/
    biological/
    sensor_adapters/

src/subengines/dsp/
    graph/
    filters/
    mixer/

src/backends/
    windows/
    android/

tools/
    asset_analyzer/
    audio_baker/
    reference_renderer/

data/
    schemas/
    capabilities/
    profiles/
    materials/
    worlds/

tests/
    unit/
    integration/
    reference_scenes/
    build_matrix/
~~~

الهدف من هذا التقسيم هو ملكية واضحة للملفات والواجهات، وليس إنشاء عشرات المكتبات الصغيرة التي تعتمد بعضها على بعض في كل سطر. لا يتم تقرير targets النهائية إلا بعد تعريف dependency graph وقياس أثرها على build.

### 8.4 Module interface and ownership

لكل sub-engine:
- module descriptor يعلن ID/version/interface version/dependencies/platform/execution domain.
- public interface/header يحدد العمليات والبيانات المقبولة.
- internal implementation لا يتسرب إلى الوحدات الأخرى.
- يحدد مالك الموارد والذاكرة وعمر كل handle.
- يحدد thread-safety وwork mode (event/query/continuous/baked lookup).
- يحدد CPU/memory budget وfallback/error behavior.
- يملك unit tests وintegration/reference tests.
- يوضح ما إذا كان live-safe أو يحتاج source/region/engine reinitialization.

لا ينشئ كل sub-engine جهاز صوت أو mixer خاصاً به أو مدير ذاكرة موازياً. Device/Output وRuntime orchestration مشتركة. ولا نسمح بدورات اعتماد.

---

### 8.5 Cooperative sub-engine scheduling — decentralized work, shared coordination

عبارة "شبكة لا مركزية" هنا تعني **شبكة تعاون منطقية داخل عملية المحرك**، وليست شبكة حواسيب أو sockets أو نظام peer-to-peer موزعاً عبر أجهزة متعددة.

- كل sub-engine يملك المجال الذي يختص به، وبياناته الداخلية وخوارزمياته.
- لا يوجد sub-engine واحد يجب أن ينفذ جميع الحسابات بالتتابع بنفسه.
- يوزع Audio Runtime/Task Scheduler المهام بحسب نوعها واعتمادياتها وأولويتها وموعد حاجتها.
- يمكن تنفيذ المهام المستقلة بالتوازي على workers مختلفة عندما تسمح الاعتماديات والميزانية.
- لا تكتب الوحدات مباشرة في الحالة الداخلية لوحدات أخرى؛ تنشر طلبات/نتائج/أحداثاً typed عبر العقود المشتركة.
- ينسق Runtime الرئيسي ترتيب الاعتماديات، ودمج النتائج، والتحقق من revisions، وتوجيه المخرجات إلى المستهلك المناسب.

إذن التنفيذ الفرعي مستقل في ملكيته وعمله، لكنه ليس منفصلاً عن بقية النظام ولا يقرر منفرداً تغيير حالة العالم. لدينا تنسيق مركزي خفيف وعقود مشتركة، مع توزيع حسابي للمهام.

#### 8.5.1 Task classes and scheduling

كل مهمة تعلن:
- module/capability ID.
- input handles/snapshot revisions.
- request/event ID.
- dependencies and required predecessor results.
- priority/deadline class.
- work mode: event-driven, query-driven, bounded continuous, or offline bake.
- memory/CPU budget or maximum work estimate.
- cancellation/obsolescence policy.
- output/result contract.

يمكن فصل الأولويات إلى:
1. **Audio deadline-critical:** عمل قصير ومحدود مرتبط بإخراج عينات الصوت؛ لا ينتظر worker بطيئاً ولا ينفذ parsing أو تخصيصاً غير محدوداً.
2. **World simulation/perception:** حسابات أحداث العالم ووصول المثيرات إلى المستقبلات وفق tick/deadline المحاكاة.
3. **Interactive control/query:** استعلامات تحتاج نتيجة ضمن إطار زمني معروف.
4. **Background/streaming/baking:** تحميل وتحضير أو حسابات لا تتطلب نتيجة فورية.

لا يجوز أن يحتكر background bake العمال على حساب أعمال real-time أو gameplay. يحدد scheduler حدوداً للتوازي والذاكرة والطوابير، وسياسة back-pressure، وإسقاط/دمج الأعمال القديمة فقط عندما يكون ذلك آمناً.

#### 8.5.2 Input snapshots and result messages

تستلم المهمة inputs immutable أو handles ذات عمر مضمون؛ وتعيد نتيجة لا تعدل المصدر مباشرة. تحتوي نتيجة الوحدة عند الحاجة على:
- task/request ID وevent sequence.
- module ID/version.
- world/region/material/source revision الذي حُسبت منه.
- simulation timestamp أو valid-time range.
- output handle أو compact result payload.
- status: success, partial, stale, cancelled, failed.
- quality/confidence/LOD metadata.
- diagnostics أو fallback reason.

يتحقق Runtime من صلاحية النتيجة قبل اعتمادها. إذا تغيرت هندسة المنطقة أو المادة بعد بدء المهمة، لا تُطبّق نتيجة محسوبة على revision قديم؛ تُهمل أو تستخدم فقط إذا أثبت contract أنها ما زالت صالحة.

لا تنقل كتل PCM أو نسخاً كبيرة من بيانات العالم بين الوحدات بلا داعٍ؛ استخدم handles وshared immutable data وresult buffers محدودة الملكية والعمر. ولا تسمح بمؤشرات raw غير مضمونة العمر بين workers.

#### 8.5.3 Determinism and dependency graph

- dependency graph للمهام والوحدات acyclic.
- ترتيب اعتماد النتائج معلن، ولا يعتمد على أي worker ينتهي أولاً بصورة عشوائية إذا كان الترتيب يؤثر على النتيجة.
- تستخدم الأحداث timestamps/sequence IDs وساعة محاكاة موحدة.
- تستخدم seeds ثابتة للاختبارات وإعادة التشغيل عند الحاجة.
- يمكن تنفيذ المهام المستقلة بالتوازي ثم جمع نتائجها في commit points محددة.
- يجب أن تنتج جدولة مختلفة للمهام نتيجة مكافئة ضمن سماحية الاختبار، أو نتيجة حتمية عندما يطلب النظام deterministic mode.
- تدار الإلغاء والنتائج القديمة وازدواج الطلبات بأسلوب idempotent.

---

### 8.6 Map acoustic preparation and precomputed spatial data

يجب التمييز بين **بناء محتوى الخريطة** و**تحميلها في جلسة اللعب**:

**A. Content cooking / offline map build**
- يقرأ Offline Baker هندسة الخريطة والمواد والفراغات والبوابات وخصائص الوسط.
- يحلل الهندسة الثابتة ويحسب النتائج المناسبة مسبقاً: connected acoustic spaces، portal summaries، material response references، probes/adaptive samples، path/transfer summaries أو غيرها مما تثبته النماذج.
- يصدر حزمة acoustic bake مرتبطة بـ world/map ID وgeometry hash/revision وmaterial database version وbaker/model/schema versions.
- يتحقق من صلاحية العينات والفهارس وعدم عبورها جدراناً أو فضاءات غير متصلة.

**B. Runtime map loading**
- يتحقق loader من hashes والإصدارات والتبعيات.
- يحمّل global manifests والفهارس الصغيرة.
- يحل region/material/source references إلى handles/indices.
- يجهز فقط بيانات المنطقة التي تدخل streaming scope.
- لا يعيد حل كل خصائص الخريطة من الصفر إذا كانت bake صالحة؛ يستهلك البيانات المحسوبة سابقاً.
- إن كانت الخريطة مولدة أو معدلة وقت التشغيل ولا توجد bake صالحة، ينفذ preparation موضعياً أو تدريجياً خارج Audio Callback.

**C. Runtime queries**
- تستخدم الاستعلامات الفهارس والـ region handles والـ probe/portal/material data المجهزة.
- لا تبحث عن اسم خريطة أو تعيد تحليل الملفات أو تمسح كل نقاط العالم في كل frame.
- يمكن استدعاء خوارزمية أدق عند الحاجة، لكن فقط في النطاق المطلوب ووفق budget، مع fallback أو نتيجة تقريبية عند تعذر الانتظار.

#### 8.6.1 Do not assume one dense data record for every world point

لا نفترض أن كل نقطة ثلاثية الأبعاد يجب أن تملك كائناً أو سجل بيانات كاملاً؛ ذلك قد يهدر الذاكرة. نختار representation وفق بنية العالم:
- data لكل region/acoustic space عندما تكون الخصائص متجانسة نسبياً.
- material IDs وboundary metadata على الأسطح.
- sparse/adaptive acoustic probes حيث تتغير الهندسة أو الاستجابة.
- portal/connection graph للممرات والفتحات.
- multi-resolution summaries للمناطق البعيدة.
- local cache للبيانات الديناميكية أو الاستعلامات المتكررة.

قد نستخدم grid أو voxels أو probes أو خليطاً منها، لكن لا نعتمد layout نهائياً قبل benchmark لمحتوى حقيقي. الهدف هو تمثيل الأماكن التي تتغير فيها الاستجابة بدقة مناسبة، لا حشو كل الفراغات ببيانات متكررة.

#### 8.6.2 Memory is bounded, not zero

القراءة المسبقة تقلل الحسابات المتكررة، لكنها لا تجعل استهلاك الذاكرة صفراً. يجب أن نقيس:
- حجم ملف الـ bake على القرص.
- الذاكرة الثابتة للـ manifests والـ indices.
- حجم region chunks المحمّلة.
- peak memory أثناء الانتقال/streaming.
- حجم caches والـ working sets.
- تكلفة ضغط/فك ضغط البيانات.

تستخدم الاستراتيجية المناسبة مزيجاً من compact packed data، ومشاركة profiles، وregion streaming، وbounded caches، وتحرير بيانات المناطق الخارجة من النطاق. يمكن أن تبقى ملخصات خفيفة للمناطق النائمة، بينما تفرغ التفاصيل الكبيرة.

#### 8.6.3 Static bake versus dynamic world changes

ما يمكن حسابه مسبقاً:
- هندسة الخريطة الثابتة.
- المواد وخصائص الأسطح الثابتة.
- الفراغات والبوابات الثابتة.
- جداول استجابة المواد/الانتقال التي لا تعتمد على حالة متغيرة.

ما لا يجوز اعتباره ثابتاً إذا كان العالم يغيره:
- حفر الأنفاق وانهيار الجدران.
- تحرك الأبواب أو الحواجز.
- تدفق الماء والرياح والحمم وحالتها الزمنية.
- حركة الأسلحة والمقذوفات والمخلوقات.
- الأحداث الصوتية الجديدة وحالة المصدر.

عند تغير عنصر، يرسل World Engine delta/revision، ويُحدّث النظام cache/bake dependencies المتأثرة محلياً فقط. لا نعيد حساب كل الخريطة لمجرد تغير خلية أو سطح واحد.

---

### 8.7 World event, propagation, receiver detection and player output are separate

هذه أربع مراحل/نتائج مختلفة يجب ألا ندمجها في متغير واحد مثل `is_audible`:

1. **World Event Occurrence:** حدث فعلي وقع في العالم، مثل طلقة أو انهيار أو نداء. يحدث بغض النظر عن وجود اللاعب أو قرب الكاميرا.
2. **Acoustic/Vibration Propagation:** الإشارة أو المثير ينتقل عبر الوسط والمواد والفراغات بمرور الزمن، وقد يصل إلى عدة مناطق. هذا لا يتطلب إنشاء PCM للاعب.
3. **Receiver-specific Arrival and Detection:** عند وصول الإشارة إلى player/creature/sensor، تحسب خصائصها عند ذلك المستقبل ثم تقارن بسمع/حساسية/ضوضاء/اتجاه/مدة كل مستقبل. الوصول الفيزيائي لا يساوي بالضرورة الكشف أو التعرف.
4. **Player Rendering and Output:** إذا كان الحدث ضمن الإشارة الواصلة إلى اللاعب، ينتج مسار العرض الصوتي PCM المناسب بمستواه وطيفه واتجاهه. ثم تؤثر إعدادات إخراج اللاعب وMaster/Mute في ما يخرج إلى الجهاز، لا في وقوع الحدث أو إدراك المخلوقات.

قد يقع حدث بعيد، ويتلقى مخلوق قريب من مصدره stimulus قوياً، بينما يصل إلى اللاعب جزء ضعيف جداً من طاقته على هيئة صوت بعيد خافت. وقد لا يسمعه اللاعب إطلاقاً بينما تستجيب له مخلوقات أخرى. وقد يسمعه اللاعب ولا يكتشفه مخلوق بسبب الحجب أو الحساسية أو الانتباه.

لا تنشئ waveform مفصلة لكل حدث في كل أنحاء العالم. يكفي world-event/stimulus record وpropagation representation مناسبة للمحاكاة والإدراك. لا تُولّد PCM أو طبقات DSP التفصيلية إلا للمستمع/المخرج الذي يحتاجها.

#### 8.7.1 Player presence is not an event gate

- عدم وجود اللاعب في region لا يوقف المصادر أو الأحداث أو انتقال الإشارات.
- culling الرسومي والكاميرا لا يلغيان الحدث.
- player mute أو output device state لا يؤثر في العالم أو AI.
- مصادر ومخلوقات يمكن أن تتفاعل فيما بينها في مناطق بعيدة.
- يمكن للمحاكاة الإقليمية أن تلخص propagation/ambient stimulus وتحافظ على الأحداث المهمة دون تشغيل rendering تفصيلي لكل منطقة.

تفاصيل World ECS/event representation وAI perception وsimulation LOD موجودة في الوثيقة 08. وتمتد هذه العقود إلى الأحداث الثانوية ذات parent/causal-chain identity، وإلى نتائج استقبال مستقلة لكل لاعب في تعدد اللاعبين؛ راجع الوثيقة 16.

### 8.8 Causal event and multi-receiver data flow

تُحفظ هوية World Event مرة واحدة، ويمكن أن ينتج عنها عدة propagation summaries وreceiver results. إذا أدى اضطراب إلى انتقال حالة جسم في World Physics، يصدر النظام المالك حدثاً ثانوياً جديداً مرتبطاً بالحدث السابق، وليس مجرد طبقة صوت إضافية للحدث نفسه.

عند تعدد اللاعبين:
- تبقى هوية الحدث وحالة العالم والنتائج الفيزيائية مشتركة وتحت سلطة World/Network Authority.
- يستعلم كل لاعب عن نتيجة الوصول عند موضعه ويطبق Receiver Profile الخاص به.
- يمكن إعادة استخدام بيانات الخريطة والانتشار المشترك؛ لا تُنشأ محاكاة عالم كاملة لكل لاعب.
- يظل إخراج PCM والـ mixer وجهاز الصوت محلياً ولا يغير حالة العالم.

تستخدم أجهزة القياس manifests والـ bake والبيانات الديناميكية نفسها، لكنها تعمل كمستقبلات ذات نطاق وحساسية وضوضاء واتجاهية ومعايرة محددة. لا تتحول الخريطة المخبوزة إلى قياس حي، ولا تتجاوز الجهاز حدود التقاطه. وتفصل الوثيقة 16 هذه العقود عن بروتوكول الشبكة وحالة World Physics.



---

## 8.8 Heterogeneous propagation fields and shared sensor queries

لا يكفي أن يخزن prepared map هوية المادة والفراغ والبوابة فقط؛ يمكن أن يحمل أيضاً ملخصات انتقال مرتبطة بنوع الوسط والقناة الفيزيائية. تختلف سرعة الوصول عن فقد الطاقة وعن الترشيح الطيفي وعن استجابة المستقبل، لذلك لا تختزل هذه القيم في معامل volume عام.

يمكن أن تتضمن الحقول الثابتة المخبوزة effective propagation-speed models أو wave-mode metadata حيث تدعمها المادة، وfrequency-dependent attenuation/absorption summaries، واستجابات حدود المواد والوسط، وprobes أو region/portal summaries. أما الحرارة والرياح والتدفق وتبدل حالة الماء والانهيارات والتشققات وغيرها من المتغيرات الحية فتصل كـ overlays/deltas ذات revisions.

لا نفترض أن سرعة الصوت في الهواء العادي تتغير كثيراً بين الترددات. قد يكون التوهين معتمداً على التردد بدرجة ملحوظة، بينما لا تستخدم frequency-dependent propagation velocity إلا في وسط/نموذج مشتت يبررها. تأخر الوصول لا يعني ارتفاع الصوت أو وضوحه. ويجب أن تبقى الموجات الأرضية/البنيوية قنوات منفصلة عن PCM الهوائي.

تستهلك أجهزة القياس واجهة propagation query المشتركة نفسها، لكن كل جهاز يقرأ القناة الفيزيائية التي صمم لها: مقياس زلازل مثلاً يستقبل ground-borne wave/motion estimates، لا صوت السماعات. وتحدد معايرته وحساسيته ونطاقه وضوضاؤه وعدم يقينه القراءة النهائية. الخريطة prior مكاني وليست قياساً حياً أو معرفة شاملة.

التفاصيل والعقود والاختبارات المقترحة في الوثيقة 17 — Heterogeneous Propagation Fields and Acoustic Sensor Queries.

---

## 8.9 Shared world state for hazard inference and creature sensing

تستخدم قدرات Early Warning وBiological Sensing مراجع وحالات العالم الموجودة بدلاً من إنشاء نسخ فيزيائية داخل كل sensor أو sub-engine. يصف World/Environment/Hazard manifest القيم التي يوفرها العالم، مثل الماء والطقس والثلج والنشاط الجيولوجي والحركة عندما تكون محاكاة فعلاً. وتعلن modules أنواع البيانات والقنوات التي تعتمد عليها.

تظل observation/baseline/confidence/warning state بيانات مشتقة خاصة بالمستقبل أو منظومة الاستدلال، ولا تصبح نسخة ثانية من الحقيقة الفيزيائية. كما تستهلك المخلوقات نفس acoustic/vibration fields، مع Receiver Profiles مختلفة.

يمكن للـ capability manifests توجيه وحدات hazard/sensor/biological perception حسب محتوى المنطقة. لا يعني وجود قدرة في build أنها تعمل في كل منطقة؛ وتظل scoped applicability وdemand-driven invocation منفصلتين. التفاصيل في الوثيقة 18.

---

## 9. Architecture baseline before implementation

نقترح عدم بدء تنفيذ المحرك الإنتاجي قبل اجتياز بوابة مراجعة معمارية. لا تعني البوابة تجميد كل فكرة مستقبلية؛ بل تثبيت العقود والقرارات التي سيعتمد عليها باقي الكود.

### 9.1 Freeze the stable contracts

يجب أن تكون العناصر التالية واضحة ومراجعة:
1. مسؤوليات Core وحدوده وما لا يملكه.
2. خريطة sub-engines والوحدات ومَن يملك كل نوع بيانات.
3. اتجاهات الاعتماديات وعقود الواجهات والـ handles.
4. schemas للـ World/Region/Material/Source/Receiver/Build manifests.
5. required/optional/present capabilities وfallback semantics.
6. مراحل Build/Runtime/scope/invocation وexecution domains.
7. data loading, streaming, caching and invalidation lifecycle.
8. threading/real-time/ownership/error rules.
9. platform/build matrix and resource budgets.
10. verification matrix and acceptance thresholds to be measured.

### 9.2 What must remain extensible

لا نجمّد قبل التجارب:
- المعادلات/المعاملات الدقيقة للنماذج الفيزيائية.
- عدد النطاقات الترددية وحدودها النهائية إذا لم تُختبر.
- تفاصيل بيانات material response المتقدمة التي تعتمد على بحث/قياس.
- خوارزمية الانتشار النهائية لكل وسط.
- C ABI أو جميع public structs قبل اختيار معيار C/compiler/build.
- التحسينات الدقيقة في SoA/AoSoA قبل profiling.

تكون هذه عناصر versioned وقابلة للتمديد عبر model IDs وschema migrations وdecision log، لا سبباً لإعادة كتابة النواة. يمكن تغيير تنفيذ داخلي مع الحفاظ على العقد، وإذا تغير العقد فعلاً نرفع interface/schema version ونوفر migration/fallback.

### 9.3 Architecture review gate

لا يبدأ implementation للميزة الإنتاجية حتى:
- تكون مسؤولية الوحدة وحدودها واعتمادياتها معروفة.
- يوجد schema/API draft ومثال بيانات صحيح/خاطئ.
- توجد حالات failure/fallback.
- توجد اختبارات قبول وخطة قياس.
- لا توجد dependency cycles أو ملكية موارد غامضة.
- تكون تكلفة الذاكرة والـ CPU المستهدفة محددة أو هناك benchmark task يحددها.
- تكون وثائق المبدأ والقرار والحالة وخارطة الطريق محدثة.

يمكن بناء prototype استكشافي محدود لاختبار فرضية، لكن لا يتحول إلى أساس معماري قبل review.

---

## 10. Verification matrix

1. World manifest صالح يُحل إلى capability set متوقع.
2. required capability غير موجودة في build تمنع تحميل المحتوى مع خطأ واضح.
3. optional capability غير موجودة تستخدم fallback مصرحاً به.
4. أرض خالية من المحيط لا تتطلب ocean module ولا تسحب اعتمادياته.
5. وجود نهر لا يعني تفعيل كل ocean/tide/wave capabilities.
6. مادة مسامية متقدمة في منطقة واحدة لا تفعّل solver على بقية الخريطة.
7. لا يوجد parsing أو string lookup أو dependency resolution في Audio Callback.
8. لا يحدث full-world scan في كل frame لاكتشاف المميزات المطلوبة.
9. تحميل/تفريغ منطقة لا يكرر البيانات العامة أو يترك handles منتهية.
10. تغيير هندسي محلي يبطل caches/bakes التابعة فقط، وفق geometry/material revisions.
11. وحدة لا تستقبل invocation عند عدم وجود event/query إلا إذا أعلنت continuous work.
12. يمكن بناء واختبار sub-engine بشكل مستقل عبر mock Core interfaces.
13. لا توجد dependency cycles بين sub-engines.
14. تغيير implementation داخلي يحافظ على interface contract والنتائج المرجعية.
15. تقاس binary size, static data, peak memory, allocation count, CPU, worst-case query latency and callback deadlines.
16. اختبارات build matrix تغطي minimal/standard/extended/research target configurations.
17. content schema migration تختبر profile قديم وجديد وحالات المراجع المفقودة.
18. تظل النتيجة الصوتية/AI مستقلة عن player mute وrender visibility كما تتطلب معمارية العالم.
19. يمكن تشغيل sub-engine tasks بالتوازي عندما تكون مستقلة، وتُراجع النتائج عبر IDs/revisions قبل اعتمادها.
20. لا تستطيع نتيجة worker متأخرة من geometry revision قديم تغيير الحالة الحالية للعالم.
21. لا تفقد الأحداث التي تقع في منطقة لا يوجد فيها اللاعب أو لا تنتج PCM للمشغل.
22. يمكن للاعب استقبال صوت بعيد ضعيف بينما تتلقى مخلوقات أخرى Stimuli أقوى بحسب موقعها وسمعها.
23. يقارن static map bake with runtime-loaded prepared data against direct reference queries for correctness.
24. يثبت profiler أن العمل لا يمسح كل نقطة في العالم أو ينفذ solver متقدماً بلا طلب.

---

## 11. Open decisions

- ما صيغة World/Region/Material Capability Manifest النهائية؟
- هل نولد content inventory أثناء asset cooking، أم build configure، أم المرحلتين معاً؟
- ما granularity الأنسب للمناطق والـ acoustic spaces دون كثرة partitions؟
- ما representation الأنسب للـ capability sets والregistry بعد قياس عدد modules/regions؟
- هل تكون بعض sub-engines libraries مستقلة أم targets داخلية ضمن build واحد؟
- ما حدود Audio Core الدنيا التي تمنع تكرار الخدمات المشتركة؟
- ما lifecycle/API المناسب للوحدات التي تعمل على أحداث أو استعلامات أو تحديث مستمر؟
- ما السياسة عند تعديل مادة أو هندسة أثناء التشغيل بالنسبة إلى baked data؟
- ما البيانات التي يجب أن تبقى resident وما الذي يمكن streaming له؟
- ما format/schema migration strategy عند تطور ملفات المحتوى؟

كل قرار يُحسم بدليل أو prototype أو اختبار، ويسجل في Project Status and Engineering Log.

---

**End of CRE-AUDIO-016 — Version 0.6.0**
