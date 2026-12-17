# Modular Capabilities, Build Configuration and Runtime Feature Selection

**Document ID:** CRE-AUDIO-015  
**Version:** 0.1.0  
**Status:** Proposed architecture  
**Last updated:** 2026-12-17  
**Parent:** Audio Engine — Technical Design Specification  
**Related:** Documents 03, 04, 08, 12 and 13

> تقترح هذه الوثيقة قاعدة مصدرية واحدة للمحرك، مع وحدات اختيارية تُحدد أثناء البناء ثم تُفعّل أو تُعطّل وفق سياسة التشغيل. لا تعني "قاعدة مصدرية واحدة" وضع المحرك في ملف C واحد، ولا تعني تجميع كل الميزات في كل نسخة تنفيذية. لم يُعتمد نظام البناء أو صيغة manifest النهائية ولم يُنفذ مدير الوحدات بعد.

---

## 1. Purpose

نريد تطوير محرك صوتي واحد قابل للتوسع، لا مجموعة محركات منفصلة أو نسخ source forks لكل مستوى جودة أو منصة أو لعبة.

يجب أن تسمح المعمارية بما يلي:

- الاحتفاظ بتنفيذ مشترك واحد لكل ميزة، دون نسخ الكود بين إصدارات المحرك.
- تقسيم المصدر إلى وحدات مسؤولة ذات واجهات وعقود واضحة.
- اختيار الوحدات التي تدخل في build معين.
- اختيار الوحدات المبنية التي تعمل فعلياً أثناء التشغيل.
- اختيار نماذج/جودات/طبقات مختلفة لكل مصدر أو منطقة عندما تسمح قدرات البناء بذلك.
- إضافة ميزات بحثية ومتقدمة دون فرضها على كل نسخة من اللعبة.
- منع المكونات غير النشطة من إنشاء أصوات أو حجز موارد كبيرة أو إجراء تحديثات دورية بلا حاجة.
- توفير fallback واضح عند غياب وحدة اختيارية أو عدم توفرها على منصة معينة.

ليس الهدف:
- إنشاء نسخة محرك مستقلة لكل تركيبة ميزات.
- تجميع كل شيء في ملف C واحد أو وحدة ضخمة.
- استخدام #ifdef مبعثرة داخل خوارزميات المحرك.
- تحميل وحدات ديناميكية من ملفات خارجية منذ النسخة الأولى.
- الوعد بأن تعطيل وحدة وقت التشغيل يزيل كودها من حجم الملف التنفيذي.
- السماح للمحتوى بتفعيل ميزة غير موجودة في build دون تحقق أو fallback معلن.

---

## 2. One source tree, modular implementation

"قاعدة مصدرية واحدة" تعني مستودعاً وشجرة مصدر مشتركة، وليست وحدة ترجمة واحدة.

تقسم الشيفرة إلى:
- **Core:** الحد الأدنى اللازم لدورة حياة المحرك، العقود الأساسية، الأحداث، المازج/التدفق، إدارة الذاكرة، وجدولة العمل بحسب ما يُعتمد لاحقاً.
- **Feature Modules:** نماذج التوليد، خوارزميات الانتشار المتقدمة، المستشعرات، التحليلات، والمؤثرات الاختيارية.
- **Platform Backends:** تنفيذات خاصة بمنصة الإخراج أو النظام، خلف واجهة محايدة.
- **Offline Tools:** المحللات، أدوات baking، مولدات المراجع، والاختبارات التي لا ينبغي تضمينها في لعبة الإنتاج.
- **Content/Data:** ملفات Source Profiles ومواد وبيئات وإعدادات تصف الوحدات التي تحتاجها.

كل وحدة تملك ملفاتها الخاصة، ويمكن اختبارها منفردة عبر واجهة معلنة. تتشارك الوحدات النواة والعقود والأنواع بدلاً من نسخ الشيفرة أو استدعاء التفاصيل الداخلية لبعضها مباشرة.

---

## 3. Four distinct selection layers

