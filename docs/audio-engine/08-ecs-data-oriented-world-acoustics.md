# ECS, Data-Oriented Design and Persistent World Acoustics

**Document ID:** CRE-AUDIO-009  
**Version:** 0.5.0  
**Status:** Proposed architecture / Draft  
**Last updated:** 2026-12-17  
**Parent:** Audio Engine — Technical Design Specification

> هذه الوثيقة تصف كيف يتكامل الصوت مع عالم مستمر يعمل بصورة مستقلة عن اللاعب. وهي مواصفة معمارية مقترحة؛ لا تعني أن ECS أو محاكاة الحياة البرية أو نظام إدراك المخلوقات قد نُفذ.

---

## 1. Design vision: the world is not player-centric

يجب أن يستمر العالم في إنتاج الأحداث والتغيرات حتى عندما لا تكون المنطقة ضمن مجال رؤية اللاعب، وحتى عندما لا يسمع اللاعب الحدث.

المخلوقات ليست مؤثرات تظهر عند اقتراب الكاميرا؛ إنها كيانات تعيش في العالم، ويمكنها:
- إصدار الأصوات.
- سماع أصوات مخلوقات أخرى.
- سماع اللاعب أو الآلات أو الحفر أو الانفجارات.
- التفاعل مع الاهتزازات والاضطرابات التي تصل إليها.
- تغيير سلوكها حتى عندما لا يسمع اللاعب الحدث.
- إنشاء أحداث جديدة تنتقل إلى مناطق أخرى.

**The world simulation and the player's audio rendering are separate consumers of world events.**

لا يعني ذلك ضرورة تشغيل كل تفاصيل كل منطقة بأعلى دقة طوال الوقت. نريد محاكاة مستمرة ذات مستويات دقة، مع إبقاء الأحداث المهمة قادرة على التأثير في الكيانات البعيدة.

---

## 2. ECS and DOD roles

### 2.1 ECS

تُمثل الكيانات بهويات مستقرة ومكونات قابلة للتركيب. الأنظمة تنفذ عمليات جماعية على المكونات التي تحتاجها.

أمثلة Components:
- Transform.
- Velocity.
- AcousticEmitter.
- HearingProfile.
- AcousticMemory.
- CreatureState.
- EnvironmentMembership.
- DiggingTool / VibrationEmitter.
- WorldActivityState.

أمثلة Systems:
- AcousticEventEmissionSystem.
- AcousticPropagationSystem.
- AcousticPerceptionSystem.
- CreatureResponseSystem (owned by AI/gameplay, not the audio engine).
- PlayerAudioRenderingSystem.
- RegionStreamingSystem.
- AcousticCacheInvalidationSystem.

يجب ألا يحتوي Entity على محرك فرعي أو شجرة مؤشرات ضخمة. المكونات هي بيانات، والأنظمة هي العمليات.

### 2.2 DOD

يجب تنظيم البيانات حسب نمط الوصول والمعالجة، لا حسب الشكل الكائني فقط.

توصيات:
- استخدام SoA أو AoSoA للمكونات التي تُقرأ جماعياً، بحسب القياس.
- تجميع الكيانات المتشابهة في archetype/chunk أو مجموعات إقليمية.
- فصل hot data التي تقرأ كل frame عن cold data قليلة الاستخدام.
- تجنب pointer chasing حيث يمكن استخدام arrays/handles مستقرة.
- تخزين البيانات المتجاورة للمكونات التي يعالجها system معاً.
- استخدام IDs/handles بدلاً من مؤشرات عابرة بين chunks قابلة للبث/الإزالة.
- قياس cache misses وmemory bandwidth قبل اختيار layout نهائي.

ECS وDOD ليسا مترادفين ولا يضمن أي منهما الأداء تلقائياً. يجب اختيار البنية التي تخدم access patterns الفعلية.

---

## 3. Region-based world data

### 3.1 Acoustic region as a data partition

يقسم العالم إلى وحدات إقليمية يمكن تحميلها وتفريغها بصورة مستقلة. يمكن أن تتوافق جزئياً مع World Chunks، لكن Acoustic Regions لا يجب أن تطابق Render Chunks بالضرورة.

يحتفظ المحرك ببيانات موجزة عالمية:
- Region IDs and bounds.
- Region adjacency/connectivity.
- Acoustic Space / Portal references.
- Static bake handles and revision hashes.
- Summary material and medium information.
- Activity and streaming state.
- Event-routing metadata.

