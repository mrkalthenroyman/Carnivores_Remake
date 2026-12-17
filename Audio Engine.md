# Carnivores Remake — Audio Engine
# Technical Design Specification

**Document ID:** CRE-AUDIO-001  
**Version:** 1.3.0 — Capability Inclusion, Scoped Activation and Demand-driven Invocation  
**Status:** Draft for review  
**Last updated:** 2026-12-17  
**Implementation language:** C (exact language standard to be selected after toolchain review)  
**Initial target:** Windows  
**Planned portability target:** Android and additional platforms  
**Architecture:** Modular · Data-driven · Geometry-aware · Physics-inspired

> هذه الوثيقة هي المرجع المعماري الرئيسي للمحرك الصوتي. وهي تصف ما نريد تصميمه وبناءه، ولا تعني أن الأنظمة المذكورة قد نُفذت بالفعل. حالة التنفيذ الفعلية محفوظة في وثيقة حالة المشروع وسجل المهام.

---

## 0. Document control

### 0.1 Purpose

تحديد الرؤية والمتطلبات والأنظمة والواجهات ومراحل العمل والاختبارات الخاصة بمحرك صوتي مستقل لمشروع Carnivores Remake، مع الحفاظ على إمكانية استخدامه مستقبلاً في مشاريع أخرى.

### 0.2 Status vocabulary

- **Proposed:** فكرة مقترحة لم تُعتمد بعد.
- **Planned:** ضمن نطاق العمل المعتمد ولم يبدأ تنفيذها.
- **In Progress:** يجري العمل عليها حالياً.
- **Blocked:** متوقفة بسبب اعتماد أو مشكلة محددة.
- **Review:** أُنجزت مسودة أو تنفيذ أولي وتحتاج إلى مراجعة.
- **Done / Verified:** اكتملت واجتازت معايير القبول والاختبارات المحددة.
- **Deferred:** مؤجلة عمداً إلى مرحلة لاحقة.
- **Cancelled:** أُلغيت مع توثيق السبب.

لا تُصنّف الميزة على أنها Done لمجرد كتابة تصورها أو إضافة اسمها إلى هذه الوثيقة.

### 0.3 Related documents

- 01 — Natural Acoustics and Simulation: تفاصيل نماذج الصوت الطبيعي.
- 02 — World Geometry and Acoustic Interface: عقد الاتصال بين هندسة العالم والمحرك الصوتي.
- 03 — Roadmap and Workflow: المراحل والمهام وإجراءات التطوير.
- 04 — Project Status and Engineering Log: الإنجازات والقرارات والملاحظات والمخاطر.
- 05 — Extended Phenomena and Sonification: المجالات الموجية خارج الصوت المعتاد وتحويل البيانات العلمية إلى صوت.
- 06 — Fractional Material Acoustics: نموذج بحثي اختياري لاستجابة المواد المسامية/الكسرية داخل هندسة ثلاثية الأبعاد.
- 07 — Acoustic Preprocessing and Baking: تحليل الخريطة مسبقاً، Acoustic Probes، البيانات الثابتة، واستعلامات التشغيل.
- 08 — ECS and Data-Oriented World Acoustics: الصوت كجزء من محاكاة العالم المستقلة عن اللاعب، والإدراك الحيواني وتدفق البيانات الإقليمي.
- 09 — Receiver Hearing and Acoustic Sensors: الانبعاث الطيفي، الانتشار المعتمد على التردد والبيئة، اختلاف سمع المستمعين، الإخفاء، وأجهزة الاستشعار الصوتية.
- 10 — Individual Perception and Cross-Modal Sensing: الاختلافات الفردية، والانتباه والتعوّد والتعلم الصوتي، وتحويل المعلومات بين الحواس، والسونار، والإدراك المكاني.
- 11 — Environmental Audio Assets and Recorded Soundscapes: الملفات البيئية المسجلة/المركبة، التحليل الفني والطيفي والزمني، المصادر الافتراضية الموزعة، المعايرة، ووسوم الأحداث الاختيارية للذكاء الاصطناعي.
- 12 — Declarative Acoustic Source Profiles, Semantic Cues and Hybrid Emitters: ملفات توصيف الانبعاث والاهتزاز والنطاق المكاني والوسوم الدلالية، مع بناء المصادر بالتسجيل أو التوليد الإجرائي أو المزج الهجين.
- 13 — Unified Acoustic Source Profile Schema and Natural Sound Generation Models: عقد بيانات موحد قابل للتحقق، والفصل بين Profile الثابت وحالة المصدر، ونماذج توليد طبيعية مختلفة للأسلحة ونداءات المخلوقات والمياه والحمم.
- 14 — Modular Capabilities, Build Configuration and Runtime Feature Selection: قاعدة مصدرية موحدة، وحدات مستقلة اختيارية، واختيار المميزات أثناء البناء والتشغيل وعلى مستوى المصدر/المنطقة.

---

## 1. Vision and design philosophy

نريد بناء محرك لا يتعامل مع الصوت على أنه ملف يُشغّل عند وقوع حالة برمجية، بل على أنه ظاهرة تنتج من مصدر، وتنتقل عبر وسط، وتتفاعل مع الأشكال والمواد والفراغات، ثم تصل إلى مستمع يمتلك موقعاً واتجاهاً وخصائص إدراك.

تُعرّف اللعبة العالم ومصادره وحركتها وأحداثه. ويحسب المحرك الصوتي النتائج وفق النماذج والبيانات العامة المتاحة له.

### 1.1 Governing principles

1. **Physics-inspired behavior:** استخدام نماذج عامة مستمدة من مبادئ الصوتيات بدلاً من قواعد صلبة لكل كهف أو نفق أو غرفة.
2. **Data-driven configuration:** فصل خصائص المواد والبيئات والمصادر ومسارات المعالجة عن الكود.
3. **Modular implementation:** أنظمة مستقلة بواجهات واضحة ومسؤوليات محددة.
4. **World-geometry integration:** استهلاك معلومات هندسة العالم والفراغات والمواد من واجهة عامة.
5. **Platform independence:** عزل المنطق الصوتي عن واجهات الأجهزة وأنظمة التشغيل.
6. **Real-time safety:** ضمان أن مسار إخراج الصوت لا ينفذ عمليات غير محدودة الزمن.
7. **Scalable fidelity:** اختيار مستوى المحاكاة بحسب المسافة والأهمية والميزانية المتاحة.
8. **Observable and testable:** إمكان قياس النتائج وتسجيلها واختبارها بصورة قابلة للتكرار.
9. **Reusable engine:** عدم ربط الأنظمة بأسماء خرائط Carnivores أو أنواع كهوف بعينها.
10. **Incremental delivery:** بناء أساس صغير صحيح ثم توسيعه بناءً على القياسات.

### 1.2 What “simulate nature” means

المقصود هو وصف الظواهر بقواعد ومعاملات عامة، لا كتابة شرط خاص لكل موقع. لا يعني ذلك إزالة كل الشروط البرمجية، ولا يعني أن المحرك سيحل معادلات الموجة الكاملة لكل نقطة في العالم. ستستخدم النواة نماذج تقريبية مناسبة للألعاب، مع إمكان إضافة أساليب أعلى دقة لاحقاً.