يجب ألا نخلط بين وجود الشيفرة في المصدر، ووجودها في build، وتفعيلها في runtime، واختيارها لمصدر بعينه.

### 3.1 Source repository

توجد وحدات المحرك الاختيارية في شجرة مصدر واحدة. وجودها هنا لا يعني أنها ستُبنى أو تُستخدم.

### 3.2 Build-time inclusion

يحدد build configuration:
- الوحدات التي ستُترجم وتدخل في المكتبة/الملف التنفيذي.
- المنصات والـ backends المستهدفة.
- الأدوات التي تُبنى للمطور فقط.
- الاعتماديات الإلزامية والتعارضات.

الوحدة غير المختارة لا تدخل في الناتج التنفيذي. وينبغي أن يستبعد نظام البناء ملفاتها واعتمادياتها غير المطلوبة، لا أن يكتفي بتعطيل تشغيلها.

### 3.3 Runtime activation

من بين الوحدات الموجودة في build، تحدد إعدادات Runtime أيها يُهيّأ ويُفعّل. يمكن أن تختلف السياسة بحسب اللعبة أو المنصة أو مستوى الجودة أو المنطقة أو حالة العالم.

الوحدة المبنية ولكن غير المفعّلة تظل موجودة داخل الملف التنفيذي، لكنها يجب ألا تنفذ تحديثات أو أعمالاً دورية أو تنشئ أصواتاً أو تحجز موارد تشغيلية كبيرة ما لم تُفعّل.

### 3.4 Per-source / per-region selection

بعد توفر الوحدة وتفعيلها على مستوى المحرك، يختار Source Profile أو إعداد المنطقة النموذج الذي يستخدمه:
- مصدر سلاح قد يختار Procedural أو Recorded أو Hybrid.
- نهر قد يستخدم مولداً إجرائياً موزعاً.
- ظاهرة بركانية قد تستخدم نموذجاً متقدماً فقط عند وجودها في المنطقة.
- ملف صوتي بيئي قد يستخدم Recorded Field دون إنشاء كيانات مخلوقات.

هذا المستوى لا يستطيع تفعيل وحدة غير موجودة في build أو غير مسموح بها في Runtime.

---

## 4. Feature module contract

كل وحدة اختيارية يجب أن تعلن metadata مركزية قابلة للتحقق. حقول المفهوم المقترحة:

| Field | Meaning |
|---|---|
| module_id | معرف ثابت وغير ملتبس |
| module_version | إصدار الوحدة |
| interface_version | إصدار العقد الذي تنفذه |
| build_option | اسم خيار إدخال الوحدة في build |
| dependencies | وحدات/قدرات لازمة |
| conflicts | وحدات أو إعدادات لا تتوافق معها |
| supported_platforms | المنصات المدعومة |
| runtime_default | هل تبدأ مفعّلة افتراضياً عند وجودها؟ |
| runtime_scope | engine / world / region / source |
| resource_budget | تقدير أو حدود الذاكرة والعمل، عند توفرها |
| fallback | السلوك عند عدم توفرها أو فشل التهيئة |

هذه metadata ليست بديلاً عن التحقق البرمجي أو الاختبارات. يجب أن تكون العقود العامة typed/versioned، وأن تمر أحداث الوحدات عبر واجهات Audio API المعتمدة.

تتواصل الوحدات عبر Core interfaces أو data/event contracts. لا تعتمد وحدة على private implementation details في وحدة أخرى. يجب أن تكون dependency graph acyclic؛ الاعتماديات الدائرية خطأ تصميم/بناء.

يمكن أن تكون بعض الاعتماديات إلزامية وبعضها اختيارياً. عند غياب اعتماد إلزامي، يرفض build أو تفعيل الوحدة برسالة واضحة. وعند غياب اعتماد اختياري، يستخدم fallback موثقاً.

---

## 5. Build-time profiles and manifests

يحتوي build system على إعداد مركزي يحدد مجموعة الوحدات المطلوبة. لا نحسم هنا CMake أو أي نظام بناء آخر؛ يختار لاحقاً بعد تقييم المترجمات والمنصات وسير العمل.