أما البيانات التفصيلية فيمكن أن تكون منفصلة أو مخزنة في chunks/sidecar packages:
- probes.
- local acoustic responses.
- fine geometry acceleration data.
- detailed material regions.
- dynamic entity component arrays.
- high-fidelity propagation caches.

### 3.2 Do not attach full audio state to every coordinate

لا نضع كل الخصائص الصوتية داخل كل vertex أو voxel أو إحداثية. ذلك يكرر البيانات ويزيد حجم الذاكرة ويربط الدقة الصوتية بدقة الرسم/الهندسة بلا حاجة.

الأفضل:
- region descriptors وspace/portal graph.
- material IDs مع profiles قابلة للمشاركة.
- probes تكيفية داخل الفراغات.
- cells للبحث أو التخزين المؤقت عند الحاجة.
- sparse event records لا تمثل كل نقطة في العالم.

### 3.3 On-demand loading

عند تحميل الخريطة لا نحتاج إلى تحميل كل البيانات التفصيلية لكل المناطق إلى RAM.

نحمل:
1. Global region/portal index.
2. خريطة revisions والملفات الصوتية المخبوزة.
3. ملخصات تكفي لتوجيه الأحداث والاستعلامات.
4. البيانات التفصيلية للمناطق النشطة أو المطلوب منها حل صوتي أدق.

يتم تحميل chunks الصوتية بالتوازي مع Streaming العالم، وتفريغ التفاصيل غير المطلوبة عندما تسمح حالة المحاكاة بذلك.

**Important:** تفريغ البيانات التفصيلية لا يعني حذف وجود المنطقة أو عزلها عن العالم. تظل هناك بيانات موجزة كافية لمعرفة اتصالها وتوجيه أحداث صوتية إليها، أو لإيقاظها إذا وصلها حدث مهم.

---

## 4. Three independent notions of visibility and activity

يجب ألا نخلط بين:

1. **Visual visibility:** هل يظهر الشيء على الشاشة/داخل frustum؟ هذه مسألة rendering.
2. **Player audibility:** هل يصل الصوت إلى مستمع اللاعب بمستوى وخصائص يسمحان بسماعه؟ هذه مسألة audio output.
3. **World relevance / simulation activity:** هل الحدث مهم لكيانات العالم أو يؤثر في حالة منطقة؟ هذه مسألة world simulation.

قد يكون الحدث غير مرئي وغير مسموع للاعب، لكنه مهم لسلوك مخلوق بعيد. لذلك لا يجوز إسقاطه لمجرد أن المنطقة خارج الكاميرا.

وفي المقابل لا يعني ذلك تفعيل كل AI update أو DSP لكل منطقة بعيدة. يمكن استخدام مستويات محاكاة مختلفة مع إبقاء الأحداث ذات الأثر قابلة للانتقال.

---

## 5. Acoustic events as world stimuli

### 5.1 Event representation

لا نحتاج إلى إنشاء PCM waveform كامل لكل مخلوق حتى نقرر من الذي سمع حدثاً. يمكن إنشاء سجل حدث مضغوط يمثل خصائص المصدر والحدث وانتشاره المتوقع.

### 5.1.1 Stimulus modality

يجب ألا نفترض أن كل اضطراب بيئي يصل إلى المخلوق عبر الهواء. قد تنتج الحفارة أو الطرق أو انهيار الصخور أكثر من نوع من المثيرات:

- **Airborne sound:** موجات ضغط في الهواء.
- **Waterborne sound:** موجات صوتية تنتقل في الماء.
- **Ground-borne vibration:** اهتزازات تنتقل عبر التربة أو الصخور.
- **Structure-borne vibration:** اهتزاز ينتقل عبر جسم صلب أو منشأة.
- **Contact / local mechanical stimulus:** اهتزاز أو صدمة تنتقل عبر التلامس المباشر.

هذه وسائط فيزيائية مختلفة، وقد تحتاج إلى نماذج انتشار وخصائص مواد وسرعات وتأخيرات مختلفة. لا ينبغي تمثيل اهتزاز الأرض على أنه مجرد صوت هوائي منخفض التردد.

يمكن أن يمتلك الكائن HearingProfile للسمع الهوائي/المائي، وVibrationSensitivity أو MechanosensoryProfile منفصلاً لاستقبال الاهتزازات. يحدد AI كيفية دمج هذه المدخلات سلوكياً. لا نقرر مسبقاً أن كل أنواع المخلوقات تمتلك كل الحواس.

