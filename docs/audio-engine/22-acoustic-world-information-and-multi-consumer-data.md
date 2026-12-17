# Acoustic World Information and Multi-Consumer Data Architecture

**Document ID:** CRE-AUDIO-023  
**Version:** 0.1.0  
**Status:** Proposed architecture / workstream consolidation  
**Last updated:** 2026-12-18  
**Parent:** Audio Engine — Technical Design Specification  
**Related:** Documents 07, 08, 09, 10, 15, 16, 17, 18, 19, 20, 21

> تجمع هذه الوثيقة الرؤية التي تربط الصوتيات ومحاكاة العالم والبيانات التي تنتجها وتستهلكها الخريطة والمطور واللاعب والمخلوقات. المحرك الصوتي ليس مالكاً لكل حقائق العالم، لكنه يوفر طبقة مهمة من الإشارات والانتشار والملاحظات والملخصات التي تصبح معلومات مفيدة لأنظمة متعددة. هذه وثيقة معمارية تخطيطية وليست دليلاً على التنفيذ.

---

## 1. Core idea: acoustic simulation is also a world-information source

لم يعد دور الصوت في هذا المشروع مقتصراً على تشغيل مؤثر عند إطلاق سلاح أو نداء مخلوق. الحدث الصوتي يبدأ من مصدر داخل العالم، وينتقل عبر وسط ومواد وهندسة، وقد يصل إلى بعض المستقبلات دون غيرها. وقد يترافق مع اهتزاز أرضي أو بنيوي أو تماس ميكانيكي، أو يكون دليلاً يساعد على تفسير تغير بيئي. ثم يمكن أن تُحفظ أجزاء من هذه التجربة في تاريخ العالم أو ذاكرة مستقبل فردي أو سجلات التحقيق.

بذلك تصبح بيانات الانبعاث والانتشار والوصول والكشف والذاكرة والنتائج السببية **معلومات قابلة لإعادة الاستخدام**، وليست مجرد معاملات داخل Mixer أو ملفات صوتية مؤقتة.

ومع ذلك لا يتحول Audio Engine إلى World Engine أو Physics Engine. تبقى ملكية الحقيقة الفيزيائية لدى النظام الذي يحاكيها، وملكية القرار والسلوك لدى AI/Gameplay. قيمة المحرك تأتي من توفير الإشارات والحقول والاستعلامات والنتائج السمعية والاهتزازية المتسقة التي يمكن لهذه الأنظمة وغيرها أن تعيد استخدامها.

## 2. One shared world, distinct information products

يجب التمييز بين مصدر البيانات وبين وجهات الاستفادة منها. لا ننسخ محاكاة العالم إلى كل مستهلك، ولا نمنح جميع المستهلكين نفس المعرفة.

### 2.1 World map and content pipeline

تستفيد الخريطة وأدوات إعداد المناطق من:
- Geometry/material/space/portal metadata التي تحدد الوسط وحدود الانتشار.
- Acoustic bake results مثل summaries/probes/sparse propagation fields.
- ملفات المصادر والانبعاثات، والخصائص الاتجاهية والطيفية والزمنية.
- قواعد applicability/capabilities التي تحدد الأنظمة المطلوبة في كل عالم أو منطقة.
- dynamic revisions الناتجة عن الحفر أو الكسر أو تغير الماء/الثلج أو سقوط الأجسام.

تستخدم أدوات الخريطة هذه المعلومات لتصميم المناطق ومراجعة سلوكها الصوتي والفيزيائي والتحقق من توافق البيانات. لا يعني ذلك أن Audio يغير هندسة الخريطة من تلقاء نفسه؛ World Geometry/Physics يملك التحولات الفعلية، بينما يستهلك Audio بياناتها ويقدم نتائج الانتشار التي يمكن للأدوات استخدامها.

### 2.2 World simulation and environment

تستفيد World/Environment/Physics من الانبعاثات والحقول والنتائج ذات الصلة عندما تكون هناك آلية coupling معلنة:
- ضغط صوتي محمول في وسط.
- اهتزاز أرضي أو بنيوي.
- تماس أو حمل ميكانيكي ناتج من حركة/اصطدام.
- وصول موجات أو تغيرات يمكن لمجسّات البيئة التقاطها.