أمثلة أسماء build profiles توضيحية وليست أسماء نهائية:

| Build profile | Intent |
|---|---|
| minimal | أقل مجموعة مناسبة لاختبارات النواة أو لعبة بسيطة |
| standard | ميزات اللعبة المعتادة |
| extended | مجموعة أوسع من مولدات الصوت والانتشار والمستقبلات |
| research | وحدات بحثية وأدوات تحليل واختبار غير مطلوبة في إصدار الإنتاج |

يجب أن تتوسع كل profile إلى قائمة وحدات صريحة وقابلة للفحص. لا يجوز أن تعني كلمة extended تجميع كل شيء بلا مراجعة اعتماديات أو ميزانية.

مثال تصوري للـ manifest:

~~~toml
[build]
profile = "standard"

[modules.audio.output.windows]
included = true

[modules.audio.source.weapon]
included = true

[modules.audio.source.creature_vocal]
included = true

[modules.audio.source.liquid]
included = true

[modules.audio.source.volcanic]
included = false

[modules.audio.sensor.active_sonar]
included = false

[tools.audio.asset_analyzer]
included = false
~~~

هذا مثال لتوضيح المفهوم فقط؛ ليس قراراً باعتماد TOML أو أسماء modules أو build tool.

### 5.1 Compile and link policy

- تضاف ملفات كل وحدة إلى target بناء مستقل أو مجموعة واضحة.
- تستخدم شروط الترجمة في build system لتحديد source files والاعتماديات.
- لا تنثر #if FEATURE_X حول كل دالة وكل مسار في المحرك.
- إذا احتجنا compile-time macros، تُولد مركزياً وتقتصر على حدود الوحدات/الواجهات بقدر الإمكان.
- يمكن تقييم static linking وdead-code elimination وLTO لاحقاً، لكن لا نفترض أن linker سيزيل تلقائياً كل كود/بيانات وحدة غير مستخدمة.
- يكون الربط الثابت هو الخيار الأبسط مبدئياً. التحميل الديناميكي/Plugins احتمال مستقبلي منفصل يحتاج ABI وإدارة إصدار وأمن موارد، ولا يدخل ضمن المتطلبات الأولى.

---

## 6. Runtime feature configuration

تحدد Runtime configuration الوحدات التي تبدأ فعلياً بعد التهيئة، مع إمكانية وجود سياسات منفصلة للمحرك والعالم والمنطقة والمصدر.

أمثلة presets توضيحية:

| Runtime preset | Intent |
|---|---|
| performance | أقل جودة/كلفة مسموحة من الوحدات المتاحة |
| balanced | التوازن المعتاد |
| high_fidelity | نماذج وتفاصيل أعلى إذا كانت مبنية وتسمح الميزانية |
| development | أدوات تشخيص إضافية في build مخصص للمطور |

Build profile وRuntime preset ليسا الشيء نفسه:
- build profile يحدد ما هو موجود أصلاً في البرنامج.
- runtime preset يحدد ما يعمل الآن من الموجود.
- Source Profile يختار نموذج المصدر/طريقة إنشائه من الخيارات المتاحة.

### 6.1 Module lifecycle

الحالات المفاهيمية المقترحة:
1. **NotBuilt:** الوحدة غير موجودة في هذه النسخة.
2. **BuiltDisabled:** موجودة لكن لم تُهيّأ أو تُفعّل.
3. **Initialized:** تحققت الاعتماديات وأنشئت الموارد اللازمة.
4. **Active:** تستقبل العمل وتنفذ مهامها.
5. **Suspended:** متوقفة مؤقتاً مع سياسة واضحة لحفظ أو تحرير الحالة.
6. **Failed:** فشل التهيئة أو التشغيل، مع خطأ وفallback موثقين.
7. **Shutdown:** أُنهيت الوحدة وتحررت مواردها.

لا يسمح المحتوى أو Gameplay بتجاوز هذه الحالات أو تفعيل وحدة NotBuilt.

### 6.2 Safe activation and deactivation