حقول مفاهيمية:
- Event ID / sequence.
- Event type/category.
- Source entity ID or source descriptor.
- Origin position and region/space ID.
- Emission timestamp.
- Reference level / intensity model.
- Frequency-band energy summary.
- Duration or event envelope.
- Source directivity/profile.
- Medium and geometry revision.
- Propagation quality/confidence.
- Optional vibration/structural stimulus descriptor.

هذا سجل إدراك/انتشار. ليس ملف الصوت نفسه.

### 5.2 Examples

- Gunshot.
- Footsteps.
- Digging / drilling.
- Rockfall / cave-in.
- Explosion.
- Creature roar / call.
- Heavy body movement.
- Vehicle/engine.
- Water impact.
- Weather and environmental disturbance.

يمكن أن يصدر الحدث من منطقة لا يوجد فيها اللاعب. يظل موجوداً ويؤثر في الكيانات التي يستطيع الوصول إليها وفق النموذج.

### 5.3 Propagation and travel time

لا نفترض أن الحدث يصل إلى كل المناطق فوراً. يمكن أن يحمل الحدث أو مشتقاته:
- estimated propagation delay.
- arrival window.
- attenuation by frequency band.
- occlusion/transmission estimate.
- portal route or route summary.
- uncertainty/confidence.

يمكن تنفيذ انتشار مبسط كـ event wavefront عبر region/portal graph بدلاً من تشغيل موجة رقمية كاملة لكل حدث.

يجب مراعاة أن الأحداث المتتالية قد تُدمج أو تُلخص عندما يكون ذلك آمناً، مع الاحتفاظ بالأحداث التي تميزها المخلوقات أو تحتاجها اللعبة.

---

## 6. Separate AI perception from player audio output

هذه قاعدة معمارية أساسية.

### 6.1 World perception path

1. يصدر مصدر حدثاً.
2. يسجل Acoustic Event System الحدث.
3. يقدّر Propagation System وصوله عبر المنطقة/الفراغ/الفتحات والمواد.
4. يستلم Hearing/Perception System لدى الكائن Stimulus مناسباً.
5. يقارن AI الحدث مع HearingProfile والضوضاء والعتبة والذاكرة.
6. يقرر AI ما إذا كان الحدث قابلاً للكشف أو التمييز أو التعرف.
7. يختار Gameplay/AI رد الفعل؛ ولا يفرض Audio Engine السلوك.

### 6.2 Player rendering path

بشكل مستقل:
1. يحدد Audio Engine مصدر الصوت والمستمع اللاعب.
2. يحسب/يسترجع النتيجة السمعية المكانية.
3. ينشئ أو يخلط PCM/stream المطلوب.
4. يطبق DSP والإخراج وفق إعدادات اللاعب.

إذا كان المخلوق يسمع حدثاً في منطقة بعيدة، ليس ضرورياً أن يولّد المحرك waveform للاعب أو يرسل الصوت إلى جهازه.

وإذا كان اللاعب يسمع حدثاً، لا يعني ذلك أن كل مخلوق يسمعه. قد يكون المخلوق خلف جدار أو خارج نطاق سمعه أو غير حساس للتردد المعني.

**Player volume, mute, output device and player-only DSP must never change AI hearing.**

### 6.3 Hearing profiles

قد يتضمن HearingProfile:
- sensitivity by frequency band.
- minimum detectable level.
- frequency range.
- directional sensitivity.
- masking/noise tolerance.
- temporal integration window.
- event recognition capabilities.
- optional species/individual variation.

هذه خصائص إدراك للكائن، وليست خصائص جهاز الإخراج. كما أن مجال التردد وحده لا يكفي لوصف السمع؛ يجب أن تؤخذ عتبة الكشف والحساسية داخل المجال والضوضاء ومدة الحدث في الاعتبار.

**التفصيل المعتمد للتصميم:** راجع الوثيقة 09، التي تفصل بين الانبعاث الطيفي للمصدر، وانتشار الترددات عبر البيئة، واستجابة كل مستمع، وأجهزة الاستشعار التي قد تحول إشارات غير مسموعة طبيعياً إلى خرج مفهوم للاعب. لا يجوز للجهاز أن يغير سمع المخلوقات أو فيزياء الحدث.