أمثلة:
- لا توجد حالة باسم Cave Mode تفرض صدى ثابتاً على كل كهف.
- يصف العالم شكل الفراغ، حجمه، فتحاته، أسطحه، ومواد حدوده.
- يستنتج المحرك الانعكاسات والارتداد والانتقال عبر الفتحات من تلك البيانات.
- يمكن لبيئتين مختلفتين هندسياً أن تنتجا سلوكاً مختلفاً رغم استخدام الخوارزمية نفسها.

---

## 2. Scope

### 2.1 In scope

- تشغيل الأصوات وإدارتها ومزجها.
- تحميل الموارد وفك ترميزها وإدارة ذاكرتها.
- مصادر صوتية ثابتة ومتحركة واتجاهية.
- الصوت المكاني للمستمع.
- التوهين والانتشار والحجب والانتقال عبر المواد.
- الانعكاسات والارتداد والصدى.
- تمثيل الفراغات المتصلة والفتحات والممرات.
- واجهة اختيارية لنماذج استجابة المواد المسامية والكسرية، مع إبقاء هندسة العالم ثلاثية الأبعاد.
- البيئات والأصوات الطبيعية الديناميكية.
- استخدام ملفات مسجلة/مؤلفة كمصادر افتراضية أو طبقات بيئية موزعة لا تتطلب كيانات مخلوقات فعلية.
- تحليل خصائص الملفات الفنية والطيفية والزمنية خارج مسار الزمن الحقيقي، وربطها بنماذج المصدر والانتشار والإخفاء السمعي.
- وسوم زمنية اختيارية داخل التسجيلات المركبة لتوليد Acoustic Stimuli محددة دون إنشاء Entities تلقائياً.
- الموسيقى والأحداث والمؤثرات.
- واجهة معلومات سمعية لأنظمة الذكاء الاصطناعي، مع نماذج استقبال طيفية مستقلة لكل مستمع.
- أجهزة استشعار صوتية وبصرية داخل اللعبة قادرة على التقاط الإشارات ضمن حدودها وتحويل المعلومات بين العرض السمعي والبصري/اللمسي.
- دعم الاختلافات الفردية في الانتباه والتعوّد والتعلم والتعرف على الأصوات، دون خلطها بالحساسية السمعية البيولوجية.
- دعم محاكاة أحداث صوتية عالمية مستقلة عن سماع اللاعب أو رؤيته.
- تكامل اختياري مع ECS/DOD وبيانات العالم المقسمة إلى Regions/Chunks.
- إعدادات خارجية وأدوات تشخيص واختبار.
- واجهات Backend قابلة للاستبدال.
- امتداد اختياري منفصل لتحويل البيانات والإشارات العلمية إلى صوت (Sonification)، دون خلطه بمحاكاة انتشار الصوت الميكانيكي.

### 2.2 Out of scope for the first implementation

- محاكاة موجية كاملة عالية الدقة لكل العالم وفي الزمن الحقيقي.
- محاكاة فيزيائية كاملة لكل تردد ولكل سطح.
- محرر صوتي متكامل قبل استقرار صيغ البيانات والواجهات.
- دعم جميع منصات التشغيل منذ اليوم الأول.
- إعادة إنتاج كل سلوك داخلي لمحرك Carnivores الأصلي قبل تحليل موارده.

يمكن دراسة هذه البنود كتوسعات مستقلة عندما تبررها الحاجة والقياسات.

---

## 3. System architecture

### 3.1 High-level layers

1. **Game Integration Layer:** تستقبل أحداث اللعبة وتحديثات العالم والمصادر والمستمعين.
2. **Audio API:** الواجهة العامة المستقرة بين اللعبة والمحرك.
3. **Audio Runtime:** دورة الحياة والتنسيق وإدارة الأنظمة.
4. **Audio Subsystems:** الموارد، المصادر، المزج، المكان، الصوتيات، البيئة، الموسيقى، الأحداث، DSP والتشخيص.
5. **Audio Backend Abstraction:** واجهة موحدة إلى جهاز الإخراج والمنصة.
6. **Platform Backends:** تنفيذات Windows وAndroid وغيرها.

### 3.2 Proposed subsystem boundaries

| Subsystem | Main responsibility |
|---|---|
| Audio Runtime | التهيئة، الإيقاف، التنسيق، الحالة العامة |
| Device Backend | فتح جهاز الإخراج، إعداد التدفق، الاستعادة |
| Resource Manager | الملفات، فك الترميز، التخزين المؤقت، الأعمار |
| Voice Manager | الأصوات النشطة، حالاتها وأولوياتها |
| Rendering / Mixer | مزج الأصوات وتوليد التدفق النهائي |
| Spatial Audio | الإحداثيات، الاتجاه، الحركة، توزيع القنوات |
| Acoustic Propagation | التوهين، الحجب، الانتقال، المسارات |
| Environment / Spaces | الفراغات الصوتية والفتحات والخصائص المحيطة |
| DSP / Audio Graph | المرشحات والمؤثرات وعقد المعالجة |
| Soundscape | الطبقات الطبيعية وموزعات الأصوات |
| Music | المقاطع والانتقالات والحالات الموسيقية |
| Event System | استقبال أحداث اللعبة وتوجيهها |
| AI Perception | معلومات الحدث الصوتي القابلة للاستهلاك من AI وفق خصائص سمع كل مستمع |
| Receiver / Sensor Profiles | نماذج الحساسية والعتبات الطيفية، وأجهزة التقاط الإشارات وتحويلها للاعب |
| Individual Perception | الانتباه واليقظة والتعوّد والتعلم الصوتي والذاكرة الفردية، بالتكامل مع AI/Gameplay |
| Cross-Modal Sensing | تحويل معلومات الصوت إلى عرض بصري ومعلومات الضوء إلى تمثيل صوتي/حسي وفق بيانات المستشعرات |
| World Acoustic Events | أحداث/مثيرات صوتية تنتقل عبر العالم وتؤثر في الكيانات خارج نطاق اللاعب |
| Region / Streaming Integration | ملخصات مناطق عالمية، وتحميل التفاصيل الصوتية عند الحاجة |
| Diagnostics | القياسات والسجلات والتسجيل وإظهار الحالة |
| Signal / Data Sonification (Optional) | استقبال بيانات من مجالات أخرى وتحويلها إلى صوت مع حفظ المصدر وطريقة التحويل |

هذه حدود منطقية مبدئية. لا يلزم أن يكون كل صف مكتبة مستقلة أو محركاً تنفيذياً منفصلاً. يجب تجنب تقسيم مفرط ينتج وحدات صغيرة مترابطة أكثر مما ينبغي.

### 3.3 Dependency rules

