# Declarative Acoustic Source Profiles, Semantic Cues and Hybrid Emitters

**Document ID:** CRE-AUDIO-013  
**Version:** 0.2.0  
**Status:** Proposed architecture for review  
**Last updated:** 2026-12-17  
**Parent:** Audio Engine — Technical Design Specification  
**Related:** Documents 08, 09, 10, 11 and 13

> تصف هذه الوثيقة طريقة تعريف خصائص المصدر الصوتي ووسومه الدلالية مسبقاً، إضافة إلى مزج المصادر المسجلة والإجرائية. وهي مواصفة تصميمية؛ لا تعني وجود نظام ملفات تعريف أو محاكاة حمم منفذ حالياً.

---

## 1. Purpose

يجب ألا يضطر Audio Runtime إلى تخمين كل المعلومات المعروفة مسبقاً عن كل أصل أو ظاهرة صوتية. يمكن للمصمم أو أداة تحليل المحتوى توفير ملف توصيف مستقل يصف خصائص الانبعاث، والسلوك الزمني، ومجالات الاهتزاز، والنموذج المكاني، والوسوم الدلالية المقترحة.

يتلقى Runtime ملف التوصيف مع مرجع إلى مصدره (ملف مسجل، مولد إجرائي، كيان حي، أو مصدر هجين). وبذلك يستطيع استهلاك بيانات مُعدة والتحقق منها بدلاً من إعادة استنتاجها في كل تحديث.

لكن ملف التوصيف لا يستبدل المحاكاة:
- يصف **Emission** ما يصدره المصدر.
- يحسب **Propagation** ما يحدث للإشارة خلال البيئة.
- يحدد **Receiver Perception** ما يستطيع كل مستمع كشفه.
- يقرر **AI/Gameplay** معنى ما أدركه الكائن والسلوك الذي يتخذه.

**Pre-authored source metadata reduces runtime inference; it does not bypass world propagation or receiver-specific perception.**

---

## 2. Three separate data products

يجب إبقاء ثلاثة أنواع من البيانات مفصولة، حتى لو حُزمت معاً في ملف أو أصل واحد.

### 2.1 Acoustic Asset Analysis Profile

بيانات تستخرجها أداة تحليل الملف، مثل:
- Sample rate, channel layout, frame count and duration.
- Digital peak/RMS/loudness descriptors.
- Windowed spectral energy and temporal envelope.
- Transients, loop analysis and channel relationships.
- Asset content hash and analyzer version.

هذا الملف يصف ما يوجد في الإشارة الرقمية. لا يقرر وحده المستوى الفيزيائي الحقيقي أو المعنى البيولوجي للصوت. انظر الوثيقة 11.

### 2.2 Acoustic Source Emission Profile

بيانات يحددها المصمم أو نموذج إجرائي أو مصدر محاكاة، مثل:
- مستوى الانبعاث أو القدرة وفق نموذج ووحدة معلومة.
- توزيع الطاقة/الشدة على النطاقات الترددية.
- شكل الغلاف الزمني ومعدل التكرار والمدة.
- اتجاهية الانبعاث أو توزيعها في مساحة.
- الوسط/المجال الذي يقترن به المصدر.
- الاهتزازات المنقولة عبر الأرض أو البنية أو التلامس.
- النموذج المكاني للمصدر.
- مجال تشغيل/مدى إرشادي أو قيود authoring إن وجدت.

قد يشير إلى ملف مسجل أو تحليل صوتي أو مولد إجرائي أو عدة طبقات معاً.

### 2.3 Semantic Cue / Event Annotation

بيانات تصف دلالة حدث أو فئة صوتية محتملة، مثل:
- ambient / ordinary.
- noticeable / novel.
- alert / warning.
- distress / danger.
- possible threat / predator cue.
- attraction / social call.
- machinery / environmental hazard.

هذه **وسوم وصفية أو دلالية** وليست قرار استجابة. لا تعني أن كل مخلوق سيهرب من حدث موسوم danger، ولا تعني أن كل مخلوق سيهاجم عند سماع warning. يفسر AI الوسم بناء على النوع والفرد والخبرة والحالة والانتباه والسياق والعلاقات الاجتماعية.