---

## 7. Environmental noise and acoustic ecology

لا تقتصر المحاكاة على أصوات اللاعب والمخلوقات. توجد خلفية بيئية مستمرة أو شبه مستمرة:
- الرياح.
- المطر.
- الماء.
- الحشرات.
- الطيور.
- أصوات الحياة البرية.
- الاهتزازات الأرضية أو حركات التربة عند الحاجة.

تُستخدم هذه الخلفية في:
- Audio Soundscape للاعب.
- Noise floor / masking للسمع الحيواني.
- تغيير احتمالية كشف الأصوات الضعيفة.
- التأثير في التواصل بين المخلوقات.
- تغيير سلوك المخلوقات وفق الاضطرابات.

يمكن تمثيل الخلفية كـ soundscape summaries أو field descriptors لكل Region بدلاً من محاكاة آلاف الموجات المستمرة. عند الاقتراب من مصدر مهم، يمكن رفع الدقة أو إنشاء تفاصيل صوتية أكثر.

---

## 8. Simulation LOD and sleeping regions

نحتاج إلى مستويات محاكاة مستقلة عن مستوى الرسم.

### Level 0 — Detailed active

للمناطق القريبة من اللاعب أو التي تحتوي أحداثاً مهمة:
- تحديث AI تفصيلي حسب حاجة اللعبة.
- مصادر صوتية محلية.
- Spatial audio rendering.
- Queries هندسية ضمن ميزانية.
- Perception events بتفصيل أعلى.

### Level 1 — Regional active

للمناطق البعيدة لكن النشطة:
- تحديثات AI أقل تكراراً.
- انتشار أحداث عبر region/portal graph.
- تلخيص الضوضاء والبيئة.
- معالجة perception عند وصول حدث ذي أهمية.
- عدم إنشاء PCM output للاعب ما لم يكن ضمن نطاق السماع.

### Level 2 — Dormant / coarse simulation

للمناطق قليلة الأهمية:
- حفظ حالة المخلوقات/المجموعات الأساسية.
- تسجيل أو تلخيص أحداث محدودة.
- استخدام تقديرات انتقال أكثر بساطة.
- إيقاظ النظام التفصيلي عند حدث مؤثر أو تغير مهم.
- عدم فقد الأحداث أو تغييرات الحالة التي يجب أن تستمر وفق قواعد اللعبة.

### Wake-up triggers

- وصول حدث فوق عتبة اهتمام إقليمية.
- دخول لاعب أو مخلوق نشط.
- تغير بيئي كبير.
- اتصال جديد عبر portal.
- مؤقت أو حاجة Gameplay محددة.

يجب أن تكون قواعد النوم والاستيقاظ مملوكة لنظام World Simulation، ويمكن لـ Audio/Acoustic Events تقديم أسباب تنشيط.

---

## 9. Performance strategy

- لا تبث كل sample waveform عبر العالم بغرض AI perception.
- استخدم event records مختصرة وpropagation summaries.
- اجمع الأحداث المتكررة أو المتقاربة إذا لم يؤثر الدمج في النتيجة السلوكية.
- استخدم frequency-band summaries بدلاً من تحليل كامل لكل حدث عندما يكفي ذلك.
- استخدم region/portal graph لتوجيه الأحداث.
- استخدم caches مرتبطة بـ geometry revision.
- حدد سقفاً للأحداث في الثانية ولكل Region مع سياسة أولوية موثقة.
- لا تسقط حدثاً مهماً بصمت عند تجاوز السقف؛ سجل overflow policy.
- افصل ذاكرة AI stimulus عن PCM buffers.
- حمّل التفاصيل الصوتية عند الحاجة، مع إبقاء ملخصات المنطقة متاحة لتوجيه الأحداث.
- قس تكلفة معالجة AI perception منفصلة عن تكلفة audio rendering.

---

## 10. ECS data layout candidates

هذه أمثلة تصميمية وليست C API معتمدة.

### 10.1 AcousticEmitter component

بيانات ساخنة صغيرة:
- entity handle.
- position/region reference.
- emitter profile ID.
- current event state.
- velocity or movement reference.

بيانات باردة منفصلة:
- asset references.
- detailed directivity curves.
- authored descriptions.
- advanced DSP profile references.

### 10.2 HearingProfile component

بيانات ساخنة:
- profile ID.
- active sensitivity thresholds.
- current masking summary.
- hearing state flags.

