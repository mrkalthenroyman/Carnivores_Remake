# Fractional Material Acoustics — Minimal Integration Proposal

**Document ID:** CRE-AUDIO-007  
**Version:** 0.1.0  
**Status:** Research proposal / optional prototype  
**Last updated:** 2026-12-17  
**Parent:** Audio Engine — Technical Design Specification

> الهدف هو دعم بعض السلوكيات الصوتية للمواد المسامية أو ذات البنية المعقدة داخل عالم هندسي ثلاثي الأبعاد. لا يغيّر هذا المقترح عدد محاور العالم، ولا يجعل خريطة اللعبة ذات 2.5 بُعد مكاني.

---

## 1. Proposal summary

يُقترح أن يدعم Acoustic Material System مستقبلاً نماذج اختيارية تصف الاستجابة الصوتية للمواد ذات البنية المسامية أو الكسيرية أو متعددة المقاييس.

يظل العالم والهندسة ومواقع المصادر والمستمعين ثلاثية الأبعاد (X, Y, Z). أما الخصائص الكسرية فتدخل في نموذج استجابة المادة أو الوسط الذي ينتقل الصوت خلاله، وليس في نظام إحداثيات العالم.

يمكن أن يستخدم نموذج متخصص قيمة بُعد كسري مثل 2.5 إذا كان هذا هو التعريف الذي يتطلبه ذلك النموذج وكانت القيمة مستنتجة من قياسات أو بيانات مناسبة. لا تكون 2.5 قيمة افتراضية عامة ولا رقماً يضبطه المصمم لمجرد الحصول على صدى أو امتصاص مختلف.

## 2. Why this is scientifically plausible

توجد أبحاث في الصوتيات تستخدم نماذج fractal/fractional لوصف انتشار الموجات داخل مواد مسامية ذات بنية ذاتية التشابه أو متعددة المقاييس.

أمثلة بحثية:
- نماذج للوسط المسامي ذي البنية الكسيرية تعتبر الحيز السائلي داخل المادة وسطاً ذا بعد غير صحيح، وتصف تفاعل السائل والهيكل الصلب بمؤثرات كسرية. وتدرس انعكاس الموجة وانتقالها عبر طبقة المادة.
- توجد نماذج كسرية لمعادلة موجية في إحداثيات كروية ضمن فضاء ثلاثي الأبعاد؛ وتستخدم المشتقات الكسرية لوصف تفاعلات لزجة وحرارية وقصور ذاتي داخل الوسط المسامي. هذا مثال مهم على أن استخدام fractional operators لا يتطلب تحويل اللعبة إلى هندسة ذات أبعاد مكانية غير صحيحة.
- دراسة منشورة في The Journal of the Acoustical Society of America في 1 أبريل 2026 درست النفاذية الديناميكية لأوساط مسامية كسرية مشبعة بالهواء، وقارنت تنبؤات النموذج بقياسات صوتية مستقلة على رغوات بولي يوريثان مفتوحة الخلايا ذات مسام كسرية.

هذه الأعمال تثبت وجود نماذج بحثية قابلة للدراسة، لكنها لا تثبت أن نموذجاً واحداً يصلح تلقائياً لكل صخور الكهوف أو التربة أو الخرسانة أو الخشب.

## 3. Correct interpretation of 2.5

يجب أن نحدد أولاً ما الذي يقيسه الرقم في النموذج المختار.

قد يشير dimension parameter إلى:
- بُعد كسيري للحيز المسامي.
- بُعد فعّال مرتبط بتوزيع المادة أو المسام عبر مقياس محدد.
- بُعد سطح خشن أو شبكة مسام.
- معامل في صياغة رياضية بعينها.

هذه التعريفات ليست قابلة للاستبدال. لذلك:
- لا نضيف world_dimension = 2.5.
- لا نغير أبعاد AudioPosition أو WorldPosition.
- لا نضرب المسافة أو الحجم في قيمة كسرية عامة.
- لا نستخدم 2.5 كقيمة جمالية لتغيير الصدى.
- لا نخلط fractal dimension مع fractional derivative order؛ فهما مفهومان مختلفان حتى لو ظهرا في النموذج نفسه.