- لا يعتمد أي Backend على تفاصيل داخلية في Game Engine.
- لا يقرأ Audio Rendering الملفات أو يحلل إعدادات TOML/JSON.
- لا يستدعي Audio Callback واجهات اللعبة أو نظام الملفات.
- يتلقى Acoustic Propagation هندسة العالم عبر عقد محدد ولا يفترض صيغة تخزينها.
- لا يعرف Soundscape أسماء خرائط معينة؛ بل يستهلك خصائص العالم والبيئة.
- لا يعتمد AI Perception على مستوى صوت سماعات اللاعب أو كتم الصوت.
- لا يُسقط حدث صوتي مهم لمجرد أن مصدره أو المنطقة التي وقع فيها خارج كاميرا اللاعب أو خارج مدى إخراج صوته.
- لا تُعد Audio Rendering وAI Perception وWorld Simulation نظام رؤية واحداً؛ لكل منها معايير نشاط ودقة مستقلة.
- لا تُمرر بيانات plasma/EM/astronomical sonification إلى Acoustic Propagation على أنها موجات ميكانيكية.
- يمكن تعطيل امتدادات Sonification دون التأثير في النواة الصوتية الفيزيائية.
- تمر أوامر التحكم والبيانات بين الخيوط عبر آليات محددة وآمنة.

---

### 3.4 Modular capability and feature selection

يُطوّر المحرك من قاعدة مصدرية واحدة مقسمة إلى ملفات ووحدات ذات مسؤوليات محددة، لا من عدة محركات أو source forks، ولا من ملف C واحد ضخم.

يجب الفصل بين خمس مراحل:
1. **Source availability:** وجود كود الميزة في المستودع ليتمكن المطور من تطويره واختباره.
2. **Build inclusion:** إدخال ملفات الوحدة واعتمادياتها في نسخة معينة فقط عندما يطلبها محتوى اللعبة/أدوات تجهيزها أو يختارها المطور.
3. **Runtime registration/activation:** تهيئة الوحدة والسماح لها بالعمل في جلسة/عالم/نطاق معين.
4. **Scoped applicability:** تحقق خصائص المنطقة/الوسط/المادة/المصدر التي تجعل الميزة ذات صلة.
5. **Demand-driven invocation:** استدعاء العملية الفعلية عند وقوع حدث أو وصول استعلام يحتاج إليها، وليس لمجرد وجود الوحدة أو تفعيلها.

مثلاً، لا تحتاج لعبة أرضية بحتة إلى تضمين نماذج المحيط أو الفضاء الاختيارية في build. وإذا كانت نسخة أخرى تضم خرائط محيطية، تُضمّن القدرات المطلوبة مرة واحدة في تلك النسخة. وحتى عند وجود وحدة المحيط في البرنامج، لا تكون ذات صلة بمنطقة يابسة. ولا يستدعى مولد أو solver إلا عندما توجد حالة/حدث/استعلام يحتاجه.

يجب أن تصف ملفات العالم والمناطق والمواد والمصادر `required_capabilities` و`optional_capabilities` وخصائصها الفعلية. يراجع build pipeline مجموعة محتوى الإصدار ويحل اعتمادياته، دون شروط صلبة بأسماء خرائط أو مناطق.

بعض النماذج الثقيلة يمكن أن تنفذ في Offline Tools/Baker فقط ثم تحفظ نتائج مختزلة يستهلكها Runtime. لا نضمّن solver بحثياً في لعبة الإنتاج إذا لم تكن تحتاج إلا إلى baked lookup data.

وجود وحدة built but disabled يزيد غالباً حجم الملف التنفيذي، لكنه لا ينبغي أن ينشئ عملاً دورياً أو حجزاً كبيراً لموارد التشغيل. أما استبعادها من build فيزيل شيفرتها واعتمادياتها غير المطلوبة من الناتج. يجب قياس حجم البناء والبيانات الثابتة والذاكرة وCPU لكل configuration.

تعلن كل وحدة dependencies وconflicts وplatform support وexecution domain وruntime scope وfallback. تكون dependency graph acyclic. وتنفذ تغييرات lifecycle من Control Thread/نقاط آمنة، لا من Audio Callback. بعض الوحدات live-safe، وأخرى تتطلب إعادة إنشاء مصدر أو تحميل منطقة أو إعادة تهيئة المحرك.

التفاصيل في الوثيقة 14 — Modular Capabilities, Build Configuration and Runtime Feature Selection. لم يُعتمد build tool أو manifest النهائي ولم يُنفذ module manager بعد.

## 4. Natural acoustic simulation

التفاصيل الكاملة في الوثيقة 01. ويُلزم التصميم الأساسي بدعم الظواهر التالية على مراحل:

- Distance attenuation and spreading.
- Frequency-dependent air absorption.
- Source directivity.
- Occlusion and partial obstruction.
- Transmission through solid materials.
- Edge diffraction approximation.
- Early reflections.
- Late reverberation.
- Doppler shift for relative motion.
- Medium-dependent propagation.
- Dynamic changes caused by world geometry.

يجب تمثيل الصوت على نطاقات ترددية أو تمثيل مناسب آخر يسمح باختلاف التوهين والامتصاص والحجب حسب التردد، بدلاً من الاعتماد على معامل واحد لكل الحالات.

### 4.1 Fidelity tiers

- **Tier 0 — Basic:** تشغيل ومزج وتوهين بسيط.
- **Tier 1 — Spatial:** اتجاه ومصدر ومُستمع وتوهين مكاني.
- **Tier 2 — Geometry-aware:** حجب وانتقال ومواد وفتحات.
- **Tier 3 — Enclosure-aware:** انعكاسات وارتداد خاص بالفراغات والأنفاق.
- **Tier 4 — Advanced / Optional:** تتبع أشعة أكثر تفصيلاً أو نماذج موجية/مخبوزة عند الحاجة.

تحدد الميزانية والحدود العددية لكل مستوى بالاختبار، لا بالتخمين.

### 4.2 Extended physical domains and scientific sonification

يجب التفريق بين أربعة أصناف:
- موجات صوتية/ميكانيكية تنتشر في وسط فعلي.
- موجات أخرى تلتقطها أجهزة قياس، مثل البلازما والإشارات الكهرومغناطيسية.
- بيانات علمية غير صوتية تحوّل إلى صوت وفق mapping موثق.
- أصوات اصطناعية/فنية لا تدعي تمثيل تسجيل فيزيائي.

لا ينتقل الصوت الميكانيكي المعتاد عبر فراغ الفضاء، لكن يمكن أن تنتقل موجات ميكانيكية داخل أجواء الكواكب أو الغاز الساخن أو المواد الصلبة، كما يمكن تحويل بيانات موجات البلازما أو الاهتزازات النجمية إلى صوت.

يُدرس امتداد مستقل باسم Phenomenon and Signal Sonification (PSS) في الوثيقة 05. لا يدخل هذا الامتداد في نواة المحاكاة الأساسية ولا يؤخر محاكاة عالم Carnivores ثلاثي الأبعاد.

### 4.3 Dimensional terminology

- 0D lumped models تعني تبسيطاً لا يحل التوزيع المكاني، لا فضاءً تنتشر فيه موجة صوتية.
- 1D و2D نماذج مفيدة لقنوات أو أسطح أو مسائل مختزلة وفق افتراضاتها.
- 3D هو نموذج العالم الأساسي للمشروع.
- 2.5D أو fractional dimension يحتاج إلى تعريف دقيق؛ قد يشير إلى تقريب هندسي أو بنية fractal لوسط مسامي.
- 4D Audio التجاري غالباً يصف تحكماً مكانياً/زمنياً في مصادر صوتية، لا بعداً مكانياً رابعاً.
- تعميم معادلات الموجة إلى 5–15 بعداً ممكن رياضياً، لكنه ليس مطلباً فيزيائياً أو تنفيذياً للمشروع.
- الأبعاد السالبة ليست نموذج انتشار صوتي عملياً معتمداً، ولا تُضاف إلى World Coordinates.