بيانات باردة:
- full spectral response.
- recognition tables.
- species/individual metadata.

### 10.3 AcousticMemory component

قد يحتوي على:
- bounded ring buffer of recent stimuli.
- last event timestamps.
- source/region handles.
- confidence and estimated direction.
- expiry/decay state.

يجب تحديد سعة الذاكرة وسياسة دمج/استبدال الأحداث لمنع نموها بلا حدود.

### 10.4 System iteration

تعالج الأنظمة arrays/chunks من المكونات المتوافقة. لا يلزم أن تحمل كل entity كل Acoustic Component؛ فقط الكيانات التي تصدر الصوت أو تستقبله أو تتفاعل معه.

---

## 11. Integration with acoustic baking and streaming

تتعاون هذه الوثيقة مع الوثيقة 07:
- baked regions/probes/portals تصف البيئة الثابتة.
- ECS holds dynamic actors and emitters.
- region manager maps entities and events to acoustic spaces.
- event propagation uses the static graph plus bounded dynamic updates.
- region streaming loads detailed data when needed.
- local geometry changes invalidate dependent acoustic data and event routes.

لا تخزن بيانات entity المتحركة داخل static bake. يمكن تخزين handles أو references إلى static regions، لكن transforms والحالات الحالية تعيش في world ECS.

---

## 12. Failure, determinism and save/load

يجب أن تكون المحاكاة قابلة للتكرار قدر الإمكان:
- sequence IDs للأحداث.
- timestamps على ساعة محاكاة موحدة.
- random seeds ثابتة في الاختبارات.
- قواعد ترتيب/دمج أحداث موثقة.
- حفظ الأحداث المؤجلة أو نتائجها عند save/load إذا كانت تؤثر في العالم.
- التحقق من entity handles وregion revisions قبل تطبيق الحدث.
- إزالة المراجع إلى كيانات أو مناطق تم تفريغها بطريقة آمنة.

إذا وصل حدث إلى منطقة غير محملة، يجب أن يستطيع النظام توجيهه إلى region summary أو تخزينه كحدث مؤجل بدلاً من فقدانه بسبب عدم وجود PCM أو بيانات render في الذاكرة.

---

## 13. Validation scenarios

1. مخلوقان يتبادلان نداءات بينما اللاعب في منطقة أخرى.
2. إطلاق نار بعيد لا يسمعه اللاعب لكنه يدفع مخلوقات قريبة من مصدره إلى التفاعل.
3. اللاعب يسمع حدثاً بينما مخلوق خلف حاجز لا يكتشفه.
4. حفارة تصدر صوتاً واهتزازاً يصلان إلى كائنات في نفق مجاور بعد تأخير مناسب.
5. عاصفة ترفع الضوضاء المحيطة وتقلل اكتشاف أصوات ضعيفة.
6. زئير مخلوق يثير استجابة في مجموعة بعيدة عبر portal graph.
7. منطقة dormant تتلقى حدثاً مهماً وتستيقظ بالحد الأدنى من البيانات.
8. منطقة بعيدة غير مرئية ولا مسموعة للاعب تستمر في تحديث حالة مخلوقات محددة.
9. يتم تفريغ التفاصيل الصوتية لمنطقة ثم يصل إليها حدث؛ لا يفقده النظام.
10. تغيير portal بالحفر يغير انتقال الأحداث اللاحقة.
11. كتم صوت اللاعب لا يغير قرارات AI.
12. مقارنة full simulation مع regional/coarse simulation لرصد أخطاء السلوك.

---

## 14. Acceptance criteria

لا يعتبر التصميم/النموذج الأولي ناجحاً إلا عندما:
- يظل World Simulation مستقلاً عن camera visibility.
- يكون Player Audio Output منفصلاً عن AI Perception.
- تنتقل الأحداث الصوتية بين المناطق حتى عند عدم وجود اللاعب فيها.
- لا يتطلب AI PCM waveform لكل مصدر ولكل عينة زمنية كي يكتشف الحدث.
- تحفظ البيانات الإقليمية الموجزة عند تفريغ التفاصيل.
- تستخدم ECS/DOD layouts قابلة للقياس والاختبار.
- لا توجد مراجع غير صالحة إلى entities أو regions بعد streaming/unload.
- تعمل مستويات المحاكاة دون فقد أحداث مؤثرة.
- لا يتسبب حدث صوتي في تحميل/تحليل الخريطة كاملة.
- تكون تكلفة الأنظمة مفصولة وقابلة للقياس عن Rendering.