إذا احتاج نموذج مختار إلى fractal dimension قيمته 2.5، تُحفظ هذه القيمة تحت اسم واضح ومع تعريف مدلولها ووحدتها/نطاقها ومقياس القياس الذي اشتقت منه.

## 4. Where it fits in the engine

يُضاف الدعم داخل Acoustic Material Response كاستراتيجية اختيارية، لا كطبقة تحكم عالمية.

مسار البيانات المقترح:

1. يستعلم Audio Engine عن Material ID من World Geometry.
2. يحل Material ID إلى تعريف صوتي خارجي.
3. يحدد التعريف النموذج الصوتي المناسب للمادة.
4. يحسب النموذج معاملات الاستجابة حسب التردد، مثل الامتصاص أو الانعكاس أو الانتقال أو المعاوقة الفعالة.
5. يستخدم Acoustic Propagation وDSP النتائج في الحساب العام.
6. إذا كان النموذج الاختياري غير متاح أو خارج نطاق صلاحيته، يستخدم المحرك نموذج المادة الاعتيادي الموثق.

يبقى انتشار الصوت في فضاء اللعبة ثلاثي الأبعاد؛ النموذج الكسري يعدّل سلوك المادة التي يتفاعل معها الصوت.

## 5. Minimal implementation strategy

لا نبدأ بحل معادلة كسرية كاملة داخل real-time callback. نقترح مراحل صغيرة:

### Stage A — Research only

- فهم تعريف fractal dimension في دراسة واحدة مختارة.
- تحديد الفرضيات والحدود المادية للنموذج.
- مراجعة المتغيرات المطلوبة ومدى التردد.
- تحديد ما إذا كانت بيانات صخور/تربة اللعبة يمكن أن توفر تلك المتغيرات.
- توثيق ما لا يمكن للنموذج تمثيله.

### Stage B — Offline reference model

- تنفيذ النموذج المختار في أداة أو اختبار offline أولاً.
- استخدام بيانات مرجعية منشورة أو عينات مقاسة.
- حساب منحنيات frequency-dependent response.
- مقارنة النتيجة بالنموذج التقليدي baseline.
- عدم ربطه بعد بمسار الصوت الحي.

### Stage C — Material profile adapter

إذا أثبت النموذج فائدة قابلة للقياس:
- توفير واجهة عامة لمعاملات استجابة المادة.
- تخزين معاملات النموذج في profile خارجي.
- التحقق من النطاقات والقيم قبل الاستخدام.
- حساب جداول أو منحنيات الاستجابة خارج Audio Callback.
- نشر نسخة immutable من النتائج إلى المحرك.

### Stage D — Controlled runtime prototype

- تطبيق lookup/interpolation لنتائج الاستجابة المحسوبة مسبقاً.
- تفعيل النموذج على مواد اختبار محددة فقط.
- قياس كلفة الذاكرة وزمن المعالجة.
- توفير fallback إلى النموذج التقليدي.
- مقارنة نتائج الصوت والاستقرار.

هذه هي البداية البسيطة المقترحة؛ لا يلزم إدخال fractional differential solver كامل في محرك اللعبة حتى نستفيد من النموذج.

## 6. Candidate material data

لا نثبت schema نهائياً قبل اختيار النموذج. لكن قد يحتاج profile متخصص إلى بعض الحقول التالية وفق متطلباته:

- model identifier and model version.
- material identifier.
- fractal dimension definition and value, only if required.
- measurement / calibration scale range.
- porosity.
- tortuosity.
- flow resistivity or permeability.
- viscous characteristic length.
- thermal characteristic length.
- frame assumptions (rigid / elastic / coupled).
- density and other physical properties if required.
- supported frequency range.
- calibration dataset and provenance.
- confidence / validation status.

ليست كل الحقول مطلوبة لكل نموذج. يجب أن تكون البيانات model-specific، وأن يرفض validator الحقول أو القيم غير الصالحة.

