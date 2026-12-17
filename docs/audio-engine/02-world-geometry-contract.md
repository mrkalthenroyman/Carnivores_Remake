# World Geometry and Acoustic Interface

**Document ID:** CRE-AUDIO-003  
**Version:** 0.1.0  
**Status:** Draft for review  
**Parent:** Audio Engine — Technical Design Specification  
**Last updated:** 2026-12-17

---

## 1. Purpose

تحديد عقد اتصال بين نظام العالم ثلاثي الأبعاد ومحرك الصوت. الغرض أن يستفيد الصوت من تضاريس العالم المصمتة، والمواد، والفراغات، والكهوف، والمناجم، والأنفاق، من دون أن يعرف تفاصيل تنفيذ نظام الخرائط أو يخزن نسخة مستقلة من العالم.

## 2. Fundamental ownership

**World Engine owns geometry. Audio Engine owns acoustic interpretation.**

يملك World Engine:
- تمثيل الكتلة الصلبة والفراغات.
- نظام الحفر والنحت والبناء والتدمير.
- الأشكال والأسطح.
- معرفات المواد.
- استعلامات الهندسة الأساسية.
- اتصال الفراغات إن وفره نظام العالم.
- إشعارات التغييرات وإصدارات الهندسة.

يملك Audio Engine:
- حساب مسارات الصوت وتوهينها.
- تفسير المواد صوتياً من تعريفاتها.
- تكوين Acoustic Spaces and Portals أو استهلاكها.
- حساب الانعكاسات والارتداد.
- التخزين المؤقت لنتائج المحاكاة.
- تحديد مستوى الدقة والميزانية.

## 3. Geometry representation neutrality

يجب ألا يعتمد Audio Engine على طريقة تخزين العالم. قد يستخدم المشروع مستقبلاً:
- Voxels.
- Signed Distance Field (SDF).
- Triangle meshes.
- Height/volume fields.
- Hybrid representations.

يمكن للـ adapter استخدام أكثر من تمثيل داخلي. المطلوب عقد استعلام مستقر وليس مشاركة بنية البيانات الداخلية.

## 4. Proposed query contract

الأسماء التالية وصفية وليست API نهائية:

### 4.1 World scale and coordinate metadata

توفير:
- unit scale إلى المتر.
- handedness.
- up axis.
- coordinate transforms.
- revision / generation ID.

### 4.2 Surface query

استعلام يعيد، حسب الحاجة:
- hit / no hit.
- hit position.
- surface normal.
- material identifier.
- distance from ray origin.
- optional thickness/path information.

### 4.3 Medium query

تحديد الوسط الذي يشغله موضع أو مسار:
- air.
- water.
- other supported medium.
- unknown / unavailable.

يجب تعريف ماذا يحدث عند تداخل أحجام أو حدود وسط مختلفة.

### 4.4 Segment / ray query

إرسال نقطة بداية ونهاية أو ray مع حدود مسافة، والحصول على معلومات العوائق والأسطح المتقاطعة. يجب تحديد:
- الحد الأعلى للتقاطعات.
- طريقة ترتيبها.
- ما إذا كانت المادة وسماكة العائق متاحة.
- سياسة الأجسام الديناميكية.
- نتيجة عند تجاوز الميزانية أو الفشل.

### 4.5 Acoustic space and portal query

يمكن للـ World Engine توفير معرف فراغ عند نقطة، وقائمة جيران/فتحات تربط الفراغات. أو يشتق Audio Geometry Adapter هذا التمثيل من بيانات العالم.

كل Portal محتمل يحتاج:
- معرف الفراغ المصدر والوجهة.
- الشكل أو الحدود الهندسية للفتحة.
- المساحة والأبعاد والاتجاه.
- revision.
- ما إذا كان متاحاً أو مغلقاً.
- خصائص مادة الباب/الحاجز إن كان قابلاً للإغلاق.

لا تُعامل فتحة مفتوحة وفتحة مغلقة كأنهما الرابط نفسه.

## 5. Dynamic geometry and excavation

### 5.1 Change notification

