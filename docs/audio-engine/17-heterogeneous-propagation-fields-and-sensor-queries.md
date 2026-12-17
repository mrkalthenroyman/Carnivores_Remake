# Heterogeneous Propagation Fields and Acoustic Sensor Queries

**Document ID:** CRE-AUDIO-018  
**Version:** 0.2.0  
**Status:** Proposed architecture / pre-implementation design  
**Last updated:** 2026-12-17  
**Parent:** Audio Engine — Technical Design Specification  
**Related:** Documents 02, 07, 08, 09, 10, 15, 16 and 18

> تحدد هذه الوثيقة كيف تختلف خصائص انتقال الصوت والاهتزاز من وسط إلى آخر ومن منطقة إلى أخرى، وكيف تستخدم المحاكاة وأجهزة الاستشعار حقول الانتشار المشتركة. وهي مواصفة تخطيطية؛ لا تعني أن solver أو خريطة انتشار أو جهاز قياس قد نُفذ.

---

## 1. Purpose

لا ينبغي أن يتعامل المحرك مع الخريطة على أنها فضاء متجانس تنتقل فيه كل الإشارات بالطريقة نفسها. فالهواء والماء والتربة والصخور والأجسام البنيوية تختلف في خصائص الانتقال، كما قد تتغير خصائص الوسط نفسه مع الحرارة والضغط والرطوبة والرياح والتدفق والكثافة والبنية الداخلية.

وقد تمر الإشارة عبر مسارات متعددة: منطقة مفتوحة، ثم نفق، ثم طبقة صخرية، ثم تجويف آخر. لذلك يمكن أن تختلف سرعة الوصول والطاقة المتبقية والطيف والانعكاسات والاتجاهية في كل جزء من المسار.

الهدف هو تمثيل هذه الاختلافات في **Propagation Fields** مشتركة، تُجهّز الأجزاء الثابتة منها مسبقاً، وتحدّث التغيرات الديناميكية محلياً، ثم تستخدمها أنظمة الاستقبال والأجهزة دون إعادة بناء محاكاة مستقلة لكل جهاز أو لاعب.

---

## 2. Separate the propagation questions

يجب عدم اختزال جميع خصائص الانتشار في قيمة واحدة مثل volume أو distance. توجد أسئلة مستقلة ومترابطة:

1. **Propagation velocity:** كم يستغرق انتقال الاضطراب أو الإشارة عبر هذا الوسط؟
2. **Attenuation / energy loss:** ما مقدار الطاقة أو السعة التي تفقدها الإشارة أثناء انتقالها؟
3. **Spectral transmission:** أي أجزاء الطيف تمر بصورة أفضل، وأيها يضعف أو يُرشّح؟
4. **Boundary interaction:** ماذا يحدث عند سطح أو حد بين مادتين أو وسطين: انعكاس، انتقال، امتصاص، تشتت أو تحويل نمط؟
5. **Path geometry:** هل يوجد خط انتقال مباشر؟ هل ينحني المسار بسبب تغير خصائص الوسط؟ هل توجد فتحات أو ممرات أو مسارات بديلة؟
6. **Receiver response:** ما الذي يستطيع المستقبل التقاطه، وما الذي يقع خارج نطاقه أو تحت عتبة كشفه؟
7. **Masking and context:** هل تخفي ضوضاء البيئة أو إشارات أخرى جزءاً من الإشارة؟

تؤثر هذه العناصر في النتيجة معاً، لكنها ليست مترادفات. وبشكل خاص:

- انخفاض سرعة الانتشار يؤخر الوصول؛ ولا يجعل الإشارة أعلى أو أوضح تلقائياً.
- ضعف التوهين قد يسمح للإشارة بالبقاء لمسافة أطول، لكنه لا يضمن أن يكون المستقبل قادراً على سماعها.
- وصول طاقة إلى المستقبل لا يعني بالضرورة اكتشافها أو التعرف على مصدرها.
- الإشارة غير المسموعة للإنسان قد تكون قابلة للكشف بواسطة مخلوق ذي نطاق سمع مختلف أو جهاز استشعار مناسب.

---

## 3. Frequency, speed and attenuation: important physical distinction