## 7. Relevance to caves, mines and tunnels

من المهم التمييز بين مقياسين:

### Macro geometry

شكل الكهف أو النفق، حجمه، انحناءاته، الحجرات، الفتحات، المسافات، والأسطح الكبيرة. هذه هي الأولوية الأولى لمحاكاة:
- المسارات المباشرة.
- الحجب.
- الانتقال بين الحجرات.
- الانعكاسات المبكرة.
- زمن الارتداد وتوزيعه.

### Material microstructure

المسام والشقوق الدقيقة وبنية الصخر/التربة/الطبقات وامتصاصها وانتقال الطاقة داخلها. قد تؤثر في الاستجابة عند ترددات وظروف معينة، لكنها لا تعوّض هندسة الكهف الكبيرة.

لذلك لا نتوقع أن يؤدي fractal material model وحده إلى محاكاة كهف واقعية. يجب أولاً بناء هندسة الفراغات والفتحات والمواد السطحية، ثم نضيف نموذج البنية المجهرية عندما تتوفر بيانات وتثبت الحاجة.

## 8. Performance and safety

- لا تنفذ المشتقات الكسرية أو حل المعادلات المعقدة في Audio Callback.
- تحسب النماذج offline أو في workers.
- يمكن تخزين response curves أو lookup tables.
- يجب تحديد نطاق ترددي وصلاحية لكل profile.
- يجب عدم extrapolate خارج نطاق النموذج دون fallback واضح.
- لا تقبل قيم NaN أو infinity أو أبعاد/معاملات خارج الحدود الموثقة.
- يجب أن تكون النتائج قابلة لإعادة الإنتاج والاختبار.

## 9. Validation plan

إنشاء test materials:
- مادة مرجعية صلبة وغير مسامية.
- مادة مسامية ذات بيانات منشورة.
- عينة ذات بنية fractal موثقة.
- مادة ذات قيم parameters قريبة من حدود الصلاحية.

الاختبارات:
1. compare baseline and fractional-model frequency response.
2. verify reflection/transmission coefficients remain in valid physical bounds.
3. compare offline output with reference curves/data.
4. test behavior near model frequency limits.
5. verify fallback when profile is missing or invalid.
6. measure update cost and memory cost.
7. ensure standard material profiles are unchanged when the extension is disabled.

لا تعتمد الميزة على الانطباع السمعي وحده. نحتاج إلى قياس قابل للتكرار ومبرر لاستخدامها.

## 10. Acceptance criteria for a prototype

يعتبر النموذج الأولي ناجحاً فقط إذا:
- اختير نموذج منشور ومفهوم الافتراضات.
- تم تعريف معنى البعد الكسري المستخدم بدقة.
- توفرت بيانات معايرة أو مرجع للمقارنة.
- نتجت استجابة مادية قابلة للقياس وتحسّن/تطابق المرجع ضمن tolerance معلن.
- لا يتطلب التغيير تعديل إحداثيات أو هندسة العالم.
- يظل المسار التقليدي متاحاً كـ fallback.
- لا ينفذ الحساب المكلف داخل Audio Callback.
- يثبت أن الكلفة مقبولة والفائدة مناسبة لاستخدام داخل اللعبة.

إذا لم يتحقق ذلك، يمكن الاحتفاظ به كأداة offline بحثية دون إدخاله في محرك الإنتاج.

## 11. References

1. Fellah et al., “Acoustics of Fractal Porous Material and Fractional Calculus,” Mathematics, 2021. https://doi.org/10.3390/math9151774
2. “Transient Propagation of Spherical Waves in Porous Material: Application of Fractional Calculus,” Symmetry, 2022. https://doi.org/10.3390/sym14020233
3. Bouchendouka et al., “Dynamic permeability of fractal porous media,” The Journal of the Acoustical Society of America, 159(4), 3148–3163, published 2026-04-01. https://doi.org/10.1121/10.0043072

---

**End of CRE-AUDIO-007 — Version 0.1.0**