يجب أن تملك العلامة الدلالية provenance أو confidence عند الحاجة: هل وضعها مصمم؟ هل جاءت من metadata موثوقة؟ هل اقترحتها أداة آلية وتمت مراجعتها؟ هل هي تخمين غير مؤكد؟

---

## 3. Emission profile: what the source already knows

### 3.1 Acoustic emission

لا يجب اختزال كل المصدر في رقم Volume واحد. يجب أن يستطيع الملف وصف:
- Reference emission level / acoustic power بحسب النموذج والوحدات.
- Calibration state: calibrated physical, authored simulation level, or relative-only.
- Frequency-band levels or spectral envelope.
- Frequency-dependent directivity عند الحاجة.
- Temporal envelope: onset, sustain, decay, pulse train, repetition interval or continuous field.
- Event duration and temporal variation.
- Medium coupling: airborne, waterborne, or another supported domain.
- Optional known source motion or modulation supplied by the owning system.

يمكن بدء التنفيذ بنطاقات ترددية محدودة ومحددة مسبقاً بدلاً من تخزين طيف كامل عالي الدقة لكل مصدر. يمكن زيادة الدقة لاحقاً بعد القياس.

### 3.2 Do not confuse source range with propagation result

قد يريد المصمم تحديد أن الصوت «بعيد» أو «يصل عادةً إلى مدى معين». يمكن حفظ ذلك كـ:
- authoring range hint,
- expected gameplay range under documented reference conditions,
- activation/LOD envelope for source scheduling,
- explicit maximum simulation extent when the source model truly defines one.

لكن هذه القيم لا تستبدل حساب التوهين والحجب والانتقال والوسط والضوضاء. ولا ينبغي تطبيق cutoff قاسٍ اعتماداً على المسافة وحدها إلا إذا كان هناك سبب مبرر في نموذج المصدر أو سياسة المحاكاة.

المدى الذي يسمعه مستمع معين يظل نتيجة تعتمد على المصدر والمسار والبيئة وملف المستمع والضوضاء والمدة. وقد يتغير عند فتح نفق أو إغلاق بوابة أو تغير الطقس أو نشاط مستمع أو مستشعر.

### 3.3 Mechanical vibration is a separate emission channel

يجب أن يتيح الملف وصف الاهتزازات بصورة مستقلة عن الضغط الصوتي المحمول جواً.

قنوات محتملة:
- Ground-borne vibration — اهتزاز ينتقل عبر الأرض.
- Structure-borne vibration — اهتزاز ينتقل عبر الصخور أو الهياكل أو الأسطح المتصلة.
- Contact/local vibration — إشارة محلية تتطلب تماساً أو قرباً شديداً.
- Airborne sound — موجة ضغط في الهواء.
- Waterborne sound — موجة ميكانيكية تنتقل في الماء.

لكل قناة خصائصها: الطيف أو النطاقات، مستوى/شدة الانبعاث وفق النموذج، المدة، نقطة/مساحة الاقتران، والوسط أو الهيكل الذي تنتقل خلاله.

لا يجوز اعتبار الاهتزاز الأرضي مجرد تردد منخفض في ملف الصوت الهوائي. قد يكون حدث واحد (مثل سقوط صخور أو انهيار قشرة) مصدراً لعدة إشارات مترابطة: صوت هوائي، واهتزاز أرضي، واهتزاز بنيوي. يمكن أن تستقبلها كائنات مختلفة وفق حواسها.

### 3.4 Spatial emission distribution

يحدد الملف كيف يتوزع الانبعاث:
- Point source.
- Moving/trajectory source.
- Area or volume source.
- Distributed surface/edge/region field.
- Recorded acoustic field.
- Composite of multiple source elements.

قد يكون هناك مصدر إجرائي واحد على مستوى العالم، لكنه ينتج عدة emitters فرعية موزعة على حدود تدفق أو منطقة. يجب أن تبقى هذه العناصر مرتبطة بالمصدر المنطقي نفسه دون أن تتحول كل واحدة بالضرورة إلى كيان Gameplay مستقل.

---