المناقشة العلمية للأبعاد والمجالات والمراجع محفوظة في الوثيقة 05. أما الدعم المحدود للخصائص الكسرية للمواد داخل النموذج ثلاثي الأبعاد فمفصل في الوثيقة 06.

---

## 5. World geometry and solid-volume integration

### 5.0 Acoustic material response extensions

قد تدعم تعريفات المواد الصوتية نماذج متخصصة للمواد المسامية أو ذات البنية الكسيرية، وفق وثيقة 06. هذه النماذج لا تغيّر إحداثيات العالم أو عدد أبعاده؛ بل تؤثر في معاملات الاستجابة المادية مثل الامتصاص أو الانتقال أو المعاوقة الفعالة حسب التردد.

يجب أن يظل النموذج التقليدي هو المسار الافتراضي. لا يستخدم المحرك قيمة 2.5 عامة، ولا يقبل معامل fractal dimension إلا إذا عرّف النموذج معناه ونطاقه وطريقة معايرته. تُحسب النتائج المعقدة خارج Audio Callback، ويمكن نشر منحنيات/جداول جاهزة إلى مسار الزمن الحقيقي.

### 5.1 Design intent

يخطط المشروع لبناء عالم ثلاثي الأبعاد عميق يمكن أن يكون حجماً مادياً قابلاً للحفر والنحت، بحيث يمكن إنشاء الخنادق والكهوف والمناجم والأنفاق والممرات وتغييرها أثناء اللعب أو أثناء تحرير الخريطة.

يجب أن يكون النظام الصوتي متوافقاً مع هذا النوع من العالم من البداية، حتى لو أُضيفت واجهة الربط قبل اكتمال نظام الخرائط.

### 5.2 Separation of responsibilities

- **World / Terrain Engine:** يملك التمثيل الهندسي، المادة، الفراغات، الفتحات والتغييرات.
- **Physics / Geometry Query Layer:** يوفر اختبارات الأشعة والتصادم والاستعلام عن الأسطح والمواد عند الحاجة.
- **Audio Engine:** يطلب المعلومات الهندسية المطلوبة ويحسب النتائج الصوتية.
- **Audio does not own terrain:** لا يعيد بناء العالم ولا يفسر تنسيق ملفات الخرائط الخاص به.

### 5.3 Required geometry information

يجب أن تستطيع واجهة العالم توفير ما يلزم من:
- استعلام عن وجود سطح أو جسم بين نقطتين.
- موضع الاصطدام واتجاه السطح ومعرّف مادته.
- سمك أو طول المسار داخل المادة عند إمكان حسابه.
- نوع الوسط في نقطة أو حجم: هواء، ماء، أو وسط آخر مستقبلاً.
- فراغ أو حيز صوتي يحتوي نقطة معينة، إذا كان هذا التصنيف متاحاً.
- اتصال الفراغات ببعضها عبر فتحات أو بوابات.
- هندسة الفتحات وأبعادها ومواقعها.
- مقياس العالم ووحداته والتحويلات.
- رقم إصدار/مراجعة للهندسة.
- إشعار بالمناطق التي تغيرت بعد الحفر أو البناء.

لا يشترط أن يكشف النظام الصوتي إن كان العالم مخزناً كـ voxels أو SDF أو mesh أو مزيج منها.

### 5.4 Cave, mine and tunnel behavior

لا تُعرّف الكهوف والأنفاق كحالات مسماة في الكود. ينتج السلوك من:
- حجم الفراغ وشكله.
- طول الممر ومقطعه وتغيره.
- عدد الفتحات ومواقعها.
- اتصال الحجرات والممرات.
- خشونة السطح ومواد الحدود.
- المسافات إلى المصدر والمستمع.
- خصائص الهواء أو الوسط.
- وجود عوائق داخل الفراغ.

يمكن للنظام تكوين تمثيل للفراغات الصوتية وروابطها (Acoustic Spaces and Portals). تكون الغرفة أو الحجرة أو النفق فراغاً هندسياً أو عقدة في شبكة، وتكون الفتحة أو المدخل رابطاً ذا أبعاد وخصائص. تُستخدم هذه الشبكة لتقدير انتقال الصوت بين الحجرات وتقليل الحاجة إلى فحص كل مثلث في كل تحديث.

### 5.5 Dynamic excavation

عندما يحفر اللاعب أو تتغير هندسة العالم:
1. يرسل World Engine إشعاراً بالمنطقة المتغيرة ورقم مراجعة جديد.
2. تُعلّم الاستعلامات والنتائج المخزنة المتأثرة بأنها قديمة.
3. يُعاد تحديث اتصال الفراغات والفتحات محلياً عند الحاجة.
4. يعاد حساب أو تحديث بيانات الانعكاس والارتداد المتأثرة.
5. تُنشر نسخة بيانات صالحة جديدة إلى Audio Control / Rendering دون إيقاف مفاجئ أو تحرير مورد لا يزال قيد الاستخدام.
6. تُخفف الانتقالات بين النتائج القديمة والجديدة لتجنب النقرات أو القفزات الصوتية.

يجب ألا تفرض عملية حفر واحدة إعادة بناء التمثيل الصوتي للعالم كله إذا أمكن حصر التغيير محلياً.

### 5.6 Geometry algorithms are replaceable

يمكن لاحقاً تغيير طريقة استخراج الفراغات أو تتبع الأشعة أو تقدير الانعكاسات دون تغيير API اللعبة. تُبنى هذه الخوارزميات خلف Acoustic World Interface.

### 5.7 Acoustic preprocessing and baking

يجب ألا يعيد المحرك تحليل هندسة الخريطة كاملة مع كل حركة أو حدث صوتي. تقترح البنية خط أنابيب هجيناً موضحاً في الوثيقة 07:

1. **Build-time bake:** تحليل الهندسة الثابتة، المواد، الفراغات والفتحات، وإنشاء acoustic regions/probes واستجابات بيئية مسبقة.
2. **Map-load validation:** تحميل البيانات الجاهزة والتحقق من map hash وgeometry revision وschema/model version، بدلاً من إجراء حل صوتي ثقيل عند كل تحميل.
3. **Runtime lookup:** تحديد region/space/probes المناسبة من مواضع اللاعب والمصادر، ثم استخدام الاستيفاء والبيانات الثابتة مع استعلامات محدودة للمسارات التي تتغير.
4. **Local dynamic update:** إعادة حساب البيانات التي تأثرت بالحفر أو البناء أو الأجسام الديناميكية فقط حيث أمكن، مع إدارة dependencies والانتقال السلس إلى النتائج الجديدة.

يجب حفظ خصائص البيئة الثابتة، لا جميع النتائج المحتملة لكل زوج مصدر/مستمع. لا يمكن خبز مواقع جميع المخلوقات والأحداث المتحركة مسبقاً. كما لا يجوز استيفاء البيانات عبر جدار أو بين فضاءين غير متصلين لمجرد أن النقاط قريبة هندسياً.

