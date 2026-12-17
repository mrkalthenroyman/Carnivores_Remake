# Acoustic World Preprocessing, Baking and Runtime Data Pipeline

**Document ID:** CRE-AUDIO-008  
**Version:** 0.1.0  
**Status:** Proposed architecture / Draft  
**Last updated:** 2026-12-17  
**Parent:** Audio Engine — Technical Design Specification

> هذه الوثيقة تحول فكرة تحليل الخريطة مسبقاً إلى خط أنابيب عملي. التصميم المقترح هجين: حساب مسبق للهندسة الثابتة، فحص وتحميل للبيانات عند تحميل الخريطة، وتحديث موضعي محدود أثناء اللعب عندما تتغير الهندسة أو تتحرك المصادر والمستمعون.

---

## 1. Executive summary

يقترح المشروع أن يمتلك كل مستوى بيانات صوتية مشتقة من هندسته، بدلاً من إعادة تحليل كل المثلثات والمواد والفراغات في كل مرة يتحرك فيها اللاعب أو يصدر فيها صوت.

لكن لا يُنصح بإجراء كل عمليات التحليل والمحاكاة المكلفة أثناء تحميل الخريطة نفسها. الأفضل أن تكون العملية:

1. **Authoring / Build-time Bake:** تحليل هندسة الخريطة الثابتة وإنتاج بيانات صوتية مسبقة في أداة البناء أو محرر الخرائط.
2. **Map-load Validation:** تحميل ملف البيانات المخبوزة والتحقق من تطابقه مع إصدار الخريطة وإعدادات المحاكاة.
3. **Runtime Spatial Lookup:** تحديث مواقع المستمعين والمصادر واختيار البيانات القريبة والاستيفاء بينها، مع الاستعلامات المحدودة التي تتطلب حركة أو دقة أعلى.
4. **Local Dynamic Update:** إعادة حساب المناطق المتأثرة فقط عند الحفر أو البناء أو تحريك أجسام ديناميكية مؤثرة.

إذا لم تتوفر بيانات baked أو لم تطابق نسخة الخريطة، يمكن توليد تمثيل مؤقت منخفض الدقة أثناء شاشة التحميل أو في مهام خلفية، ثم تحديثه تدريجياً.

---

## 2. Why precomputation helps

الحسابات الصوتية المرتبطة بالهندسة الثابتة، مثل الانعكاسات والارتداد وبعض خصائص الفراغات، قد تكون مكلفة إذا أعيد تنفيذها لكل مصدر/مستمع ولكل تحديث.

يمكن نقل جزء كبير من هذه الكلفة إلى مرحلة ما قبل اللعب:
- تحليل الهندسة الثابتة مرة لكل revision.
- اشتقاق الفراغات والفتحات والمواد.
- توليد نقاط/عينات صوتية موزعة داخل المناطق.
- حساب أو تقدير خصائص البيئة والارتداد عند تلك النقاط.
- حفظ النتائج لاستخدامها في التشغيل.

هذا يقلل العمل المتكرر أثناء اللعب، لكنه لا يجعل المحرك بلا تكلفة. تظل هناك حاجة إلى:
- تحديد مواضع اللاعبين والمخلوقات والمصادر.
- إيجاد probes والخلايا المناسبة.
- الاستيفاء بين النتائج.
- حساب الحركة والتأثيرات الديناميكية.
- تحديث نتائج cache عند تغير العالم.
- fallback عندما لا تكون بيانات bake كافية أو صالحة.

---

## 3. Three data layers

### 3.1 Static Acoustic Data

تُشتق من هندسة لا تتغير عادة أثناء اللعب:
- معرفات المواد وخصائصها الصوتية.
- بنية الفراغات والمناطق الثابتة.
- اتصال Acoustic Spaces.
- مواقع وأبعاد Portals.
- حدود الخلايا أو المناطق الصوتية.
- بيانات أولية لمسارات الانتشار.
- استجابات الانعكاس/الارتداد المحسوبة أو المقدرة.
- مراجع الموارد الصوتية والملفات التعريفية.

هذه البيانات لا تشمل نتائج كل مصدر متحرك محتمل إلى كل مستمع محتمل.

### 3.2 Spatial Acoustic Data

مجموعة بيانات مكانية تساعد المحرك على الاستعلام بسرعة عن البيئة المحلية:
- Acoustic Probes.
- Acoustic Cells / Regions.
- Portal Graph.
- Material summaries.
- Room/space response summaries.
- Local visibility/occlusion acceleration data.
- Quality tier and confidence metadata.