## 4. Semantic labels must not dictate reactions

يمكن أن يحتوي الملف على وسوم متعددة بدلاً من فئة واحدة جامدة. مثال مفاهيمي:
- environmental.ambient
- perceptual.noticeable
- semantic.warning
- semantic.possible_threat
- social.distress_call
- hazard.geological
- event.novel

هذه أسماء تصنيفية توضيحية وليست taxonomy نهائية أو قيم API مثبتة.

### 4.1 Separate three decisions

1. **Acoustic detection:** هل وصل signal كافٍ إلى المستمع وهل يستطيع جهازه/سمعه كشفه؟
2. **Semantic recognition:** هل استطاع المستمع التعرف على نوع الحدث أو معنى الوسم؟ وما مدى ثقته؟
3. **Behavioral response:** ماذا يفعل بناء على النوع والخبرة والحالة والخطر الفعلي والسياق؟

يمكن لمخلوق ألا يسمع الحدث إطلاقاً، أو يسمعه دون أن يتعرف عليه، أو يتعرف عليه دون أن يتصرف. وقد يتجاهل صوتاً مألوفاً اعتاد عليه، بينما يتنبه فرد آخر من النوع نفسه.

الوسم المسبق يساعد AI لكنه لا يمنحه معرفة مجانية لا يستطيع الكائن إدراكها. يجب أن تصل الإشارة أولاً عبر قناة حسية مناسبة، وأن تتوفر شروط التعرف، قبل أن يصبح الوسم الدلالي متاحاً للمستمع.

### 4.2 Per-species and individual interpretation

يمكن لأنظمة AI أن تحدد:
- الوسوم التي يعرفها النوع.
- ما إذا كان الصوت علامة خطر أو نداء اجتماعي لهذا النوع.
- عتبات الثقة اللازمة للتعرف.
- أثر الخبرة والتعوّد والذاكرة.
- الاستجابة بحسب الجوع أو الراحة أو الرعاية أو الدفاع أو الهروب.
- اختلاف تفسير الأحداث بين أفراد النوع نفسه.

لا يحدد Audio Engine خوف المخلوق أو عدوانه. إنه يوفر stimulus وmetadata موثوقة، ثم يقرر AI/Gameplay تفسيره ورد الفعل.

---

## 5. Source construction modes: recorded, procedural and hybrid

يجب أن يدعم كل مصدر واحداً من ثلاثة أنماط، وأن يسمح بتغييرها من دون تغيير عقود الانتشار والمستقبل.

### 5.1 Recorded source

يستخدم ملفاً صوتياً جاهزاً مع Asset Analysis Profile وSource Emission Profile. يناسب:
- التفاصيل الصوتية الدقيقة التي يصعب توليدها إجرائياً.
- الأصوات ذات البصمة الطبيعية المعقدة.
- مصدر صغير أو محدود يمكن تمثيله بملف أو مجموعة variations.
- أحداثاً منفصلة مثل crack, impact, burst or call.

يظل الملف خاضعاً لنموذج مكاني وانتشار متوافق مع حالته وprovenance.

### 5.2 Procedural / model-driven source

ينشأ الصوت من نموذج أو مجموعة مولدات/طبقات تعتمد على بيانات المصدر والعالم. يناسب:
- ظاهرة كبيرة ومستمرة موزعة مكانياً.
- ظاهرة يتغير صوتها مع حالة العالم.
- مصدر لا يمكن تمثيله جيداً بتكرار ملف ثابت واحد.
- عدد كبير من نقاط الانبعاث التي تتغير باستمرار.

لا يعني Procedural أن على Audio Engine محاكاة كل الفيزياء التفصيلية للظاهرة. يتلقى من النظام المالك متغيرات عامة محددة، ثم يستخدم نموذج صوتي تقريبياً لتحويلها إلى انبعاث.

### 5.3 Hybrid source

يجمع النموذج الإجرائي والتسجيلات:
- طبقة مستمرة/موزعة يولدها نموذج بسيط.
- تسجيلات قصيرة أو One-shots للتفاصيل الطبيعية المعقدة.
- Variations متعددة لتقليل التكرار.
- أصوات أحداث مرتبطة بتغيرات الحالة في World Simulation.