عند تعديل العالم، يرسل World Engine حدثاً يحتوي:
- revision الجديد.
- bounding volume للمنطقة المتغيرة.
- نوع التغيير عند توفره: excavation, fill, build, destroy, material change.
- معرفات الخلايا/الأجسام المتأثرة إن كانت متاحة.

### 5.2 Local invalidation

على Audio Engine:
1. يحدد cache entries التي تتقاطع مع منطقة التغيير أو تعتمد عليها.
2. يبطل نتائج ray/occlusion والانتشار والـ impulse response المتأثرة.
3. يطلب الاستعلامات الجديدة خارج Audio Callback.
4. يحدث portal graph أو يطلب نسخة جديدة.
5. ينشر النتائج الجديدة بأمان مع revision الصحيح.
6. يتجاهل أي نتيجة قديمة وصلت بعد نتيجة أحدث.

### 5.3 Smooth transition

يجب منع القفزات الصوتية. يمكن:
- crossfade بين إعدادات المعالجة القديمة والجديدة.
- interpolation للمعاملات الآمنة.
- الاحتفاظ بالمخرج الحالي حتى تصبح النتيجة الجديدة جاهزة.
- إعادة تهيئة عقد DSP المتأثرة تدريجياً.

تحدد الطريقة لكل نوع نتيجة.

## 6. Acoustic spaces and portals

### 6.1 What is a space?

تمثيل لمنطقة فراغية ذات خصائص هندسية وصوتية تقريبية. ليس مطلوباً أن تكون مغلقة تماماً. يمكن تمثيل الخارج كفضاء واسع أو مجال مفتوح تقريبي، وتكون المناطق الداخلية حجرات أو مقاطع فراغية.

### 6.2 What is a portal?

رابط عبور بين فضاءين. أمثلة:
- مدخل كهف.
- باب.
- فتحة بين حجرتين.
- نقطة اتصال بين فرعين من منجم.
- فتحة ضيقة بين نفقين.

الفتحة يجب أن تحتفظ بهندستها، لأن عرضها وارتفاعها واتجاهها قد يؤثر في انتقال الصوت.

### 6.3 Graph consistency

- لا توجد روابط يتيمة إلى space غير معروف.
- تحديثات graph لها revision.
- فتح/إغلاق portal يغير الاتصال لا معرفات الفراغات بالضرورة.
- يمكن أن توجد عدة طرق بين فراغين.
- يجب التعامل مع الفراغات المفتوحة/المتصلة بالخارج.
- لا يجوز استنتاج أن كل فراغ متصل يمثل غرفة مغلقة ذات ارتداد مستقل.

## 7. Acoustic material identity

World Engine يوفر Material ID هندسي فقط. Audio Engine يحل هذا المعرف إلى Audio Material Definition تحتوي معاملات مثل:
- absorption by frequency band.
- transmission loss estimate.
- scattering / roughness estimate.
- optional density/thickness metadata if supplied.
- supported model and confidence / quality level.

لا يجب وضع معاملات الصوت داخل كود الحفر نفسه. يجب أن يكون ربط معرف المادة بالخصائص الصوتية في بيانات قابلة للتحرير والتحقق.

## 8. Query budgets and asynchronous work

- يجب وضع ميزانية لعدد استعلامات الهندسة في كل إطار/نافذة زمنية.
- يمكن مشاركة نتائج الاستعلام بين المصادر المتقاربة عند ثبوت صلاحية المشاركة.
- تستخدم cache مع revision ومدة صلاحية أو سياسة invalidation واضحة.
- الاستعلامات المكلفة قد تعمل في worker threads.
- لا تنتظر Audio Callback نتيجة الاستعلام.
- تستخدم نتيجة تقريبية/آخر نتيجة صالحة عند الحاجة، مع سياسة fallback محددة.
- يجب إظهار cache hit/miss وزمن الاستعلام في Diagnostics.

## 9. Failure and fallback behavior

عند عدم توفر Geometry API:
- يستمر تشغيل الصوت الأساسي.
- يطبق spatial attenuation دون occlusion هندسي.
- تسجل حالة backend/geometry unavailable.
- لا يفترض المحرك أن العالم مفتوح أو مغلق بلا قرار موثق.