يمكن توليد النقاط على شبكة، أو وفق حجم الفراغ، أو بكثافة تكيفية. لا يُشترط توزيع منتظم. ينبغي تكثيف العينات قرب:
- المداخل والبوابات.
- المنعطفات والتقاطعات.
- تغيرات عرض/ارتفاع الممر.
- الانتقال بين الخارج والداخل.
- اختلافات المواد الكبيرة.
- المناطق التي تتغير فيها الاستجابة بسرعة.

يمكن تقليل كثافتها في الساحات المفتوحة أو المناطق المتجانسة.

### 3.3 Dynamic Acoustic Data

لا تُخبز باعتبارها خصائص ثابتة:
- مواقع اللاعب والمخلوقات والمصادر.
- السرعات والاتجاهات.
- حالة الباب المتحرك.
- الأجسام الديناميكية.
- المقذوفات والانفجارات والأحداث.
- تغييرات الحفر والبناء والتدمير.
- تغييرات الطقس أو الوسط إذا كانت ديناميكية.

تُحدث البيانات اللازمة لهذه العناصر خلال اللعب وفق ميزانية محددة، مع الاستفادة من النتائج الثابتة.

---

## 4. Acoustic flags and region descriptors

قد يحمل كل Acoustic Region flags أو bitfields تصف قدرات وخصائص متاحة، لكنها ليست بديلاً عن البيانات الفعلية.

أمثلة على flags مفاهيمية:
- HAS_STATIC_BAKE.
- HAS_ACOUSTIC_PROBES.
- CONNECTED_TO_OPEN_AIR.
- HAS_PORTALS.
- HAS_MATERIAL_VARIATION.
- NEEDS_RUNTIME_OCCLUSION.
- DYNAMIC_GEOMETRY_PRESENT.
- BAKE_STALE_OR_INVALID.
- LOW_CONFIDENCE_DATA.

يجب ألا تكون flags أسماء حالات مثل IS_CAVE أو IS_MINE التي تفرض سلوكاً ثابتاً. يمكن أن توجد labels تحريرية اختيارية، لكن النموذج الصوتي يستند إلى الهندسة والمواد والفراغات والقياسات.

لكل region descriptor قد نحتاج إلى:
- region ID.
- bounds / spatial extent.
- associated acoustic-space ID.
- geometry revision.
- material summary or references.
- probe range/reference.
- portal references.
- supported quality tiers.
- bake status and validation hash.

### 4.1 Do not flag every coordinate or voxel

لا نوصي بإسناد مجموعة أعلام ونتائج صوتية كاملة إلى كل vertex أو voxel أو إحداثية في الخريطة. هذا قد يضاعف الذاكرة، ويجعل البيانات الصوتية مرتبطة بدقة تمثيل العالم البصري حتى عندما لا تكون هذه الدقة مطلوبة صوتياً.

بدلاً من ذلك:
- أنشئ Acoustic Regions / Spaces بحسب الفراغات المتصلة والاختلافات الصوتية المهمة، وليس بالضرورة بحسب كل terrain/render chunk.
- احتفظ بمراجع المواد والحدود والتغييرات بدلاً من تكرار كل الخصائص في كل خلية.
- استخدم spatial acceleration structures لتسريع الاستعلامات.
- أنشئ probes داخل الفراغات الصالحة فقط.
- زد كثافة probes قرب المداخل والمنعطفات وتغيرات المقاطع والمواد.
- قلل كثافتها في المناطق المفتوحة والمتجانسة.
- يمكن استخدام Acoustic Cells صغيرة للاستعلام والتخزين المؤقت، لكنها لا يجب أن تُعامل تلقائياً كغرف أو فضاءات مستقلة.

يجب أن يحافظ التقسيم على الاتصال الصوتي. لا يجوز اعتبار خليتين متجاورتين هندسياً متصلتين صوتياً إذا كان بينهما جدار صلب.

---

## 5. Acoustic baking pipeline

### Stage A — World export

يقوم World Engine أو Map Builder بتوفير نسخة هندسية ثابتة/مهيأة مع:
- world units and coordinate system.
- static geometry.
- material IDs.
- medium regions.
- geometry revision/hash.
- optional dynamic objects separated from static geometry.