يمكن السماح بتغيير بعض الخيارات أثناء التشغيل، لكن ليس كل وحدة قابلة للتبديل الفوري:
- تُنفذ التهيئة والتحرير على Control/Management Thread أو عند نقطة آمنة، وليس داخل Audio Callback.
- تُنشر التغييرات عبر snapshots/commands آمنة ومحددة العمر.
- لا تتغير function pointers أو DSP graph أو مصادر الذاكرة المستخدمة حالياً بطريقة قد تترك callback بمؤشر منتهي العمر.
- بعض الوحدات يمكن تفعيلها أو تعطيلها فوراً نسبياً؛ وأخرى تتطلب إيقاف منطقة أو إعادة إنشاء world/source state أو إعادة تحميل مستوى.
- يجب توثيق مستوى إعادة التشغيل المطلوب لكل وحدة: live-safe، source-recreate، region-reload، أو engine-restart.
- لا نسمح بتخصيص ذاكرة غير محدود أو قراءة ملفات أو parsing في Audio Callback أثناء التبديل.

### 6.3 Per-source model selection

إذا احتاج Source Profile إلى generator غير متوفر:
- يرفض validator المحتوى إذا كانت الميزة required.
- أو يختار fallback معلناً إذا كانت optional.
- لا نستبدل النموذج بصمت ولا نغيّر المعنى الفيزيائي دون تسجيل القرار.
- تظل المراجع والوحدات وmodel IDs versioned.

---

## 7. Performance and resource guarantees

يجب التمييز بين تكلفة وجود الوحدة في build وتكلفة تشغيلها:

- **Not built:** لا تدخل شيفرة الوحدة في الناتج التنفيذي، وتُستبعد اعتمادياتها الخاصة ما لم تكن مطلوبة من وحدة أخرى.
- **Built but disabled:** تزيد غالباً حجم الملف التنفيذي، وقد تضيف metadata ثابتة صغيرة/registry entry؛ لكن لا ينبغي أن تنشئ أصواتاً أو تستهلك CPU دورياً أو تحجز working memory كبيرة.
- **Initialized but inactive:** قد تحتفظ بموارد مسبقة التخصيص إذا كانت سياسة الوحدة تسمح بذلك؛ يجب أن تكون هذه التكلفة معلنة وقابلة للقياس.
- **Active:** تستهلك موارد بحسب عدد المصادر/المستقبلات وجودة النموذج ومعدل التحديث. يجب أن تخضع لميزانية ومقاييس وفallback.

لا يجوز أن يؤدي مجرد وجود وحدة متقدمة في build إلى:
- حل مستمر في كل إطار عندما لا يوجد مصدر يحتاجها.
- إنشاء threads أو jobs خاملة دون مبرر.
- حجز buffers ضخمة لكل كيان.
- زيادة عدد الأصوات النشطة افتراضياً.
- تغيير نتائج الوحدة الأساسية أو تحميلها اعتماديات غير ضرورية.

يجب أن تدعم الوحدات work scheduling عند وجود طلب فعلي، وLOD أو event-driven update حين يكون مناسباً. الوعود المتعلقة بالكلفة تُثبت بالقياس لا بالتصميم النظري وحده.

---

## 8. Example: weapon acoustic capabilities

هذا المثال يبين كيف تتكامل وثيقتا 13 و14:

1. يحتوي المصدر على الوحدات المشتركة ونماذج السلاح الاختيارية.
2. يحدد build profile ما إذا كان Weapon Source Generator موجوداً.
3. تحدد Runtime configuration هل تسمح بإنشاء أصوات الأسلحة حالياً.
4. يطلب Weapon Acoustic Configuration ملفات السلاح والذخيرة والمقذوف وملحق الفوهة.
5. يختار AcousticSourceProfile وضع Procedural أو Recorded أو Hybrid.
6. يقرأ نموذج المقذوف حالة Ballistics authoritative من اللعبة.
7. إذا كان Generator المطلوب غير مبني/غير مفعّل، يرفض المحتوى أو يستخدم fallback مصرحاً به.
8. تمر كل الانبعاثات بعد ذلك عبر عقود الانتشار والمستقبلات المشتركة.