### 3.1 Frequency-dependent attenuation is not the same as frequency-dependent speed

قد تتغير خسارة الطاقة مع التردد بدرجة كبيرة. ففي كثير من الظروف، تتعرض المكونات عالية التردد لامتصاص أكبر في الهواء أو لبعض المواد، بينما قد تحتفظ مكونات منخفضة التردد بطاقة قابلة للانتقال لمسافات أطول. لكن ذلك يعتمد على الوسط والمسافة والرطوبة والحرارة والمواد والحواجز والتردد نفسه؛ وليس قاعدة مطلقة تصلح لكل البيئات.

أما سرعة الصوت في الهواء العادي ضمن نماذج الألعاب المعتادة، فلا ينبغي افتراض أنها تتغير كثيراً بين كل تردد وآخر. تتأثر سرعة الصوت في الغاز أساساً بحالة الوسط، مثل درجة الحرارة وتركيبه، وقد تكون فروق الانتشار المعتمدة على التردد ضئيلة في النموذج المختار.

يمكن أن تصبح سرعة الانتشار أو سرعة مجموعة الموجة معتمدة على التردد في أوساط مشتتة أو نماذج مادية معينة. لذلك لا نضيف هذا السلوك إلا عندما يدعمه نموذج الوسط المختار وبياناته، مثل بعض المواد المسامية أو المركبة أو استجابات المواد المتقدمة.

### 3.2 Arrival time does not determine loudness

يمكن أن تصل موجة أبطأ بعد زمن أطول، لكن مستوى الإشارة عند الوصول يتحدد أيضاً بالانتشار الهندسي وفقد الطاقة والحدود والانعكاسات والتشتت. لا يجوز للمحرك تحويل «وصل متأخراً» إلى «وصل أوضح» من دون سبب فيزيائي مستقل.

كذلك لا ينبغي افتراض أن الصوت منخفض التردد مسموع بوضوح للاعب لمجرد أنه استمر لمسافة أطول. فقد يكون خارج نطاق سمع الإنسان، أو مغطى بضوضاء منخفضة التردد، بينما يلتقطه جهاز أو مخلوق آخر. وقد تكون إشارة عالية التردد قوية عند مصدرها لكنها تضعف سريعاً أو لا تدخل نطاق المستقبل.

### 3.3 Use the appropriate propagation velocity

عندما يحتاج النموذج إلى زمن وصول، يجب استخدام السرعة المناسبة لنوع الموجة والوسط. في النماذج الموجية المشتتة قد تختلف phase velocity عن group velocity؛ ولتقدير انتقال حزمة أو تغير زمني قابل للكشف يكون مفهوم group/arrival velocity هو الأقرب، أو يستخدم النموذج سرعة فعالة معايرة بوضوح إذا كان reduced-order.

وفي الإشارات الزلزالية لا توجد سرعة واحدة عامة لكل ما ينتقل في الأرض. قد توجد أنماط موجية مختلفة مثل الموجات الأولية والثانوية والسطحية، ولكل منها خصائص سرعة ومسار وتوهين تختلف باختلاف الطبقات الجيولوجية. لا نخلط هذه القنوات مع انتقال الصوت المحمول في الهواء.

---

## 4. A heterogeneous propagation field

### 4.1 Conceptual model

تمثل الخريطة الصوتية مجموعة حقول مكانية مرتبطة بوسط الانتشار ونوع الإشارة. ولا يعني ذلك إنشاء قيمة كثيفة لكل نقطة أو لكل تردد؛ يمكن أن تتكون من مناطق ومواد وحدود وطبقات وprobes وملخصات مسارات.

قد يصف كل نطاق أو خلية/منطقة ذات صلة:

- medium/material identity and revision.
- propagation modality: airborne, waterborne, ground-borne, structure-borne or contact.
- effective propagation-speed model or supported wave modes.
- frequency-dependent attenuation/absorption response.
- transmission and reflection estimates at relevant boundaries.
- scattering/diffraction model or approximation where supported.
- anisotropy/directionality where the medium justifies it.
- environmental state inputs that modify the static response.
- model/version identifiers, confidence and validity range.