### Stage B — Geometry preprocessing

تُنفذ خارج Audio Callback:
- تبسيط هندسي ملائم للاستعلام الصوتي.
- إزالة التفاصيل التي لا تؤثر صوتياً ضمن مقياس المحاكاة.
- بناء acceleration structures.
- تحديد الفراغات المتصلة عند توفر تمثيل الكتلة الصلبة.
- إنشاء Acoustic Spaces and Portals أو إعداد البيانات اللازمة لاشتقاقها.
- تصنيف الأسطح والمواد.
- إنشاء مناطق صوتية أولية.

يجب عدم افتراض أن كل عنصر مرئي له أثر صوتي مهم. يمكن استخدام LOD صوتي للهندسة بشرط الحفاظ على العوائق والفتحات ذات الأثر.

### Stage C — Probe and region generation

تُولد probes في الفراغات والمناطق المناسبة. لكل probe يمكن حساب/تخزين:
- space/region ID.
- position and local orientation if needed.
- local reverberation summary.
- early reflection descriptors or reduced response.
- nearby portal/path metadata.
- quality tier.
- confidence / validity range.

يجب أن تُمثل النقاط المناطق التي يمكن للمستمع الوقوف فيها فعلياً، لا أن توضع عشوائياً داخل الكتلة الصلبة.

### Stage D — Acoustic solve / bake

بحسب مستوى الجودة:
- حساب خصائص الارتداد والانعكاس المسبق.
- حساب/تقدير مسارات بين الفراغات الثابتة.
- حساب جداول مواد واستجابة ترددية.
- إنتاج بيانات تسريع للحجب والاستعلام.
- ضغط البيانات وتخزينها.

لا يُشترط حساب كل مصدر إلى كل مستمع؛ فهذا قد يتسبب في انفجار عدد التركيبات وحجم التخزين.

### Stage E — Package and validation metadata

يُنتج ملف بيانات صوتية مشتق من الخريطة يحتوي على:
- map identity.
- geometry revision/hash.
- baker version.
- schema version.
- acoustic model/config version.
- coordinate/unit conventions.
- probe/region/portal tables.
- compressed acoustic response data.
- dependency hashes and validation summary.

يجب أن يكون الملف قابلاً لإعادة الإنتاج قدر الإمكان، وأن يرفض المحرك البيانات غير المتوافقة.

---

## 6. Map-load procedure

عند تحميل خريطة:

1. تحميل بيانات الخريطة والهندسة الأساسية حسب نظام العالم.
2. العثور على ملف acoustic bake المقابل.
3. التحقق من map hash وgeometry revision وschema version وbaker/model version.
4. التحقق من حدود البيانات والمعرفات والروابط وعدم وجود قيم غير صالحة.
5. تحميل أو memory-map البيانات اللازمة بحسب المنصة.
6. بناء فهارس runtime للكشف عن region/probe القريب.
7. ربط الخريطة بواجهة الصوت.
8. تشغيل المناطق المتاحة، مع fallback واضح للمناطق غير المخبوزة.

لا ينبغي إعادة حل جميع الانعكاسات والهندسة أثناء Map Load إذا كانت بياناتها المخبوزة صالحة.

### Missing or stale bake

إذا كانت البيانات غير موجودة أو قديمة:
- لا يفترض المحرك أن كل العالم مفتوح.
- يستمر الصوت الأساسي.
- يبني تمثيلاً مؤقتاً منخفض الدقة إن سمحت الميزانية.
- يمكن تشغيل bake أو تحديثه في background/editor tool.
- تُعلّم النتيجة بأنها provisional ولا تعامل كبيانات verified.
- لا تؤخر هذه العملية Audio Callback ولا تسبب تجميداً غير محدود للعبة.

---

## 7. Runtime query procedure

عند تحرك اللاعب أو مصدر صوتي:

1. تحديث transform/velocity للمصدر أو المستمع.
2. إيجاد Acoustic Region / Space الذي يحتوي الموقع.
3. اختيار probes ذات الصلة.
4. استيفاء النتائج المحلية عندما يكون الاستيفاء صالحاً هندسياً.
5. استكشاف portal graph لمسارات الصوت بين الفراغات عند الحاجة.
6. إجراء direct-path / occlusion queries محدودة للأجسام المتحركة أو الحالات غير المغطاة بالـ bake.
7. تطبيق source properties وlistener properties.
8. تمرير النتائج إلى rendering/DSP.
9. تحديث cache وفق مفاتيح وrevision واضحة.