يجب ضبط مستوى كل طبقة وطاقتها وتوقيتها لتجنب مضاعفة الطاقة أو تكرار نفس الحدث في المسارين. ويجب تحديد أي طبقة تمثل الضوضاء المستمرة، وأيها يمثل حدثاً مستقلاً، وأيها يخلق Stimulus للـ AI.

النمط الهجين ليس بالضرورة أعلى جودة في كل حالة؛ يجب أن يبرره حجم الظاهرة وتنوعها والتغيرات التي تفرضها حالة العالم.

---

## 6. Example: volcanic lava environment

هذا مثال معماري لتوضيح اختيار المصدر، وليس ادعاءً بأن لكل حمم بركانية صوتاً ثابتاً أو أن النموذج التالي محاكاة جيولوجية كاملة.

قد تقدم World Simulation بيانات مثل:
- حجم/مساحة منطقة الحمم النشطة.
- مواضع حواف التدفق أو القنوات.
- سرعة التدفق أو تغيرها، إذا كان النظام يحسبها.
- مناطق التلامس مع الماء/الصخر/الهواء إذا كانت ممثلة في العالم.
- أحداث مثل فقاعات/انفصال/انهيار قشرة/اصطدام أو سقوط صخور إذا كانت موجودة في نموذج اللعبة.
- اهتزازات أو انهيارات أرضية/صخرية مستقلة عندما يحاكيها النظام.

Audio Engine لا يستنتج هذه الحالات من موجة الملف ولا يحسب ديناميكا الموائع. بل يستهلك متغيرات موثوقة من مالك العالم ويحّولها إلى مصادر/طبقات صوتية.

### 6.1 Small or localized lava feature — recorded-first

إذا كانت الحمم بركة صغيرة أو فتحة محدودة، قد يكون الملف الصوتي أو مجموعة ملفات متنوعة كافية:
- Recorded ambient loop للفقاعات/الحركة المسموعة المناسبة للتصميم.
- One-shots لأحداث مميزة عند تغيّر حالة العالم.
- موضع وحجم ومسار صوتي محدد.
- Source profile يصف الانبعاث والوسوم وحدود الاستخدام.

لا حاجة لبناء نظام مولد معقد لظاهرة محدودة إذا كانت التسجيلات تعطي جودة وتنوعاً مقبولين.

### 6.2 Large or extensive lava flow — procedural-first

إذا كانت الحمم تغطي مساحة كبيرة وتتحرك أو تتغير على نطاق واسع، يكون النموذج الإجرائي/الموزع أنسب:
- عدة مناطق انبعاث على حدود أو أجزاء مختارة من التدفق.
- طبقة مستمرة أو شبه مستمرة تتغير وفق متغيرات العالم.
- توزيع مكاني لا يصدر الصوت كله من مركز واحد.
- مستوى تفاصيل يتدرج وفق نشاط المنطقة وبعدها عن المستمع.

هذا لا يعني إنشاء emitter على كل نقطة/خلية. نستخدم تمثيلاً إقليمياً أو عينات مكانية مختارة ومحدودة.

### 6.3 Hybrid — recommended candidate for rich, changing scenes

في منطقة واسعة وغنية بالتفاصيل يمكن استخدام:
- **Procedural continuous bed:** طبقة عامة/موزعة تعكس حالة التدفق والنشاط.
- **Recorded detail layers:** فقاعات أو تشققات أو فرقعات أو احتكاكات/اصطدامات مختارة، بحسب الحدث الذي تمثله اللعبة.
- **Event-driven one-shots:** أصوات مرتبطة بتغيرات مهمة مثل كسر قشرة أو سقوط صخور أو انفجار بخاري إذا كان الحدث ممثلاً في World Simulation.
- **Ground/structure vibration channel:** عند وجود اهتزازات أرضية أو بنيوية في نموذج العالم؛ لا تُستبدل بصوت Bass في المسار الهوائي.

بذلك يحصل المشهد على استمرارية وتغير مكاني من النموذج الإجرائي، وعلى تفاصيل مسموعة غنية من التسجيلات، مع إبقاء الأحداث متزامنة مع حالة العالم.