يمكن استخدام Acoustic Flags لوصف البيانات المتاحة في كل region، لكنها لا تحل محل الهندسة أو خصائص المادة ولا ينبغي أن تفرض حالات صلبة باسم Cave أو Tunnel.

---

---

## 5.8 ECS/DOD and player-independent world acoustics

يمكن أن يتكامل المحرك مع بنية ECS/DOD في World Simulation، لكن لا ينبغي أن يملك Audio Engine نظام الكيانات أو سلوك AI. تُعرّف الكيانات بالمكونات، وتعالجها أنظمة متخصصة، مع فصل بيانات المصدر/السمع عن PCM وDSP.

يجب التمييز بين:
- **Visual visibility:** ما يحتاجه Renderer للرسم.
- **Player audibility:** ما يصل إلى مستمع اللاعب.
- **World simulation relevance:** ما قد يؤثر في المخلوقات أو حالة العالم.

لا يعني غياب اللاعب عن المنطقة أن الحدث لم يقع. يمكن أن تنتقل مثيرات صوتية مختصرة بين Acoustic Regions/Spaces عبر graph، وتستقبلها المخلوقات وفق Hearing Profiles، حتى لو لم ينتج المحرك PCM للاعب.

يجب أن يكون لدينا مساران مستقلان:
1. **World Stimulus Path:** حدث مصدر، تقدير انتشار وتأخير/توهين، إدراك المخلوق، ثم قرار AI/Gameplay.
2. **Player Rendering Path:** تحديد مصادر تصل إلى مستمع اللاعب، وإنتاج ومزج الصوت الفعلي.

لا يحتاج AI إلى PCM كامل كي يكتشف الحدث؛ يمكن استخدام سجل stimulus يتضمن وقت وموقع المصدر، الشدة المرجعية، ملخص الطاقة حسب نطاقات ترددية، وصف المصدر، المنطقة، وتأخير/ثقة الانتشار. يقرر AI السلوك، لا Audio Engine. ويجب التمييز في سجل الحدث بين الصوت المحمول في الهواء أو الماء وبين الاهتزازات الأرضية/البنيوية أو مثيرات التلامس؛ فقد تحتاج هذه الوسائط إلى نماذج انتشار وحواس مختلفة، ولا يجوز اختزالها كلها إلى مستوى صوت واحد.

تُحفظ تفاصيل المناطق على شكل بيانات إقليمية، ويمكن أن تبقى Global Region/Portal Index وملخصات صغيرة متاحة عند تفريغ التفاصيل. تستخدم مستويات محاكاة تفصيلية وإقليمية وخاملة، دون إسقاط الأحداث المهمة أو مساواة النشاط بوجود اللاعب.

التفاصيل في الوثيقة 08.

## 6. Audio sources, listeners and events

### 6.1 Audio source

كل مصدر يصف:
- الموقع والتحويل.
- السرعة والاتجاه عند الحاجة.
- نمط الإشعاع/الاتجاهية.
- مستوى المصدر المرجعي أو القدرة/الطاقة وفق النموذج المختار.
- بيانات الصوت أو مولد الصوت.
- نوع المشاركة المكانية: نقطة، مساحة/حجم، مجال موزع على منطقة، تسجيل حقل صوتي، أو صوت غير مكاني.
- حالة الأصل: جاف/معالج/تسجيل ميداني/غير معروف، وحالة المعايرة الرقمية/الفيزيائية.
- ملف خصائص اختياري مشتق من تحليل موجة الملف على نوافذ زمنية.
- ملف Acoustic Source Emission Profile يحدد الانبعاث الطيفي والزمني والاتجاهي، ومستوى/حالة المعايرة، وتوزيع المصدر المكاني، وقنوات الاهتزاز المستقلة.
- Semantic Cue Set اختياري يصف طبيعة الحدث (مألوف، لافت، تنبيه، تحذير، خطر محتمل وغيرها) دون فرض استجابة AI بعينها.
- مدى تشغيل أو authoring range hint عند الحاجة، مع عدم الخلط بينه وبين المدى الفعلي المحسوب للسمع.
- نمط الإنشاء: Recorded أو Procedural أو Hybrid.
- خصائص مصدر مستقلة عن إعدادات المستمع.

لا يتطلب المصدر الصوتي الافتراضي كياناً فيزيائياً أو Creature Entity. يجب ألا يمثل التسجيل البيئي المركب كنقطة واحدة ما لم يكن هذا هو التمثيل المكاني المقصود. ملف المصدر يقلل التخمين والحسابات المتكررة، لكنه لا يتجاوز حساب الانتشار أو إدراك المستمع. يبقى النموذج الإجرائي/المحاكى هو المسار الافتراضي للمصادر العالمية التي تتفاعل مع الحالة الفيزيائية، أما التسجيل فهو اختيار محتوى اختياري صريح. عقد الحقول والتحقق وأمثلة التوليد في الوثيقتين 12 و13.

### 6.2 Listener

يدعم التصميم مستمعاً واحداً في المرحلة الأولى، مع عدم منع مستمعين متعددين مستقبلاً. يتضمن:
- الموقع والاتجاه.
- السرعة.
- ملف السمع/الإدراك البيولوجي (frequency response and detection thresholds) منفصلاً عن خصائص الإخراج.
- خصائص إخراج الصوت.
- مراجع اختيارية إلى أجهزة استشعار يملكها المستمع، ولكل جهاز نطاق استجابة وحدود خاصة.

لا يكفي تصنيف المصدر بأنه مسموع أو غير مسموع بصورة عامة. تُحسب قابلية الكشف لكل مستمع وفق طيف المصدر، والانتشار الذي حدث في البيئة، وحساسية المستمع والضوضاء ومدة الإشارة. التفاصيل في الوثيقة 09.

### 6.3 Event separation

يُفصل بين:
- وقوع حدث في اللعبة.
- إنشاء مصدر أو تشغيل أصل صوتي.
- انتقال الصوت في العالم.
- وصول الصوت إلى مستمع.
- تسجيل Stimulus لأنظمة AI.

إطلاق النار، الخطوات، النداءات، الاصطدامات، انفجار أو تغير بيئي أمثلة لأحداث، وليست حالات خاصة في محرك الانتشار.

---

## 7. External data and configuration

### 7.1 Principle

تُحفظ الإعدادات والبيانات الوصفية في ملفات نصية منظمة قابلة للقراءة البشرية والتحقق الآلي. لا نعتمد على نص حر غير محدد البنية.

### 7.2 Candidate formats

- **TOML:** مرشح لإعدادات المحرك والمواد والبيئات التي يعدلها المطور يدوياً.
- **JSON:** مرشح لتبادل البيانات والأدوات والملفات التي تُولد آلياً.
- **Binary / packed assets:** احتمال لاحق للتوزيع وتحسين التحميل، وليس بديلاً عن مصدر البيانات القابل للتحرير.

لم يُحسم التنسيق النهائي بعد. يجب مقارنة سهولة التحليل في C، والتحقق، والتوافق، والأداء، والتراخيص قبل اعتماد مكتبة.

### 7.3 Data groups