يجب أن لا يقتصر lookup على أقرب probe واحد دائماً. قد تتطلب النتيجة عدة probes ووزناً يعتمد على المسافة والحيز والحدود. لا يجوز الاستيفاء عبر جدار أو بين فراغين غير متصلين كما لو كان المجال مستمراً.

### Important: moving sources

لا يمكن معرفة كل المسارات الممكنة بين عدد غير محدود من المواضع المتحركة مسبقاً. لذلك:
- تُخزن خصائص المكان الثابتة.
- تُحدث مواضع المصادر والمستمعين.
- تستخدم probes وportal paths لتقدير التأثير المكاني.
- تُحسب أو تُحدّث الاستعلامات المتغيرة فقط.
- يمكن استخدام caching لزوج Source/Listener أو cell pair مع expiry/revision إذا كان مفيداً.

---

## 8. Cache design

يمكن إنشاء عدة caches مستقلة:
- Probe response cache.
- Region/space lookup cache.
- Portal route cache.
- Source-listener propagation cache.
- Dynamic-object occlusion cache.
- Material response lookup tables.

كل عنصر cache يجب أن يحدد:
- key.
- geometry revision.
- source/listener cell IDs if applicable.
- model/config version.
- timestamp or validity policy.
- quality/confidence.
- invalidation dependencies.

يجب عدم استخدام نتيجة من revision قديم بعد تغيير هندسي يؤثر عليها.

---

## 9. Dynamic excavation and local rebaking

عند الحفر أو إضافة/إزالة جسم:
1. يرسل World Engine dirty bounds وgeometry revision جديد.
2. يحدد Audio Engine المناطق والـ probes والـ portals وcaches التي تتقاطع معها أو تعتمد عليها.
3. يستمر باستخدام نتائج قديمة مؤقتاً فقط إذا كانت سياسة الانتقال تسمح بذلك ووسمتها بأنها stale.
4. يعيد بناء البيانات المتأثرة محلياً خارج Audio Callback.
5. يحدث اتصال الفراغات إذا فتحت عملية الحفر ممراً جديداً أو فصلت منطقة.
6. ينشر نسخة نتائج جديدة بعد اكتمال التحقق.
7. ينتقل تدريجياً إلى النتيجة الجديدة لتجنب clicks أو jumps.

قد يؤدي ثقب جدار بين حجرتين إلى تغيير اتصال الفراغات ومسارات الانتقال، ولذلك قد يتجاوز أثر التغيير bounding region الصغير. يجب أن يسمح dependency graph بإبطال كل النتائج التي تعتمد على الرابط المتغير، لا فقط العينات داخل موضع الحفر.

### Static and dynamic geometry classes

- Static geometry: baked and cached.
- Dynamic rigid objects: bounded runtime update.
- Destructible/excavatable world: local invalidation and rebake.
- Small acoustically insignificant details: يمكن تجاهلها وفق سياسة LOD.
- Moving doors/large obstacles: تحديث مباشر للحجب/الانتقال وربما الاستجابة المحلية.

---

## 10. Performance and memory trade-offs

Precomputation ينقل جزءاً من الكلفة من runtime إلى bake/storage. لا يلغيها.

يجب قياس:
- bake time.
- map-load validation/load time.
- package size.
- RAM and memory-mapped footprint.
- lookup/interpolation cost.
- geometry-query count.
- cache hit/miss.
- dynamic update cost.
- runtime CPU and audio callback budget.
- quality error against reference calculations.

### Avoid all-pairs precomputation

إذا كان لدينا N sources وM listener positions، فإن تخزين كل النتائج بين كل مصدر محتمل وكل موضع مستمع قد يكون غير عملي. الأفضل تخزين البيئة المحلية والـ probes والـ portal graph والمواد، ثم إجراء حسابات صغيرة للموقع الحالي.

### Adaptive data density

- probes كثيفة في الممرات والمنعطفات والحجرات المعقدة.
- probes أقل في الفضاءات المفتوحة والمتجانسة.
- resolution أعلى قرب الفتحات وتغير المواد.
- جودة أقل للمناطق البعيدة أو غير المهمة عند الحاجة.

---

## 11. Proposed data file organization