هذه بيانات مفاهيمية وليست schema أو ABI نهائياً. يجب ألا نفرض كل الحقول على كل وسط؛ فمثلاً قد لا يحتاج الهواء المفتوح إلى نموذج الموجات الزلزالية، وقد لا يحتاج جهاز قياس أرضي إلى خصائص مزج PCM.

### 4.2 Spatially changing environments

قد تتغير استجابة الإشارة بين المناطق بسبب:

- اختلاف الوسط: هواء، ماء، تربة، صخر، ثلج، حمم أو جسم بنيوي.
- اختلاف مادة السطح أو سماكته أو مساميته أو تشققه.
- اختلاف درجة الحرارة والضغط والرطوبة وتركيب الوسط.
- الرياح وتدرجات الحرارة التي قد تؤثر في سرعة ومسار انتقال الصوت في الهواء.
- حركة الماء أو التيارات والطبقات الحرارية في البيئات المائية.
- الطبقات الجيولوجية والفراغات والشقوق والأنفاق والتجاويف.
- الحواجز والفتحات والبوابات والاتصال بين المساحات.

قد تنتج عن هذه الاختلافات مناطق تمرر نطاقات معينة أفضل من غيرها، أو تخفي أجزاء من الطيف، أو تعيد توجيه المسارات، أو تسمح بانتقال الاهتزازات الأرضية دون أن توفر مساراً هوائياً مسموعاً.

### 4.3 Boundaries and multiple paths

عند الانتقال بين وسطين أو مادتين، لا نكتفي بتبديل معامل المنطقة. يجب أن يحدد نموذج الحد ما إذا كانت الطاقة تنعكس أو تنتقل أو تمتص أو تتشتت أو تتحول إلى نمط آخر، وفق البيانات المتاحة ودقة النموذج.

قد تصل عدة مساهمات إلى المستقبل عبر مسارات مختلفة: المسار المباشر، ومسار انعكاسي، ومسار عبر فتحة أو ممر، أو مساهمة اهتزازية عبر جسم متصل. ويمكن أن تختلف أزمنة وصولها وأطيافها. نبدأ بتقريبات قابلة للقياس، ولا نشترط حل المعادلات الموجية الكاملة لكل نقطة.

---

## 5. Static bake and dynamic propagation state

### 5.1 Bake stable information

يمكن تجهيز المعلومات الثابتة أثناء Offline Content Cooking / Acoustic Baking، مثل:

- تقسيمات المواد والوسط والفراغات والبوابات.
- خصائص انتقال مرجعية لمادة أو وسط معروف.
- مؤشرات أو ملخصات السرعة والتوهين الطيفي.
- حدود المناطق والطبقات والاتصالات.
- probes أو عينات تكيفية عند الحاجة.
- صلاحية النموذج وإصداره ومصدر المعاملات ومدى الثقة.

يحتوي الحزم المخبوز على map/geometry/material hashes وschema/baker/model versions حتى لا تستخدم بيانات مبنية على عالم مختلف.

### 5.2 Dynamic overlays

لا تكون الحرارة والرياح والتدفق وحالة الماء والأبواب المتحركة والانهيارات والحفر والتشققات وحالة الأجسام ثابتة بالضرورة. لذلك يوفر Runtime overlays أو deltas مرتبطة بمراجعات العالم والمنطقة والوسط. وعند تغير حالة ديناميكية، تُبطل أو تعدل النتائج التابعة فقط.

لا يعاد بناء الخريطة كاملة بسبب تغير محلي، ولا تعتبر القيمة المخبوزة قياساً حياً إذا تغيرت البيئة بعدها.

### 5.3 Sparse and bounded representation

يجب أن تبقى البيانات sparse/adaptive. يمكن استخدام region/medium partitions وboundary records وportals وprobes وresponse tables مشتركة. لا نولّد سجلًا كاملاً لكل نقطة ولكل تردد إذا كان يمكن تمثيل المجال بملخصات مشتركة وفهارس.

يجب قياس الذاكرة والوقت معاً: bake size، peak resident memory، streaming cost، cache hit rate، query latency، CPU cost، وحدود الدقة. «القراءة مرة واحدة» تعني تجنب إعادة التحليل غير الضروري، لا استهلاك ذاكرة صفرياً أو بقاء كل بيانات العالم محملة دائماً.