أسماء مقترحة:
- Engine settings.
- Device and output settings.
- Mixer buses and routing.
- Audio asset metadata.
- Source profiles and unified AcousticSourceProfile schema.
- Procedural source generator model definitions and dynamic input bindings.
- Optional recorded/hybrid source layers.
- Acoustic material definitions.
- Environment and medium definitions.
- Propagation quality profiles.
- Reverb / impulse-response profiles.
- Soundscape definitions.
- Music state and transition definitions.
- DSP graph descriptions.
- Acoustic source emission profiles.
- Temporal emission and vibration profiles.
- Semantic cue annotations and construction-mode definitions (Recorded/Procedural/Hybrid).

هذه مجموعات بيانات مفاهيمية، ولا تعني بالضرورة ملفاً منفصلاً لكل مجموعة.

### 7.4 Configuration lifecycle

1. قراءة الملفات وتحليلها خارج Audio Callback.
2. التحقق من المخطط والإصدار والقيم والوحدات والمراجع.
3. عرض أخطاء مفهومة تتضمن الملف والمفتاح وموقع الخطأ إن أمكن.
4. تطبيق القيم الافتراضية الموثقة.
5. إنشاء snapshot غير قابل للتغيير أثناء استخدامه.
6. نشر الإعدادات الجديدة بأمان إلى خيط التحكم/الصوت.
7. دعم إعادة التحميل في وضع التطوير بعد التحقق الكامل.

إضافة قيمة أو مادة أو بيئة جديدة لا تتطلب إعادة بناء المحرك إذا كانت مدعومة مسبقاً. أما إضافة خوارزمية أو نوع DSP جديد فتتطلب تنفيذ الكود مرة واحدة ثم يمكن وصف إعداداته بالبيانات.

---

### 7.5 Build, runtime, scope and invocation configuration

يجب فصل:
- **Build Manifest:** ما الوحدات التي تدخل النسخة التنفيذية، وفق محتوى اللعبة والمنصة وأدوات الـ Offline.
- **Runtime Configuration:** أي الوحدات تُهيأ وتُفعّل في جلسة اللعبة أو العالم.
- **Scope/Content Metadata:** أين تنطبق القدرة، وعلى أي وسط أو مادة أو مصدر أو مستقبِل.
- **Invocation/Event Contract:** متى تنفذ الوحدة عملية فعلية استجابة لحدث أو استعلام.
- **Source Profiles:** أي نموذج أو وضع Recorded/Procedural/Hybrid يطلبه المصدر ضمن القدرات المتاحة.

إذا طلب المحتوى وحدة غير موجودة أو غير مفعّلة أو غير صالحة للنطاق، يفشل التحقق برسالة واضحة أو يستخدم fallback معلناً. لا يجوز التحويل الصامت إلى نموذج مختلف.

يمكن دعم build profiles مثل minimal/standard/extended/research وruntime presets مثل performance/balanced/high_fidelity. أما العمليات التي يمكن حسابها مسبقاً فتُنفذ في Offline Tools وتنتج baked assets بإصدارات واعتماديات قابلة للتحقق.

يجب ألا يعني تفعيل الوحدة أنها تُستدعى في كل إطار. يحدد كل نموذج إن كان event-driven أو query-driven أو continuous مع معدل تحديث وميزانية معلنين. تمر الأعمال الثقيلة خارج Audio Callback. راجع الوثيقة 14.

## 8. Rendering, mixing and DSP

### 8.1 Rendering responsibilities

- تشغيل مصادر PCM/decoded streams.
- إدارة أصوات متعددة.
- المزج وتوجيه الإشارات.
- ضبط الكسب والحد من clipping.
- التحويل إلى تنسيق الإخراج.
- تطبيق معالجة مكانية ومؤثرات بحسب المسار.

### 8.2 Audio Graph

يُصمم مسار معالجة قابل للتكوين من عقد مثل Source, Gain, Filter, Spatial, Reverb, Mixer, Send and Output. يجب التحقق من الأنواع والتوصيلات والدورات قبل نشر الرسم إلى خيط المعالجة.

### 8.3 DSP module contract

كل عقدة معالجة مستقبلية يجب أن تحدد:
- صيغة الإدخال والإخراج.
- عدد القنوات ومعدل العينات المدعوم.
- حالة المعالجة والذاكرة المطلوبة.
- طريقة التهيئة وإعادة الضبط.
- هل هي آمنة للزمن الحقيقي؟
- كيفية تغيير المعاملات أثناء التشغيل.
- نتائج اختبارات الصحة والأداء.

---

## 9. Resource management and audio formats

يبدأ التنفيذ بصيغة مفكوكة بسيطة يمكن التحقق منها، مثل WAV/PCM. تُدرس الصيغ المضغوطة بعد استقرار واجهة الموارد والتحميل.

المتطلبات:
- قراءة آمنة للبيانات والتحقق من الأطوال.
- فك الترميز خارج Audio Callback.
- تحميل فوري أو متدفق وفق حجم المورد واستخدامه.
- منع الاستخدام بعد التحرير.
- ميزانية ذاكرة وسياسات cache.
- مشاركة المورد بين مصادر متعددة عند الإمكان.
- التعامل مع الملفات المفقودة أو التالفة دون انهيار المحرك.
- تحليل الحاوية والـ codec والقنوات ومعدل العينات والمدة والبيانات الوصفية المدعومة.
- إنشاء Acoustic Asset Profile خارج Audio Callback يتضمن خصائص طيفية وزمنية على نوافذ عند الحاجة.
- ربط profile ببصمة المحتوى وإصدار المحلل والتحقق من توافقه عند التحميل.
- فصل مستوى الإشارة الرقمية dBFS/LUFS عن dB SPL؛ لا تُستنتج مستويات ضغط صوت فيزيائية من PCM دون سلسلة تسجيل ومعايرة موثقتين.
- حفظ channel layout وprovenance وحالة dry/wet/field recording لتجنب التوزيع المكاني أو الارتداد المكرر.

---

## 10. Soundscape and music

### 10.1 Soundscape

يبني مشهداً بيئياً من مصادر موزعة وطبقات صوتية تتأثر بالوقت والموقع والطقس وكثافة الحياة والنشاط. تُستخدم قواعد احتمالية وتوقيتات متغيرة وتوزيع مكاني، مع منع التكرار الميكانيكي أو تراكم الأصوات المزعج.

يمكن أن تأتي الطبقات من مصادر حية/افتراضية أو من تسجيلات مركبة. قد تكون طبقة الغابة ملفاً واحداً موزعاً على Region Field، ولا تنشئ طيوراً أو حشرات ككيانات World ECS. يجب تحديد ما إذا كان الأصل Point أو Area أو Region Field أو Recorded Sound Field، وما إذا كان يحتوي بالفعل على انعكاسات/معالجة مكانية. تُحلل الملفات عند الاستيراد/البناء وتُستهلك خصائصها الجاهزة في Runtime؛ لا تحليل داخل Audio Callback.