يجب ألا يستنتج النظام القوة الفيزيائية من PCM أو Mixer gain. ولا يملك Audio قرار كسر شجرة أو انهيار منحدر؛ يرسل تقديراً typed إلى مالك الفيزياء، الذي يقرر وفق الكتلة والهندسة والمادة والحمل والحدود المعتمدة.

### 2.3 Developer and research tools

تستهلك أدوات المطور سجلات العالم والانتشار والملاحظات والقرارات لتفسير:
- أين وقع الحدث وكيف انتشر.
- أي المستقبلات استطاعت اكتشافه وأيها لم تستطع.
- كيف تغيرت حالة المنطقة بمرور الوقت.
- ما الأدلة التي دعمت تفسيراً سببياً أو ناقضته.
- لماذا اختار AI سلوكاً محدداً وما البيانات والسياسة التي استخدمها.

يمكن لأدوات المطور فحص بيانات authoritative وdecision provenance المسجلة، لكن لا يجب اختلاق سبب غير موجود في السجلات أو تقديم إعادة تشغيل حتمية عند غياب snapshot/seed/versions اللازمة.

### 2.4 Player and equipment

يستهلك اللاعب ما وصل إلى حواسه وما استطاعت أدواته قياسه:
- الصوت المسموع فعلياً وفق موقعه وقدراته وحالته.
- أجهزة تقيس الاهتزاز أو الغاز أو التربة أو غيرها ضمن نطاقها.
- آثار العالم التي يراها أو يفحصها.
- سجلات وتجارب اكتشفها بنفسه.
- تقديرات وفرضيات مشتقة مع عدم يقين واضح.

لا يتلقى اللاعب تلقائياً event graph الكامل أو سبباً لا يستطيع ملاحظته. يمكنه تكوين فرضيات خاطئة ثم تعديلها عند العثور على أدلة جديدة.

### 2.5 Creatures and other receivers

تستهلك المخلوقات القنوات التي تسمح بها ملفاتها الحسية ومواقعها وحالاتها:
- قد تسمع الإشارة الهوائية أو لا تسمعها.
- قد تلتقط اهتزازاً أرضياً دون سماع الصوت.
- قد تكتشف الإشارة ثم لا تنتبه إليها.
- قد تتذكر نمطاً دون معرفة مصدره.
- قد تلاحظ سلوك أفراد آخرين دون أن تختبر الحدث الأصلي.
- قد تتخذ قرارات مختلفة عن أفراد النوع نفسه.

كل مخلوق يملك observation/memory/decision history خاصاً به. لا يتحول حدث العالم إلى ذاكرة جماعية تلقائية.

## 3. The information chain

البيانات ليست كلها من النوع نفسه، ويجب الحفاظ على حدودها:

1. **World facts:** الحالة الفيزيائية authoritative التي يملكها World/Environment/Physics.
2. **World events:** الانتقالات الفعلية ذات الهوية والزمن والموقع والعلاقات السببية.
3. **Source emissions:** وصف الإشارات التي أنتجها الحدث، بما فيها الصوت والقنوات الميكانيكية المعلنة.
4. **Propagation fields/queries:** تقديرات الانتشار والوصول عبر الأوساط والمواد والهندسة.
5. **Receiver observations:** ما التقطه مستقبل محدد بالفعل، مع جودة الإشارة وعدم اليقين.
6. **Individual memory:** ما تم ترميزه والاحتفاظ به من تجربة ذلك المستقبل.
7. **AI decision provenance:** العوامل الموثقة التي أثرت في قرار فردي.
8. **Investigator evidence and hypotheses:** نتائج مشتقة من الأدلة التي يحق لمستهلك معين الاطلاع عليها.
9. **Presentation/rendering:** طريقة عرض النتيجة للاعب أو تشغيلها أو إظهارها في أدوات المطور.

كل طبقة تشير إلى أصلها ومراجعها الزمنية وإصداراتها. لا يجوز أن تتحول ملاحظة مستقبل إلى world fact، ولا أن تصبح فرضية اللاعب حقيقة فيزياء، ولا أن تكشف وسوم المصدر الداخلية للمخلوق ما لم يدركها.

## 4. Time and persistent world history