---

## 15. Individual perception and attention ownership

لا ينبغي أن يحمل HearingProfile وحده كل الاختلافات بين المخلوقات. يجب أن تبقى الخصائص التالية منفصلة في World ECS/AI:
- stable individual hearing traits;
- current attention/vigilance and task load;
- habituation and novelty response;
- learned acoustic recognition and memory;
- AI interpretation and action policy.

قد يسمع فردان الإشارة الفيزيائية نفسها، لكن ينتبه أحدهما إليها ويتجاهلها الآخر. وقد ينتبه كلاهما لكن يتعرف الخبير على النداء بينما يظل المبتدئ غير متأكد. لا تسجل هذه الحالات كاختلاف في انتشار الصوت أو كفشل في الحساسية البيولوجية. التفاصيل في الوثيقة 10.

---

## 16. Event occurrence is not the same as hearing it

يجب أن تكون هناك حالة/هوية حدث عالمية واحدة، لكن عدة نتائج مختلفة بحسب مسار الانتشار والمستقبل. لا نستخدم boolean واحداً مثل `is_audible` ليصف كل الحالات.

### 16.1 World event occurrence

عندما يطلق السلاح طلقة أو ينهار جدار أو ينادي مخلوق:
- يسجل World Simulation الحدث في وقت المحاكاة ومكانه ومصدره.
- لا يشترط وجود اللاعب أو الكاميرا أو مستمع نشط في المنطقة.
- لا يشترط أن ينتج PCM أو أن يكون الحدث مسموعاً للاعب.
- يحتفظ الحدث بمعرف/sequence ID ونوعه ومرجع المصدر وبيانات الانبعاث/المثير اللازمة للانتشار.

وقوع الحدث حقيقة في العالم؛ لا يُلغى إذا لم يسمعه أي مستمع.

### 16.2 Propagation state

يمثل النظام انتقال الإشارة/المثير عبر الوسائط والفراغات مع الوقت، وقد يصل إلى مستقبلات متعددة.
- يحسب/يقدّر التوهين والتأخير والحجب والتغير الطيفي والمسار وفق دقة المحاكاة.
- لا ينشئ PCM لكل المنطقة أو لكل كائن.
- يمكن استخدام wavefront/event propagation summaries أو region/portal routes أو نتائج مخبوزة.
- لا يعني وصول الإشارة فيزيائياً أن المستقبل اكتشفها.

### 16.3 Receiver arrival and detection are per receiver

عند وصول الإشارة إلى player أو creature أو sensor، تحسب نتيجة ذلك المستقبل منفصلة:
- arrival level/spectrum/duration/direction/confidence.
- hearing or sensor sensitivity.
- local masking/noise.
- detection threshold.
- recognition/classification capability.
- attention/vigilance and learned familiarity.
- AI interpretation/action policy (للكائنات فقط).

المراحل ليست مترادفة:
- **Arrival:** إشارة تصل إلى موقع المستقبل.
- **Detection:** المستقبل يميز وجود مثير فوق حدود الكشف الخاصة به.
- **Recognition:** يستطيع تصنيف المصدر أو نوع الحدث.
- **Attention:** يخصص موارده الذهنية/الحسية للحدث.
- **Reaction:** يختار نظام AI/Gameplay الاستجابة.

قد يصل الصوت ولا يُكتشف، أو يُكتشف دون أن يُعرف مصدره، أو يُعرف ولا ينتج عنه رد فعل.

### 16.4 Player rendering is a separate presentation consumer

لا ينتج Player Audio Output إلا ما يلزم لإخراج الإشارة التي تصل إلى مستمع اللاعب. مستوى هذه الإشارة الفيزيائي/النسبي يحدد ما يمكن تقديمه سمعياً؛ ثم تأتي إعدادات العرض والـ mixer وMaster/Mute وجهاز الإخراج في طبقة العرض.

هذه الإعدادات لا تؤثر في:
- وقوع الحدث في العالم.
- انتقاله إلى مناطق أخرى.
- نتيجة الكشف لدى المخلوقات.
- حساسية المستقبلات الأخرى.