---

## 6. Shared propagation query contract

### 6.1 Inputs

أي استعلام انتشار أو قياس يحتاج، بحسب نوعه، إلى:

- origin/source or active sensor emission state.
- target/listener/sensor position and orientation.
- signal domain and propagation modality.
- source spectrum or disturbance representation.
- relevant time or simulation timestamp.
- prepared map/region/medium handles.
- live environmental and geometry revisions.
- model quality/budget and query purpose.

### 6.2 Results

قد يعيد الاستعلام ملخصاً typed يتضمن:

- estimated path(s) or region/portal sequence, if requested.
- arrival-time estimate or interval.
- received energy/amplitude by relevant frequency band or wave mode.
- attenuation/transmission and dominant boundary contributions.
- predicted signal-to-noise or detection-relevant summary, when receiver data is supplied.
- uncertainty/confidence and model limitations.
- world/region/material/environment revisions used.
- status such as valid, partial, out-of-range, unsupported modality or stale revision.

لا يلزم أن يعيد الاستعلام waveform أو PCM. يكفي كثيراً تقديم ملخصات انتقال/وصول مضغوطة إلى AI أو Gameplay أو أجهزة القياس. ويمكن لفرع إخراج اللاعب أن يولد الصوت المسموع محلياً وفق النتيجة المناسبة.

### 6.3 Shared model, separate receivers

تستفيد عدة مستقبلات من بيانات البيئة والمسارات المشتركة عندما تتشارك المسار أو المنطقة، لكن نتيجة الاستقبال النهائية تبقى مرتبطة بموقع كل مستقبل وخصائصه. لا نعيد حساب الخريطة كاملة لكل لاعب، ولا نفرض نتيجة سماع واحدة عليهم.

---

## 7. Receiver audibility and perception

تتكون النتيجة النهائية من عدة طبقات:

1. **Propagation:** ما الذي وصل فعلياً إلى موضع المستقبل ضمن الوسط والقنوات المعنية؟
2. **Receiver response:** ما نطاق التردد أو نوع الاهتزاز الذي يستطيع المستقبل التقاطه؟
3. **Masking/noise:** ما الذي تخفيه ضوضاء البيئة أو مصادر أخرى؟
4. **Detection:** هل تجاوزت الإشارة عتبة الكشف لهذا المستقبل؟
5. **Recognition:** هل استطاع تحديد نوع الصوت أو مصدره؟
6. **Attention/behavior:** هل انتبه إليه، وهل ينتج عنه تصرف؟ هذا قرار AI/Gameplay لا Audio Engine.

قد يكون المكون نفسه ضعيفاً بالنسبة إلى مستقبل، لكنه يتجاوز عتبة مستقبل آخر بسبب اختلاف نطاق الحساسية أو الضوضاء أو حالة الاستقبال. لا نغير طاقة الموجة العالمية كي نجعلها «أعلى» للاعب؛ بل نحتفظ بالإشارة المنتشرة ونحسب استجابة كل مستقبل بشكل مستقل.

كما أن الخبرة بالمنطقة أو معرفة الأصوات المعتادة تؤثر في recognition/familiarity، ولا تعني تلقائياً تغيير سرعة انتشار الصوت أو تضخيم طاقته أو زيادة مدى السمع الفيزيائي.

---

## 8. Acoustic and seismic instruments

### 8.1 Reuse the same world field

يجب أن يستهلك جهاز كشف الزلازل أو الاهتزازات الأرضية واجهة الاستعلام المشتركة نفسها التي تصف حالة الانتشار والموجات الأرضية في العالم، بدلاً من إنشاء محاكاة ثانية خاصة بالجهاز.

لكن الجهاز لا يقرأ «صوت اللاعب» أو PCM الخارج من السماعات. بل يقرأ القناة الفيزيائية التي صمم لقياسها، مثل ground-borne motion أو acceleration أو velocity أو displacement، ضمن نطاقه ومعايرته.

### 8.2 Instrument model

يحدد كل جهاز:

- supported modality and wave modes.
- bandwidth/frequency range.
- sensitivity and noise floor.
- maximum measurable level / saturation.
- sampling/update rate and latency.
- orientation/directional response and coupling to ground/structure.
- calibration, precision, uncertainty and failure modes.
- permitted display/audio/haptic transformation.

جهاز الزلازل السلبي يلتقط الاضطرابات الموجودة. أما جهاز القياس النشط فيصدر إشارة أو نبضة ثم يفسر الاستجابة المرتدة، ويصبح مصدراً ومستقبلاً معاً. يجب أن تكون الإشارة النشطة وتبعاتها جزءاً من العالم عند الاقتضاء، لا مجرد واجهة محلية غير مرئية للأنظمة الأخرى.

### 8.3 Map prior is not omniscience

تساعد الخريطة الجهاز على فهم خصائص التربة والصخر والطبقات والفراغات والمسارات المحتملة. لكنها لا تمنحه نتيجة قياس لم تحدث أو معرفة مضمونة بمصدر مخفي. يجب أن ينتج الجهاز قراءة من field state / live measurement plus its own sensor profile، مع إظهار الثقة والحدود.

يمكن أن يعرض الجهاز شدة اهتزاز تقريبية أو نطاقات أو اتجاهاً أو منطقة مرجحة أو تغيراً عن خط الأساس. لكن لا يعرض موقعاً دقيقاً أو نوع موجة مؤكداً إذا لم تسمح البيانات والحساسية والهندسة بذلك.

---

## 8.4 Shared fields for hazard inference and biological receivers

يمكن أن تستخدم منظومات hazard assessment وأجهزة الإنذار والمخلوقات نتائج propagation fields نفسها، مع إضافة world-state evidence من النظام المالك للخطر. لا تنشئ هذه المستهلكات حقول انتشار خاصة أو تنسخ الحقائق الفيزيائية إلى ملفات الأجهزة. وتكون readings وconfidence والإنذارات حالات مشتقة.

قد يكون signal query جزءاً من منظومة أوسع: مستوى الماء أو الثلج أو الضغط من World Simulation، واهتزاز أرضي/صوت من propagation field، وقياس مستقل من sensor. تدمج منظومة التقدير الأدلة المتوافقة فقط، وتحتفظ بمصدر كل دليل وزمنه وrevision والثقة.

تستهلك المخلوقات نفس المجالات وتختلف النتائج بحسب profile. وتأتي انبعاثات الخطوات من locomotion/world physics وتنتقل بالقنوات المناسبة؛ لا تتولد بناءً على الرؤية. تفاصيل الإنذار المبكر والاستجابة الحيوية في الوثيقة 18.

## 9. Worked scenarios

### 9.1 One event, different media

يقع اضطراب عند حافة بحيرة. ينتج عنه اهتزاز أرضي في الصخور، وصوت محمول في الهواء، ثم تنتقل بعض الطاقة إلى الماء. لا تفترض المحاكاة أن القنوات الثلاث لها السرعة أو التوهين أو المستقبلات نفسها. قد يلتقط جهاز أرضي الموجة الأرضية، ويسمع لاعب الصوت الهوائي، بينما يلتقط كائن مائي مكوناً مختلفاً.

### 9.2 Different spectral outcomes

يصدر مصدر ضوضاء واسعة الطيف في منطقة مفتوحة. أثناء انتقاله عبر مسار طويل ومواد متعددة تضعف بعض النطاقات أكثر من غيرها. قد يبقى مكون منخفض التردد قابلاً للكشف عند مسافة أبعد في هذا السيناريو، بينما يختفي التفصيل عالي التردد. هذا ليس نتيجة أن المنخفض أسرع أو أوضح دائماً، بل بسبب transfer/attenuation والوسط والمسار ونطاق المستقبل.

### 9.3 Same received field, different hearing

يصل ملخص الإشارة نفسه إلى موضعين قريبين. يكتشف أحد المستقبلين المكون لأن عتبة حساسيته في ذلك النطاق أقل، بينما لا يتجاوزه المستقبل الآخر بسبب نطاق سمعه أو الضوضاء المحلية. لا نغير event identity أو propagation result كي نعكس هذا الاختلاف.