لا يتطلب وقوع حدث وجود لاعب أو كاميرا أو مستمع. قد تحدث أحداث في منطقة غير محملة، وقد لا يعود اللاعب إليها إلا بعد ساعات أو أيام. عند العودة، تُستأنف المحاكاة من الحالة المستمرة وتُطبق التغيرات المستحقة وفق temporal simulation/LOD policy، ولا يعاد تشغيل الأصوات الماضية لمجرد تحميل المنطقة.

يجب أن نميز بين:
- **Persistent world state:** الحالة الحالية للتربة والماء والمواد والأجسام والغازات وغيرها.
- **Persistent event history:** الأحداث المهمة وعلاقاتها السببية وآثارها.
- **Acoustic/propagation summaries:** المعلومات المجهزة أو الملخصات اللازمة للاستعلامات المستقبلية والتحقيق.
- **Receiver-local history:** ملاحظات وذكريات كل لاعب أو مخلوق.
- **Transient runtime data:** buffers وvoices وqueries قصيرة العمر التي لا يلزم حفظها بعد انتهاء استخدامها.

المدة وحدها لا تحدد مقدار التغير. قد تتغير منطقة في يوم بسبب تفاعلات متعددة، بينما لا يحدث تغير مرئي في منطقة أخرى خلال عشرة أيام. العالم يتطور وفق الحالة والعمليات الفعلية، وليس وفق مؤقت غياب اللاعب.

## 5. Information reuse without duplicated simulation

كل مستهلك يعيد استخدام المصدر authoritative وhandles/snapshots/indices/revisions. يجوز أن ينشئ observations أو estimates أو feature summaries أو hypotheses مشتقة، لكن يجب أن تكون:
- مرتبطة بالمصدر والزمن والموقع/النطاق.
- ذات وحدة وجودة وثقة وعدم يقين واضحة.
- محدودة العمر أو السعة عند عدم الحاجة إلى حفظ دائم.
- غير قادرة على تعديل الحقيقة الفيزيائية مباشرة.
- قابلة للإبطال أو التحديث عند تغير revision المعتمد.
- مميزة عن البيانات التي تمثل world facts.

يجب أن تبقى أدوات اللاعب والمخلوقات والخريطة والمطور مستهلكين لبيانات مشتركة، لا مالكين لنسخ مستقلة من المحاكاة.

## 6. Emergence and investigative uncertainty

يسمح هذا التصميم بأن تؤدي سلسلة عادية إلى تغير غير متوقع:
- نداء مخلوق يؤثر في انتباه بعض أفراد القطيع.
- يستجيب عدد منهم بالركض، بينما يتجاهل آخرون الصوت.
- يغير الركض حملهم واهتزازاتهم على أرض ضعيفة.
- تبدأ طبقة الثلج بالانهيار.
- ينتج الانهيار أصواتاً واهتزازات وأضراراً وفتحات جديدة.
- تصل النتائج إلى مستقبلات مختلفة، ويكوّن كل منها معرفة مختلفة.

لا يلزم أن يكون كل رابط في هذه السلسلة صحيحاً في كل مرة. وقد يكون اللاعب شاهداً على الطلقة والانهيار فقط، فيظن أن الطلقة السبب. ينبغي أن يساعد نظام التحقيق على اختبار الفرضية وليس إخبار اللاعب بحقيقة لم يكتشفها.

قد تكون السلسلة السببية معروفة بالكامل للمحاكي، أو معروفة جزئياً، أو غير محسومة بسبب نموذج تقريبي أو سجل ناقص. يجب تمثيل هذه الحالات كما هي.

## 7. Data ownership and boundaries

| Data / decision | Authoritative owner | Consumers |
|---|---|---|
| Geometry, materials, water, snow, geology, body state | World / Environment / Physics | Map tools, Audio, sensors, AI |
| World event identity and physical transition | World simulation / event owner | Audio, AI, history, investigation |
| Acoustic and supported physical propagation fields | Acoustic / Physical Propagation subsystem | Map tools, receivers, devices, AI |
| Receiver detection and observation | Receiver / Perception layer | Creature/player AI, memory, diagnostics |
| Individual memory and learned association | Creature / Player state or AI memory owner | AI policy, investigation tools under access rules |
| AI action and decision provenance | AI / Gameplay | World simulation, developer diagnostics |
| Player hypotheses and notebook state | Player investigation/gameplay system | UI, later evidence comparison |