يمكن للمصمم إرفاق Acoustic Source Profile يحدد خصائص الانبعاث، والاهتزازات المحمولة في الأرض أو الهياكل، والتوقيت والتوزيع المكاني، ووسوم الحدث الدلالية. وتبقى الوسوم معلومات مساعدة للتعرف؛ لا تمثل أمراً مباشراً بالهرب أو الهجوم. يمكن إنشاء المصدر من تسجيل أو نموذج إجرائي أو أسلوب هجين يجمع طبقة مستمرة مع تفاصيل مسجلة وأحداث One-shot. انظر الوثيقة 12.

يمكن للأصل المركب أن يساهم في الخلفية الطيفية والـ Noise Floor وMasking، لكن لا ينبغي أن يولّد أحداث AI دلالية من تلقاء نفسه. يمكن إرفاق Acoustic Cue Track اختياري يحدد الفترات والأحداث التي يسمح لها بإصدار Stimuli، من دون إنشاء كائنات حقيقية. انظر الوثيقة 11.

### 10.2 Music

يدير المقاطع والحلقات والانتقالات والمزج التدريجي والحالات الموسيقية. يجب أن يبقى مستقلاً عن Soundscape مع إمكانية المزج بينهما.

---

## 11. AI acoustic perception

يجب توفير مسار إدراك منفصل عن سماع اللاعب.

لكل Stimulus يمكن توفير:
- هوية الحدث ومصدره.
- موقع المصدر ووقت الحدث.
- مستوى المصدر المرجعي وخصائصه الطيفية.
- تقدير التوهين أو مستوى الوصول عند المستمع.
- تقدير الحجب أو الثقة في المسار.
- اتجاه الوصول وزمن الوصول التقريبي عند توفره.
- معلومات عن الوسط والفراغات التي مر بها الصوت.

يطبق AI عتبات السمع والتمييز والذاكرة والحالة السلوكية الخاصة بالكائن. لا يتحكم Master Volume أو Mute أو جهاز إخراج اللاعب في إدراك المخلوقات.

يجب توحيد نماذج الانتشار الأساسية حتى لا يسمع اللاعب صوتاً ينتقل بطريقة، بينما يتلقى AI معلومة غير متسقة معها. ويجوز أن تكون دقة مسار AI مختلفة لأسباب الأداء، بشرط توثيق التقريب.

لا توجد قيمة عامة واحدة مثل `isAudible` تصلح لكل العالم. قد يدرك اللاعب حدثاً ولا يدركه مخلوق، أو يدركه المخلوق ولا يسمعه اللاعب، أو لا يدركه أي منهما. يجب أن تتضمن ملفات الاستقبال الحساسية والعتبات حسب التردد والمدة والاتجاه والإخفاء السمعي بقدر ما تسمح به دقة المحاكاة. كما يجب تمثيل ضوضاء البيئة واستجابة المواد والوسط بطريقة تسمح بتغير الطيف الواصل محلياً.

يمكن للاعب استخدام أجهزة قياس/استشعار صوتية تلتقط نطاقات لا يسمعها طبيعياً أو إشارات بعيدة وضعيفة. هذه الأجهزة مستقبلات محدودة لها نطاق وحساسية وضوضاء ذاتية ومجال ديناميكي واتجاهية. يجوز لها تحويل الإشارة الملتقطة إلى صوت اصطناعي أو عرض مرئي/لمسي، لكن هذا التحويل لا يغير الانبعاث أو انتشار العالم أو سمع المخلوقات. التفاصيل والمعايير في الوثيقة 09. أما الاختلافات الفردية والانتباه والتعوّد والتعلم والتحويل بين الحواس فمفصلة في الوثيقة 10. ولا تنتج التسجيلات البيئية المركبة Stimuli دلالية تلقائياً؛ لا يصدر AI إلا عن أحداث معلّمة/موثقة أو مصادر محاكاة مستقلة. تفاصيل Asset Analysis وCue Tracks في الوثيقة 11.

يمكن للمصدر أن يحمل Semantic Cue Tags مثل warning أو danger أو distress، لكن لا يصبح الوسم معروفاً للمخلوق إلا بعد كشف الإشارة والتعرف عليها وفق قدراته وخبرته وسياقه. ولا يفرض الوسم استجابة موحدة على جميع أفراد النوع. كما يتيح Source Profile وصف الاهتزاز الأرضي والبنيوي والتلامسي بصورة مستقلة عن الصوت الهوائي. انظر الوثيقة 12.

---

## 12. Concurrency and real-time constraints

المسارات المقترحة:
- Game Thread.
- Audio Control Thread.
- Audio Rendering Thread / device callback.
- Resource Loading Workers.
- Optional geometry/acoustic workers.

قواعد أساسية:
- لا تحليل ملفات أو عمليات نظام ملفات داخل Audio Callback.
- لا تخصيص أو تحرير ذاكرة غير محدود داخل Audio Callback.
- لا انتظار على mutex أو قفل قد يعرقل callback.
- نقل الأوامر عبر queues محددة السعة وآمنة وفق نموذج المنتج/المستهلك.
- نشر snapshots ثابتة أو بيانات ذات عمر مضمون.
- تحديد ملكية كل مورد ومتى يسمح بتحريره.
- حسابات الهندسة المكلفة تتم خارج مسار إخراج العينات.
- أي نتيجة متأخرة يجب أن تحمل revision/version حتى لا تطبق على عالم أحدث منها.

تُحدد تفاصيل lock-free وmemory reclamation بعد تصميم الواجهات وقياس الحمل؛ لا نضيف تعقيداً متقدماً قبل الحاجة.

---

## 13. Platform and backend strategy

تُعرّف واجهة Backend عمليات فتح/إغلاق الجهاز، تهيئة التدفق، طلب/تسليم المخازن، التعامل مع التوقف وفقد الجهاز، وقراءة خصائص الجهاز. يبقى محرك المزج والمعالجة الداخلية منفصلاً عنها.

Windows هو هدف الاختبار الأول. يختار API المناسب بعد مقارنة المتطلبات والقيود. Android هدف نقل لاحق بواجهة مستقلة. لا تُثبت أسماء المكتبات أو API قبل اختبار الترخيص والدعم والأداء والتوافق.

---

## 14. Diagnostics and developer tools

مطلوب على المدى المتوسط:
- عداد الأصوات النشطة والحد الأعلى.
- عرض مصادر الصوت ومواقعها.
- عرض مسار المصدر إلى المستمع.
- إظهار المواد والعوائق والفتحات المؤثرة.
- إظهار الفراغ الصوتي والروابط الحالية.
- عرض مستوى الإشارة والـ clipping.
- زمن تحديث المحاكاة ووقت Audio Callback.
- Buffer underruns.
- استخدام الذاكرة والموارد المتدفقة.
- سجل أخطاء إعدادات الملفات والموارد.
- تسجيل صوت الخرج وبيانات القياس الموافقة له.
- Offline deterministic render للاختبارات.
- Asset analyzer: format/channel metadata, windowed spectral/temporal summaries, calibration/provenance state, and profile version/hash.

---

## 15. Quality, performance and fallback

يجب توفير ملفات جودة قابلة للتعديل، لكن القيم الافتراضية النهائية لا تعتمد قبل القياس.

المعاملات التي ستُدرس:
- Sample rate and output channel layout.
- Internal sample format.
- Callback/buffer size.
- Maximum voices and virtualization policy.
- Spatial processing quality.
- Geometry query budget.
- Acoustic update frequency.
- Reflection and reverb quality.
- Streaming and memory budget.
- Mobile power and thermal budget.