مثال: طلقة بعيدة قد تصل إلى اللاعب كصوت ضعيف وخافت، بينما يسمعها مخلوق قريب من مصدرها بمستوى أعلى بكثير. وقد يكشفها مخلوق ذو سمع حساس ولا يميزها لاعب، أو يسمع اللاعب بقاياها ولا ينتبه إليها مخلوق آخر.

### 16.5 Event storage and lifetime

لا نخزن كل حدث إلى الأبد ولا نحتفظ بكل waveform:
- أحداث قصيرة يمكن إزالتها بعد انتهاء نافذة انتشارها وعدم وجود مستهلك ينتظرها.
- أحداث لها أثر Gameplay/AI يمكن الاحتفاظ بنتيجتها أو ملخصها حتى يستهلكها النظام المعني.
- المناطق النائمة يمكنها الاحتفاظ بملخصات إقليمية/أحداث مؤجلة وفق سياسة World Simulation.
- يجب احترام simulation timestamps وsequence IDs وregion revisions ومنع تكرار الحدث أو تطبيقه مرتين.
- تحميل/تفريغ المنطقة لا يجعل الحدث العالمي المهم يختفي لمجرد غياب PCM أو render data.

---

## 17. Cooperative workers and result integration

يمكن للأنظمة الصوتية أن تنفذ مهاماً مستقلة بالتوازي، لكن التنفيذ ليس شبكة حرة بلا تنسيق:
- كل sub-engine يملك بياناته وخوارزمياته.
- scheduler يرسل له work item typed.
- النتائج تعود مع IDs/revisions/status.
- Runtime يدمج النتائج عند نقاط آمنة ويحولها إلى world stimuli أو receiver arrivals أو player-render requests.
- لا يسمح بتعديل ECS state مباشرة من worker صوتي خارج عقود World Simulation.
- لا تنتظر Audio Callback اكتمال حساب task عام.
- لا تعتمد النتيجة على ترتيب وصول workers إذا كان ذلك يغير السلوك؛ تستخدم sequence IDs ونقاط commit حتمية أو سياسة تقارب موثقة.

يمكن لنظام AI/Gameplay أن يبقى مالك قرار رد الفعل. Audio Engine يقدم معلومات وصول/مثير محسوبة ولا يصدر أوامر سلوك مباشرة.

---

## 18. Cascading physical events and causal world simulation

الأحداث العالمية ليست بالضرورة أحداثاً سمعية فقط. قد ينتج عن اضطراب جيولوجي أو ميكانيكي اهتزاز أرضي/بنيوي يصل إلى أجسام لا يوجد عندها مستمع. ويستطيع هذا الاضطراب تغيير حالة جسم إذا تجاوزت الاستجابة الفيزيائية المناسبة حدها؛ ثم ينشأ حدث ثانوي جديد.

مثال سلسلة:
- زلزال أو انهيار صخري يصدر اضطراباً أرضياً.
- تنتقل الاهتزازات خلال التربة والصخور.
- يستقبل جسم ما الاهتزاز وتقيّم World Physics مادته واستقراره وحالته.
- تنكسر شجرة أو تتحرك صخرة أو ينهار جزء من منحدر.
- يصدر الجسم الساقط أو المصطدم حدثاً جديداً بموقع وزمن وهوية مستقلين.
- ينتشر الصوت والاهتزاز الناتج، ويُقيّم لكل مستقبل.

Audio Engine لا يقرر تلف الجسم ولا يملك ECS الخاص به. يرسل تقديرات typed عن القنوات التي يحاكيها؛ ويظل World Physics/Gameplay مسؤولاً عن الانتقال الفيزيائي. ولا يجوز اعتبار رفع مستوى PCM أو تشغيل تسجيل سبباً مادياً كافياً وحده.

### 18.1 Event lineage in world data

يجب أن يحتفظ الحدث الثانوي بعلاقة سببية إلى الحدث السابق عبر parent event ID أو causal-chain ID. ويكون له event ID ووقت وموقع وحالة مصدر جديدة، كي لا يختلط صوت سقوط الشجرة بصوت الزلزال الأصلي، وكي يمكن منع التكرار واستعادة التسلسل بعد تحميل المنطقة.

### 18.2 Natural disasters are multi-channel processes

الزلزال والبركان والانهيار الثلجي والفيضان ليست أصواتاً واحدة. قد تحتوي العملية على اهتزاز أرضي، وضغط هوائي، وتكسر، وتدفق، واصطدامات. يجب أن تبقى هذه القنوات منفصلة بحسب الوسط والنموذج، ويمكن أن تنتج أحداثاً ثانوية متعاقبة.