يمكن أن تحتوي نسخة standard على مولد أسلحة أساسي، بينما تُستبعد منها نماذج تجريبية أعلى كلفة. ويمكن أن تحتوي نسخة extended على نماذج أكثر، من دون إلزام العالم باستخدامها كلها في الوقت نفسه.

---

## 9. Example: feature families

هذه عائلات محتملة وليست قائمة نهائية ملزمة:

- **Source generation:** weapon transients, creature vocal sources, liquid/bubble sources, volcanic sources.
- **Recorded assets:** supported decoders, recorded sound fields, optional hybrid layers, offline asset analyzer.
- **Propagation quality:** selected diffraction/reflection methods, advanced material response, high-detail dynamic paths.
- **Receiver systems:** biological hearing, individual perception, active sonar and specialized sensor mapping.
- **World integration:** regional event propagation, acoustic baking, advanced dynamic invalidation.
- **Developer tools:** profiler, offline renderer, baker, waveform analyzer, reference-scene validation.

بعض الوظائف الأساسية قد تكون mandatory داخل Core؛ أما مستوى الجودة والخوارزمية والامتداد فيمكن أن يكون اختيارياً. لا ينبغي تحويل كل وظيفة صغيرة إلى Module مستقل إذا كان فصلها يخلق اعتماديات أكثر من فائدتها.

---

## 10. Verification matrix

يجب بناء واختبار مصفوفة من التركيبات، وليس build واحد فقط:

1. Minimal build ينجح دون مصادر procedural متقدمة.
2. Standard build يضم مجموعة الميزات الأساسية المحددة فقط.
3. Extended build يضم وحدات متقدمة متوافقة.
4. Research build يضم وحدات أدوات/بحث لا تدخل في إصدار اللعبة.
5. Build مع dependency مفقودة يرفض التكوين برسالة واضحة.
6. Build مع تعارض وحدتين يرفض التكوين أو يختار سياسة موثقة.
7. محاولة Runtime لتفعيل وحدة NotBuilt تفشل بأمان.
8. وحدة BuiltDisabled لا تنشئ أصواتاً ولا تنفذ تحديثات أو تحجز working memory كبيرة.
9. تفعيل/تعطيل runtime-safe module لا يسبب callback interruption أو use-after-free أو race.
10. الوحدة التي تتطلب reload ترفض التبديل المباشر وتطلب نقطة lifecycle مناسبة.
11. Source Profile يطلب model غير متاح: validator يرفض أو يطبق fallback معلناً.
12. قياس binary size وstatic data وpeak runtime memory وCPU لكل build/preset.
13. التأكد من عدم تغير نتائج الوحدات المشتركة بسبب وجود وحدة اختيارية غير مفعلة.
14. تشغيل اختبارات regression على المنصات المستهدفة لكل build profile مدعوم.

---

## 11. Open decisions

- ما نظام البناء النهائي الملائم لـ C والمنصات المستهدفة؟
- هل تكون الوحدة في الغالب static modules، أم نحتاج dynamic loading لاحقاً؟
- ما الحد الأدنى من Core الذي يجب أن يكون mandatory؟
- ما شكل module manifest النهائي: ملفات build-system أم بيانات مستقلة أم توليد مشترك؟
- ما مستوى التحكم الذي يحتاجه Runtime: محرك/عالم/منطقة/مصدر؟
- ما الوحدات التي يمكن تبديلها live-safe وما التي تتطلب إعادة تهيئة؟
- كيف نحدد memory/CPU budgets القابلة للفحص لكل وحدة؟
- ما سياسة fallback عندما يغيب generator عن منصة أو build معين؟
- ما مصفوفة build profiles التي تستحق دعمها فعلياً؟

يجب تسجيل كل قرار بعد فحص اعتمادياته وأثره على حجم البناء والذاكرة ووقت التشغيل والصيانة.

---

**End of CRE-AUDIO-015 — Version 0.1.0**