### 9.4 Sensor after a delayed disturbance

يحدث زلزال بعيد، ولا يوجد لاعب قريب من المصدر. تنتشر الموجات الأرضية وتصل إلى منطقة الجهاز لاحقاً. يقرأ الجهاز اهتزازاً فعلياً من الاستعلام الحي، مستعيناً بخصائص الطبقات والمواد المخبوزة، ويعرض مستوى وثقة متناسبين مع حساسيته. وقد يسمع اللاعب لاحقاً صوت انهيار ثانوي منفصل عن قراءة الزلزال نفسها.

---

## 10. Ownership and execution boundaries

| Responsibility | Owner |
|---|---|
| Static geometry/material/medium bake | Offline Content Pipeline |
| Live environment/geometry revisions | World Simulation / World Engine |
| Propagation fields and supported wave estimates | Acoustic / Physical-signal Propagation subsystem |
| Physical object failure, fracture and collapse | World Physics / Gameplay |
| Natural hearing limits and receiver sensitivity | Receiver Profiles / Perception interface |
| Recognition, attention and behavior | AI / Gameplay |
| Instrument capability and local presentation | Sensor/Equipment system |
| Shared-world authority and replication | Multiplayer / Network Authority |
| Player PCM rendering and device output | Local Audio Runtime / Backend |

لا يجوز أن يحسب الجهاز انتشاراً مستقلاً يخالف نموذج العالم، ولا يجوز أن يملك Audio Engine حالة الجسم الفيزيائية. وتظل الحسابات المكلفة والقراءات المخبوزة خارج Audio Callback.

---

## 11. Verification scenarios

قبل التنفيذ، يجب تصميم اختبارات مرجعية تثبت:

1. سرعة وصول مختلفة بين وسطين عندما يحدد النموذج قيمًا مختلفة، مع التحقق من arrival-time independently from received level.
2. اختلاف التوهين عبر نطاقات التردد في وسط معروف، دون افتراض أن سرعة الهواء تعتمد بقوة على التردد.
3. اختلاف انتقال الإشارة عبر حدود مواد مع انعكاس/انتقال/امتصاص متوقع.
4. فصل التأخير الزمني عن مستوى الطاقة والوضوح المدرك.
5. وصول مكونات من قناة أرضية إلى جهاز اهتزاز مع عدم افتراض أنها PCM مسموع.
6. اختلاف اكتشاف لاعب ومخلوق وجهاز للحدث نفسه بسبب receiver profiles.
7. تأثير تغير حراري/رياح/ماء/هندسة ديناميكية على الحقول التابعة فقط.
8. رفض نتيجة query مبنية على region/material revision قديمة.
9. استخدام عدة مستقبلات لبيانات bake مشتركة دون تكرار تحليل الخريطة.
10. إظهار confidence/uncertainty عند غياب بيانات أو تجاوز نطاق الجهاز.
11. عدم تشغيل query أو solver ثقيل داخل Audio Callback.
12. استخدام sparse fields/probes/regions بدلاً من allocation dense لكل نقطة ولكل نطاق ترددي.

---

## 12. Open decisions

- ما الوسائط وأنماط الموجات التي يدعمها أول نموذج فعلي؟
- ما وحدات القياس ومقياس العالم المرجعي لكل قناة؟
- ما درجة spatial resolution المطلوبة في field bake؟
- هل تستخدم أول نسخة نطاقات ترددية ثابتة، lookup curves أو representation هجينة؟
- ما النماذج التي تتطلب group/arrival velocity وما النماذج التي يكفيها effective speed؟
- ما خصائص الطقس والوسط التي تدخل في أول نسخة Runtime، وأيها تبقى ثابتة في Bake؟
- كيف نمثل anisotropy والطبقات الجيولوجية دون تضخم البيانات؟
- ما سياسة تعدد المسارات والانعكاسات عند ميزانيات مختلفة؟
- ما الجهاز الأول الذي سنختبره، وما مرجع المعايرة المناسب؟
- كيف نقيس صحة نتائج الانتشار مقارنة بمراجع قابلة لإعادة الإنتاج؟

---

**End of CRE-AUDIO-018 — Version 0.2.0**