### 18.3 No listener is required

لا يتطلب الحدث وجود لاعب أو مخلوق أو Sensor في المصدر أو في المنطقة. غياب المستقبل يعني عدم تسجيل نتيجة إدراك له، لا إلغاء الحدث أو توقف التأثير الفيزيائي. قد يسمع مستقبل لاحقاً حدثاً ثانوياً لم يسمع مسببه.

---

## 20. Creature environmental sensing and hazard response

تستهلك المخلوقات world events وpropagation fields نفسها التي يستهلكها اللاعب والأجهزة، لكن يطبق كل نوع وفرد ملفه الحسي: نطاق السمع، وحساسية الاهتزاز الأرضي/البنيوي، وقنوات الماء، والاتجاهية، والانتباه والتعوّد والخبرة.

يمكن للمخلوق التقاط موجة أو اهتزاز مبكر قبل وصول اضطراب أقوى، أو تغيير سلوكه عند تغير بيئي أو عند رصد حركة لاعب/مخلوق قريب. يجب أن تكون الإشارة موجودة فعلاً وأن تصل ضمن حدود حساسيته؛ لا يعني ذلك معرفة مؤكدة بكارثة لم تنتج أي دليل قابل للرصد. وتُفرق الوثيقة 18 بين رصد موجة مبكرة مثل P-wave وبين التنبؤ بالزلزال قبل حدوثه بفترة طويلة.

يستمد AI/Gameplay قرار التوقف أو الالتفات أو التحذير أو التحقيق أو الفرار من مثيرات الإدراك وحالة المخلوق. لا يتخذ Audio Engine القرار السلوكي.

## 21. Locomotion-derived movement stimuli

يجب أن تنشأ أصوات الخطوات والاهتزازات الناتجة عن الحركة من بيانات locomotion/physics لجميع الكيانات، وليس من الكاميرا أو الرؤية. تشمل مدخلاتها نوع الحركة والسرعة والكتلة والتلامس والسطح والحمل/المعدات عندما تؤثر فعلياً. وينتج عنها قنوات هوائية وأرضية وبنيوية/مائية بحسب النموذج.

تستهلكها المخلوقات واللاعبون والأجهزة وفق receiver profiles مستقلة. يمكن للسطح أو المطر أو الرياح أو حركة الماء إخفاء الإشارة، ولا يعني التسلل أن الانبعاث يساوي صفراً دائماً.

## 19. Multiplayer receiver state and authority

### 19.1 Shared world, separate listener profiles

يتشارك جميع اللاعبين الحدث العالمي وحالة الأجسام والسببية. أما نتيجة الوصول والكشف والتعرف والانتباه فهي لكل لاعب على حدة. لا نكرر event occurrence أو محاكاة العالم لكل لاعب؛ نعيد استخدام propagation summaries وبيانات المنطقة المشتركة ونطبق ملف كل مستقبل على موضعه وحالته.

### 19.2 Separate hearing, condition and familiarity

لكل لاعب/مخلوق طبقات استقبال مستقلة:
- stable hearing/sensor traits;
- current condition and equipment;
- local masking/noise;
- attention/vigilance;
- habituation and learned familiarity.

قد يساعد التعرض الطويل لبيئة ما في تمييز أصواتها والأنماط المعتادة والانحرافات عنها. لا يعني ذلك تلقائياً زيادة في الطاقة الواصلة أو تغيراً في عتبة السمع الفيزيائية؛ يظل التعرف المكتسب منفصلاً عن الحساسية.

### 19.3 Multiplayer authority

في التصميم المقترح، تعتمد سلطة العالم/الخادم وقوع الأحداث الفيزيائية المشتركة ونتائجها. لا يستطيع عميل منفرد تغيير حالة شجرة أو جبل عن طريق حالة العرض الصوتي المحلية. إذا كانت نتيجة إدراك اللاعب تؤثر في Gameplay، فيجب اعتمادها أو التحقق منها لدى السلطة. أما PCM والمزج وجهاز الإخراج فتبقى محلية لكل عميل.

تفاصيل العقود والاختبارات في الوثيقة 16؛ لا يوجد بروتوكول شبكة أو نظام Multiplayer منفذ حالياً.

---

**End of CRE-AUDIO-009 — Version 0.5.0**