الأسماء والصيغة أولية؛ لا يُعتمد binary layout قبل prototype.

    MapName/
      MapGeometry/
      Audio/
        AcousticManifest
        AcousticRegions
        AcousticSpaces
        AcousticPortals
        AcousticProbes
        MaterialReferences
        AcousticResponses
        BakeMetadata

يمكن أن تتجمع هذه البيانات في ملف package واحد أو عدة ملفات chunks، حسب streaming والحجم والمنصة.

يجب دعم تحميل أجزاء عند الحاجة إذا أصبحت الخرائط ضخمة. لا يشترط تحميل جميع responses إلى RAM منذ البداية.

---

## 12. Validation scenes

يجب بناء خرائط/مشاهد معيارية:
- open field بسيط.
- غابة بتضاريس متغيرة.
- تلال تحجب خط الرؤية.
- كهف بغرفة واحدة ومدخل واحد.
- كهف متعدد الحجرات والفتحات.
- نفق مستقيم طويل.
- نفق منحني.
- منجم متعدد التفرعات.
- ممر يفتح نتيجة excavation.
- باب ديناميكي يغلق ثم يفتح.
- صخر/جدار بمادة معروفة.

لكل مشهد تقارن:
- runtime full calculation baseline.
- baked/interpolated result.
- memory and time.
- difference in response and spatialization.
- behavior after dynamic geometry change.

---

## 13. Implementation roadmap

### BP-1 — Offline map analysis prototype
توليد geometry summary وmaterial/space/portal data لمشهد بسيط.

### BP-2 — Acoustic region and probe generation
توزيع probes مع احترام الفراغات وعدم وضعها في solids.

### BP-3 — First baked responses
تخزين local reverb/response descriptors واختبار الاستيفاء.

### BP-4 — Runtime loader and validation
تحميل manifest والتحقق من hash/revisions/schema، ثم lookup سريع.

### BP-5 — Moving listener/source prototype
تحريك المستمع ومصدر صوتي بين probes، ومقارنة الناتج مع الحساب المرجعي.

### BP-6 — Dynamic invalidation
تغيير جدار/باب أو حفر فتحة وإعادة تحديث المناطق المتأثرة.

### BP-7 — Large-map streaming and optimization
اختبار الحجم والذاكرة وتحميل chunks والتدرج في الجودة.

---

## 14. Acceptance criteria

يقبل النموذج الأولي عندما:
1. لا يحتاج runtime إلى تحليل الخريطة الكاملة عند كل تحرك.
2. تتطابق بيانات bake مع hash/revision للخريطة.
3. يمكن تحديد region/space/probes الخاصة بموقع اللاعب.
4. لا يحدث استيفاء غير صالح عبر جدار أو فراغ غير متصل.
5. يمكن تحريك مصدر ومستمع مع بقاء النتائج معقولة مقارنة بالـ baseline.
6. تتحدث منطقة محلية بعد تعديل هندسي دون إعادة خبز الخريطة كلها، متى كان ذلك ممكناً.
7. لا يتم تنفيذ bake أو geometry solve الثقيل داخل Audio Callback.
8. تقاس كلفة التحميل والذاكرة والبحث والاستعلام.
9. يوجد fallback عند غياب/فساد/تقادم ملف acoustic data.
10. لا يُعلن الأداء أفضل إلا بعد القياس على مشاهد ممثلة.

---

## 15. References and implementation precedent

- Valve Steam Audio — Unreal guide: static geometry can be exported; dynamic objects are handled separately; acoustic probes support precomputed reflections/reverb. https://github.com/ValveSoftware/steam-audio/blob/master/unreal/doc/guide.rst
- Valve Steam Audio — Core guide: reflections are computationally expensive; baking stores acoustic data at probe points, analogous to lighting probes. https://github.com/ValveSoftware/steam-audio/blob/master/core/doc/guide.rst
- Steamworks — Steam Audio capabilities: scene size/shape/layout/materials are analyzed; real-time and precomputed environmental effects and dynamic geometry are supported. https://partner.steamgames.com/doc/features/steam_audio?language=english
- Valve Steam Audio — Unity guide: runtime source/listener positions can use baked probe data, with geometry and pathing considerations. https://github.com/ValveSoftware/steam-audio/blob/master/unity/doc/guide.rst

These sources establish a practical precedent for baking and probe-based runtime estimation. They do not dictate our implementation or its exact accuracy.

---

**End of CRE-AUDIO-008 — Version 0.1.0**