لا يملك Audio حقيقة التربة أو استقرار البركان أو ذاكرة المخلوق أو القرار السلوكي؛ لكنه يوفر بيانات قد تكون مدخلاً حاسماً لهذه الأنظمة.

## 8. Cost, persistence and fidelity controls

لا يجب أن تعني أهمية البيانات الاحتفاظ بكل عينة صوتية أو تسجيل كل إطار. يلزم:
- Acoustic baking offline للبيانات الثابتة.
- Sparse/adaptive spatial fields بدلاً من تخزين كثيف لكل نقطة/تردد.
- Runtime queries وsummaries مع streaming وbounded caches.
- Event-triggered tracing للأحداث والقرارات المهمة.
- Ring buffers قصيرة للأحداث والملاحظات الحديثة.
- Persistence tier للأحداث السببية المهمة وحالة المنطقة.
- Fidelity/LOD مختلفة للمناطق النشطة وغير النشطة مع الحفاظ على نتائج العالم المهمة.
- No unbounded I/O, allocation, locks or logging in Audio Callback.
- Revision-aware invalidation للبيانات التي أصبحت قديمة بعد تغير الهندسة أو المواد أو الوسط.
- Deterministic replay فقط عندما تتوفر المدخلات وsnapshots والبذور وإصدارات القواعد المطلوبة.

## 9. Validation scenarios

1. **No player at event origin:** يقع حدث صوتي/ميكانيكي في منطقة خالية، ويغير العالم حالته ويصل إلى مستقبلات بعيدة.
2. **Different consumers, same world truth:** تستخدم الخريطة والمطور واللاعب والمخلوقات المصدر نفسه لكن كل جهة تحصل على معلومات مناسبة لصلاحياتها.
3. **World map consumes acoustic bake:** تعدل أداة الخريطة مادة/فتحة وتعيد إعداد بيانات الانتشار المتأثرة محلياً فقط.
4. **Receiver divergence:** يلتقط مخلوق اهتزازاً ولا يسمع الصوت الهوائي؛ يسمعه لاعب بعيد بصورة مكتومة؛ ولا يلتقطه مخلوق آخر.
5. **Creature memory divergence:** يحتفظ فرد بنمط مجهول بينما لا يخزن فرد آخر الصوت نفسه.
6. **World evolves while unloaded:** تتغير المنطقة عبر حدث مستقل، ثم يعود اللاعب ويلاحظ آثارها دون إعادة تشغيل الصوت الماضي.
7. **Incorrect player theory:** يربط اللاعب الطلقة بانهيار لاحق، ثم يكتشف أن حركة القطيع هي المحفز المباشر.
8. **Incomplete knowledge:** لا يستطيع اللاعب أو المطور تحديد السبب بسبب عدم كفاية الأدلة المسجلة؛ لا يتم اختلاق تفسير.
9. **No duplicated state:** تستخدم جميع المستهلكات handles/revisions مشتركة، ولا تحتفظ بمحاكاة فيزيائية مكررة.
10. **Bounded costs:** تبقى الذاكرة والتتبع والاستعلامات ضمن ميزانيات في المناطق النشطة وغير النشطة.

## 10. Workstream map and related contracts

هذه الوثيقة مرجع ربط، ولا تستبدل العقود المتخصصة:
- Document 07: Acoustic preprocessing and baking.
- Document 08: ECS/DOD and player-independent world acoustics.
- Document 09: Receiver hearing and acoustic sensors.
- Document 10: Individual perception, memory and cross-modal sensing.
- Document 15: Data-driven world capabilities and modular sub-engines.
- Document 16: Multiplayer perception and cascading events.
- Document 17: Heterogeneous propagation fields and sensor queries.
- Document 18: Hazard early warning and biological sensing.
- Document 19: World hazard evidence and warning contract.
- Document 20: Emergent world events and shared evidence reuse.
- Document 21: World event investigation and AI decision provenance.

The implementation order remains governed by the roadmap and architecture gates. All items in this document are design/planning requirements until backed by source code, tests and measured results.

---

**End of CRE-AUDIO-023 — Version 0.1.0**