### 6.4 Choosing the mode

لا يعتمد القرار على الحجم وحده. نقيم:
- هل يوجد مصدر واحد أم مساحة متعددة الانبعاثات؟
- هل تتغير الحالة مع الزمن/المحاكاة؟
- هل تتطلب الظاهرة تزامناً مع أحداث فيزيائية؟
- هل توجد تسجيلات Dry/مناسبة بجودة كافية؟
- ما عدد الطبقات والمصادر المتزامنة؟
- ما ميزانية الصوت والذاكرة والتحليل؟
- هل يخلق التسجيل وحده منظوراً مكانياً مضللاً؟
- هل ستحتاج AI إلى أحداث محددة أم إلى ضوضاء خلفية فقط؟

يختار المصمم Recorded أو Procedural أو Hybrid لكل حالة، مع إمكانية تغيير الاختيار دون تغيير واجهة الاستقبال والانتشار.

---

## 7. Data ownership and runtime boundaries

- Content/Audio Authoring Tools تملك إنشاء الملفات والتحقق منها وتصنيف الوسوم.
- Asset Analyzer يستخرج الخصائص الفنية والطيفية والزمنية.
- World Simulation يملك حالة الظاهرة وموقعها وهندستها ومتغيراتها الفيزيائية/اللعبية.
- Source Profile يصف كيفية تحويل الحالة/الأصل إلى انبعاث.
- Audio Runtime يقيّم المصادر ويصدر/يشغل إشاراتها وينشر بيانات المصدر.
- Acoustic Propagation يحسب أثر البيئة والمسار.
- Receiver Perception/AI يقيّم الكشف والتعرف والانتباه والاستجابة.

لا يعيد Audio Runtime تحليل ملف كبير أو يعيد اكتشاف كل خصائصه في كل إطار. يقرأ profile صالحاً ومتحققاً، ويتلقى فقط التغييرات الديناميكية التي تخص المصدر.

يجب ألا يحتوي Audio Callback على تحليل ملفات أو allocation أو file I/O أو بناء ملفات التعريف. يمكن تحديث profile على خيط التحكم أو نشر snapshot/version جديد بملكية وعمر واضحين.

---

## 8. Candidate data contract

أسماء مفاهيمية وليست C API أو تنسيق إعدادات معتمداً. المخطط الموحد والحقول الإلزامية والاختيارية ووحدات القياس والفصل بين profile وruntime instance موثقة بصورة أكثر تحديداً في الوثيقة 13:
- AcousticSourceProfile: الجذر الذي يربط الانبعاث، التوزيع المكاني، طريقة البناء والوسوم.
- EmissionSpectrumProfile: القدرة/المستوى والتوزيع الترددي وحالة المعايرة.
- TemporalEmissionProfile: الغلاف الزمني والتكرار والنبضات والتغيرات.
- VibrationEmissionProfile: الاهتزاز الأرضي/البنيوي/التلامسي منفصلاً عن الصوت الهوائي.
- SourceSpatialDistribution: نقطة أو مساحة أو حقل موزع أو تسجيل مكاني.
- SemanticCueSet: الوسوم الدلالية ومصدرها وثقتها.
- SourceConstructionMode: Recorded / Procedural / Hybrid.
- SourceRuntimeState: القيم الديناميكية الحالية التي يرسلها World Simulation.

يجب أن تكون الخصائص الثابتة/الباردة في ملفات التعريف، بينما تبقى الحالة الساخنة المتغيرة في مكونات/سجلات Runtime مناسبة. لا نكرر الملف الكامل أو profile الثابت في كل مستمع أو كل كائن.

---

## 9. Example profile sketch (illustrative only)

المثال التالي شبه كود توضيحي، وليس إعلاناً عن اختيار TOML أو JSON أو schema نهائي:

~~~toml
[profile]
id = "environment.volcanic_flow"
version = 1

[source]
construction = "hybrid"
spatial_distribution = "distributed_region"
authoring_range_hint_m = 180.0