عند فشل query محدد:
- تستخدم آخر نتيجة صالحة فقط إذا كانت revision ما زالت مقبولة.
- أو تستخدم fallback محافظاً محدداً حسب نوع query.
- لا تستخدم بيانات قديمة بعد تغيير هندسي معروف دون وسمها بأنها قديمة.

## 10. Security and robustness

الاستعلامات غير الموثوقة يجب أن تتحقق من:
- القيم العددية finite وليست NaN أو infinity.
- حدود المسافة والأعداد.
- صلاحية IDs وrevision.
- عدم تجاوز buffers.
- التعامل مع فشل الذاكرة أو النتائج الجزئية.
- عدم السماح لنتيجة adapter بإفساد Audio Thread.

## 11. Initial adapter milestones

1. الاتفاق على وحدات العالم ونظام المحاور.
2. توفير line/ray query من المصدر إلى المستمع.
3. توفير material ID عند الاصطدام.
4. توفير medium query.
5. تعريف تحديثات geometry revision وdirty bounds.
6. إضافة acoustic-space/portal API عند بناء نظام الفراغات.
7. اختبار حفر فتحة وربط حجرتين.
8. اختبار كهف/نفق متعدد الأجزاء مع انتقال الصوت.

## 13. Acoustic preprocessing and bake integration

يجب أن يوفّر World Engine أو Map Builder snapshot ثابتاً للهندسة والمواد مع revision/hash معروف كي يستطيع Audio Bake Tool تحليله قبل التشغيل.

الحد الأدنى المطلوب:
- static geometry snapshot أو export محايد عن تنسيق الخريطة الداخلي.
- world units وcoordinate convention.
- material IDs.
- medium regions عند توفرها.
- geometry revision/hash.
- dynamic/destructible geometry مفصولة أو موسومة.

لا يملك Audio Engine الخريطة ولا يغيرها. أداة التحضير الصوتي تستهلك snapshot وتنتج ملفاً مشتقاً يحتوي acoustic regions/spaces/portals/probes والاستجابات المسبقة وmetadata. عند تحميل الخريطة، يتحقق المحرك من تطابق hash/revision والإصدارات.

### 13.1 Runtime contract

يجب أن يوفر World Geometry Adapter:
- region/space lookup لموضع.
- ray/segment queries محدودة للمسارات الحالية.
- تحديثات dirty bounds وrevision بعد تغييرات الهندسة.
- material/medium queries.
- إشعارات فتح/إغلاق أو تغير portal عند توفر هذا المفهوم.

يستخدم Audio Engine البيانات المخبوزة والـ probes للاستعلام السريع، لكنه يحدّث النتائج التي تتأثر بالمصادر والمستمعين المتحركين أو العناصر الديناميكية.

### 13.2 Dynamic changes

بعد excavation/building:
- يرسل العالم dirty region وrevision جديداً.
- يبطل Audio Engine النتائج التي تعتمد على الجزء المتغير، بما فيها روابط portals التي ربما تغيرت.
- يعيد تحليل الجزء المتأثر في worker/background task.
- ينشر نسخة صالحة جديدة مع انتقال صوتي سلس.
- لا ينتظر Audio Callback اكتمال العملية.

راجع الوثيقة 07 لمعمارية baking الكاملة، وتخطيط probes، وحزم البيانات، واختبارات القبول.

## 12. Acceptance scenarios

تُعد الواجهة الأولية صالحة عندما نستطيع:
- الاستعلام عن مسار مباشر بين مصدر ومستمع.
- معرفة المادة التي تعترض المسار.
- تمييز الهواء من وسط آخر في النقاط المطلوبة.
- ربط نتيجة الاستعلام بنسخة هندسة معروفة.
- إبطال نتيجة بعد تغيير محلي في العالم.
- الحصول على نتيجة جديدة دون إيقاف مسار إخراج الصوت.
- تمثيل فتحة تربط حجرتين.
- تطبيق النتيجة على صوت اللاعب وعلى AI perception مع اختلاف ملفات الاستماع.

---

**End of CRE-AUDIO-003 — Version 0.2.0**