يجب أن يحتوي كل مستوى محاكاة متقدم على fallback صالح عند تجاوز الميزانية. يجب أن يحافظ fallback على الاتساق ولا يسبب قفزات أو انقطاعات مسموعة.

---

## 16. Testing and acceptance

### 16.1 Unit and integration tests

- PCM decoding and integrity.
- Gain and mixing accuracy.
- Clipping and numeric limits.
- Distance attenuation curves.
- Directionality and listener transforms.
- Material absorption/transmission lookup.
- Occlusion and portal queries.
- Reflection / reverb parameter validation.
- Dynamic geometry invalidation.
- Snapshot lifetime and concurrency.
- Resource lifetime and cache eviction.
- Configuration schema and error reporting.
- Device loss and recovery.
- AI stimulus independence from output volume.
- Receiver-specific spectral detection thresholds and hearing response curves.
- Different player/creature detection results for the same source event.
- Frequency-dependent masking and environmental transmission.
- Sensor bandwidth/noise-floor limits and inaudible-signal translation.
- Device independence from world emission and creature hearing.
- Stable individual hearing traits tested independently from attention/habituation/learning.
- Same-species individuals with different attention and learned acoustic familiarity.
- Habituation to stable background sounds and renewed attention to novel deviations.
- Passive acoustic localization versus active echolocation/sonar, including emitted-pulse exposure.
- Acoustic-to-visual overlays with uncertainty under low visibility.
- Optical-to-audio sonification limited by captured optical data.
- Sonar failure in the absence of a sound-transmitting medium or useful echoes.
- Pre-authored source profiles avoid repeated runtime inference without bypassing propagation.
- Semantic labels do not force identical reactions across species or individuals.
- Ground/structure/contact vibration is processed separately from airborne sound.
- Recorded, procedural and hybrid source modes produce consistent receiver/propagation contracts.
- A large volcanic flow can use distributed procedural ambience with recorded detail events; a small localized feature can use recorded assets alone.
- Authoring range hints do not become unjustified hard acoustic cutoffs.
- A procedural river/flow sound changes with flow and bubble/impact state rather than using one universal water loop.
- Creature calls use anatomy-informed source/filter or other suitable vocal models, not random pitch changes alone.
- Volcanic/lava sound is decomposed into gas/jet, bubble, impact, fracture and vibration mechanisms only when those states are modeled.
- Ambient recorded soundscape with no creature entities, using a distributed region field.
- File analysis retains per-window transients and spectral changes.
- Uncalibrated PCM never becomes absolute SPL by inference.
- Wet/field recordings avoid unintended double reverberation or false point-source localization.
- Optional cue annotations generate correctly timed stimuli without automatic entity creation.

### 16.2 Acoustic reference scenes

إنشاء مشاهد اختبار معيارية قابلة لإعادة التوليد:
- مصدر ومستمع في فضاء مفتوح.
- مصدر خلف جدار بمادة معروفة.
- مصدر في حجرة ذات فتحة واحدة.
- ممر طويل مستقيم.
- ممر يتسع ويضيق.
- حجرتان متصلتان بباب/فتحة.
- كهف ذو عدة حجرات وممرات.
- مصدر ومستمع على جانبي كتلة صلبة.
- تغيير هندسة أثناء تشغيل الصوت.

تستخدم المشاهد للتحقق من السلوك والاتجاهات العامة، ولا تدعي دقة مخبرية قبل مقارنتها بمراجع صوتية مناسبة.

### 16.3 Definition of done

لا تعتبر ميزة مكتملة حتى:
- توثّق واجهتها ومسؤولياتها.
- تُنفذ وتبنى على الإعدادات المستهدفة.
- تجتاز اختبارات الوحدة والتكامل الملائمة.
- تُختبر حالات الخطأ والحدود.
- تُراجع آثارها على الأداء والذاكرة.
- تسجل نتائج الاختبار وطريقة إعادة إنتاجها.
- يتم تحديث سجل المهام والوثائق.

---

## 17. Development phases

التفاصيل وحالة كل مهمة في الوثيقة 03 و04.

- Phase 0: Research, requirements, Carnivores asset audit.
- Phase 1: API contracts, runtime skeleton, backend proof of concept.
- Phase 2: Resource loading, decoding, voices.
- Phase 3: Rendering, mixer, buses, priorities.
- Phase 4: Spatial audio and listener.
- Phase 5: Geometry adapter and acoustic propagation.
- Phase 6: Acoustic spaces, portals, caves and tunnels.
- Phase 7: Soundscape and music.
- Phase 8: DSP graph and advanced effects.
- Phase 9: AI perception and full game integration.
- Phase 10: Diagnostics, performance, Windows validation and Android port.
- Supporting systems: ECS/DOD region data, world acoustic events, creature hearing and player-independent perception (document 08).
- Supporting receiver model: frequency-dependent listener profiles, environmental masking and bounded player acoustic sensors (document 09).
- Supporting individual/cross-modal model: attention, vigilance, habituation, acoustic learning, sensory remapping, passive localization and active sonar (document 10).
- Supporting environmental asset model: recorded/virtual soundscape sources, offline analysis, calibration/provenance, regional fields and optional AI cue tracks (document 11).
- Supporting declarative source and hybrid-emission model: emission profiles, semantic cues, vibration modalities and recorded/procedural/hybrid construction (document 12).
- Supporting unified profile schema and natural source synthesis models for transient, vocal, liquid-flow and volcanic sources (document 13).
- Supporting bake pipeline: offline map analysis, probe generation, package validation, runtime lookup and local invalidation (details in document 07).

المراحل قابلة للتعديل بناءً على نتائج البحث والنماذج الأولية، لكن أي تغيير في الترتيب يجب أن يسجل مع السبب.

---

## 18. Current project truth

عند إنشاء هذه النسخة من الوثيقة، الموجود في المستودع هو مسودة تصميم سابقة وملف README مختصر. لا يوجد في شجرة الملفات التي تمت مراجعتها تنفيذ فعلي للمحرك أو اختبارات أو واجهات C موثقة.

لذلك:
- **Completed:** مراجعة محتويات المستودع الحالية وتحديد نقطة البداية.
- **In Progress:** تأسيس مجموعة الوثائق المعمارية والإدارية.
- **Not Started:** تنفيذ Audio Runtime أو أي subsystem.
- **Not Verified:** اختيار Backend أو تنسيق الإعدادات أو خوارزميات المحاكاة النهائية.

يجب تعديل هذا القسم مع كل تقدم فعلي موثق.

---

## 19. Change control

كل إضافة أو تعديل مهم يسجل في Project Status and Engineering Log مع:
- رقم قرار أو مهمة.
- التاريخ.
- المشكلة أو الحاجة.
- البدائل التي دُرست.
- القرار المتخذ وسببه.
- الأنظمة والوثائق المتأثرة.
- حالة التنفيذ والاختبار.

لا تحذف فرضية أو ملاحظة بحثية لمجرد أنها لم تثبت؛ انقلها إلى سجل الفرضيات مع الأدلة والحالة.

---

**End of CRE-AUDIO-001 — Version 1.3.0**