[emission.airborne]
calibration = "authored_simulation_level"
bands = ["low", "low_mid", "high_mid", "high"]
spectrum_profile = "volcanic_flow_spectrum"
temporal_profile = "continuous_with_event_layers"

[emission.vibration]
ground_borne = true
structure_borne = true
contact_only = false

[semantic]
tags = ["environmental.ambient", "hazard.geological", "perceptual.noticeable"]
annotation = "designer_authored"

[layers]
procedural_bed = "volcanic_flow_bed"
recorded_details = ["lava_bubble_set_a", "crust_crack_set_b"]
event_cues = ["crust_break", "rock_fall"]
~~~

القيمة authoring_range_hint_m لا تعني أن كل مستمع خارج 180 متراً لا يمكنه سماع الصوت. إنها إشارة authoring/LOD فقط، ما لم يُعرّف المصدر نموذجاً فيزيائياً أو حداً تشغيلياً موثقاً مختلفاً.

---

## 10. Validation scenarios

1. **Profile-driven source:** يستخدم Runtime ملف توصيف صالحاً ولا يحتاج إلى استنتاج بيانات ثابتة متاحة مسبقاً.
2. **Profile version mismatch:** يرفض Runtime ملفاً جانبياً غير متوافق أو يطلب إعادة بنائه.
3. **Unknown calibration:** لا يحول مستوى الانبعاث غير المعاير إلى SPL حقيقي.
4. **Range hint is not hard cutoff:** لا يوقف حساب الانتشار لمجرد تجاوز authoring range ما لم تكن هناك سياسة/فيزياء صريحة.
5. **Separate emission and propagation:** لا يغير حجب الجدار خصائص الانبعاث الأصلية؛ بل يغير الإشارة الواصلة.
6. **Separate vibration modality:** لا يعامل ground-borne vibration كصوت هوائي منخفض التردد.
7. **Semantic tag is not an AI command:** لا يفرض وسم danger على كل مخلوق الهروب؛ يمر عبر التعرف وسياسة AI.
8. **Unrecognized cue:** قد يصل الصوت من دون أن يتعرف عليه المستمع.
9. **Recorded source:** يشغل الأصل وفق profile والقنوات/provenance الموثقة.
10. **Procedural source:** تتغير طبقات المصدر وفق بيانات World Simulation من دون إعادة تحليل الأصول.
11. **Hybrid energy management:** لا تضاعف طبقات procedural وrecorded الطاقة أو الحدث نفسه بلا قصد.
12. **Large distributed source:** لا تختزل مساحة كبيرة في نقطة صوتية واحدة.
13. **Localized feature:** يمكن تمثيل مصدر صغير بملف/مجموعة تسجيلات دون نموذج إجرائي غير ضروري.
14. **Lava scene state coupling:** تتغير طبقات الحمم عند تغير حالة العالم فقط وفق متغيرات موثوقة معلنة، ولا يخترع Audio Engine حالات جيولوجية.
15. **Deterministic replay:** يمكن إعادة إنتاج ترتيب المصادر والأحداث المعلّمة عند استخدام حالة العالم والبذرة نفسيهما.

---

## 11. Open design questions

- ما الحد الأدنى من نطاقات التردد المشتركة بين ملفات المصدر والانتشار والسمع؟
- كيف نعبر عن مستوى المصدر في profiles authored مقابل calibrated؟
- ما نوع الاهتزازات التي سيحاكيها World Engine فعلياً في المرحلة الأولى؟
- كيف ترتبط semantic tags بقواميس/سياسات AI دون تثبيت taxonomy واحدة لكل الأنواع؟
- هل توضع ملفات source profiles بجانب الأصول أم ضمن قواعد بيانات المناطق/الظواهر؟
- كيف يضبط المصدر الهجين الطاقة النسبية بين procedural bed والتسجيلات؟
- ما نموذج اختيار/توزيع emitters الفرعية للمساحات الكبيرة؟
- ما أقل مجموعة متغيرات عامة يحتاجها Audio Engine من نظام ظاهرة مثل الحمم؟
- ما السياسة التي تميز authoring range عن maximum simulation extent وculling distance؟

---

**End of CRE-AUDIO-013 — Version 0.2.0**
