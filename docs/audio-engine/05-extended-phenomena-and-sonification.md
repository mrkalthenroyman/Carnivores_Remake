# Extended Phenomena Domains and Scientific Sonification

**Document ID:** CRE-AUDIO-006  
**Version:** 0.1.0  
**Status:** Exploratory proposal / Deferred implementation  
**Last updated:** 2026-12-17  
**Parent:** Audio Engine — Technical Design Specification

> هذه الوثيقة توسعة بحثية طويلة الأمد. لا تعني أن المحرك الأساسي سيحاكي الفضاء أو أبعاداً مكانية افتراضية. الهدف هو فصل الصوت الميكانيكي الحقيقي عن البيانات التي يتم تحويلها إلى أصوات وعن المؤثرات الفنية.

---

## 1. Executive decision

من المفيد تصميم المحرك بحيث يمكنه مستقبلاً تمثيل ظواهر صوتية وموجية خارج نطاق الصوت الأرضي المعتاد، وكذلك تحويل بيانات علمية غير صوتية إلى تمثيلات مسموعة.

لكن لا يُنصح بدمج جميع هذه المجالات في نواة Acoustic Propagation أو تنفيذها ضمن الإصدار الأول من Carnivores Remake.

القرار المقترح:

1. الإبقاء على **Physical Acoustic Engine** مسؤولاً عن الموجات الميكانيكية التي تنتقل في وسط فيزيائي محدد.
2. إضافة امتداد اختياري منفصل يسمى **Phenomenon and Signal Sonification (PSS)**.
3. جعل PSS يستقبل بيانات/إشارات من مجالات أخرى ويحولها إلى Audio Events أو Audio Signals وفق قواعد معلنة.
4. تمييز كل ناتج: قياس صوتي فيزيائي، إشارة مستشعر محولة، بيانات علمية محولة، أو صوت فني تخيلي.
5. تأجيل التنفيذ إلى ما بعد اكتمال احتياجات المحرك الصوتي الأساسية، ما لم يظهر استخدام مباشر له في اللعبة.

---

## 2. Four different signal categories

### 2.1 Physical acoustic waves

موجات ميكانيكية تنتشر في مادة أو وسط قابل لحملها. من أمثلتها:
- الهواء في بيئة أرضية.
- الغلاف الجوي لكوكب.
- الماء والمحيطات.
- الاهتزازات المرنة والصوت البنيوي في الصخور والمعادن والمواد الصلبة.
- الموجات الصوتية/الضغطية داخل الغاز الساخن في بيئة فلكية مناسبة.

تتطلب هذه الفئة خواص وسط فيزيائي، مثل الكثافة والضغط والحرارة ومعاملات المرونة/الانضغاط والامتصاص، بحسب نوع الوسط والنموذج.

### 2.2 Other physical waves detected by instruments

ليست كل إشارة موجية في الطبيعة صوتاً ميكانيكياً. قد تلتقط الأجهزة:
- موجات كهرومغناطيسية أو إشارات راديوية.
- موجات البلازما أو تذبذبات الحقول المقاسة بالمجسات.
- موجات زلزالية أو اهتزازات في سطح/داخل جسم.
- بيانات ضوئية أو طيفية أو تغيرات في السطوع والحركة.

يمكن تحويل هذه الإشارات أو القياسات إلى صوت، لكن يجب أن تبقى مسجلة على أنها **instrument signal** أو **measurement**, لا على أنها صوت انتقل مباشرة عبر الفراغ إلى مستمع.

مثال: أجهزة Cassini التقطت إشارات/موجات بلازمية مرتبطة بتفاعل زحل وإنسيلادوس، وحُولت بياناتها إلى ملف صوتي قابل للسماع. هذا يختلف عن تسجيل ميكروفون لصوت ينتقل في الهواء.

### 2.3 Scientific data sonification

تحويل قياسات أو بيانات علمية إلى متغيرات صوتية وفق mapping معلن، مثل:
- pitch.
- loudness.
- timbre.
- stereo/spatial position.
- rhythm/duration.
- modulation.
- multiple voice assignment.

من أمثلته تحويل شدة/موضع/طول موجي لبيانات فلكية إلى طبقات نغمية، أو رفع تردد إشارة بطيئة إلى المجال المسموع. يجب أن تكون عملية التحويل قابلة للتوثيق وإعادة الإنتاج، مع حفظ المصدر والوحدات ومقدار تغيير السرعة أو التردد.

### 2.4 Artistic or fictional sound design

أصوات تُنشأ لتجسيد مفهوم أو ظاهرة لا تتوفر لها إشارة صوتية مباشرة أو نموذج صوتي واقعي. يجب وسمها بأنها synthetic/artistic وليست تسجيلات أو محاكاة علمية حرفية.

---

## 3. Examples across environments

### 3.1 Earth and terrestrial environments

الصوت المعتاد في الهواء والماء والمواد الصلبة هو الهدف الرئيسي للمحرك الأساسي. تشمل المجالات الأوسع أيضاً:
- الموجات الزلزالية.
- الاهتزازات البنيوية.
- الصوت تحت الماء.
- الصوت في المسام والمواد المسامية.
- الموجات فوق الصوتية وتحت السمعية عند الحاجة.

### 3.2 Other planets and moons

لا نفترض أن كل كوكب أو قمر يمتلك وسطاً يسمح بانتقال الصوت بالطريقة الأرضية. يجب وصف الوسط فعلياً:
- كثافة وتركيب وحرارة وضغط الغلاف الجوي.
- سرعة الصوت واعتمادها على التردد عند الحاجة.
- الامتصاص والتوهين.
- الوسط السائل أو الصلب.
- ظروف السطح والتلامس.

مثال موثق: سجلات Perseverance على المريخ أظهرت أن الغلاف الجوي الرقيق والغني بثاني أكسيد الكربون يغير سرعة الصوت وتوهين الترددات مقارنة بالأرض. يجب أن تأتي هذه النتيجة من خصائص الوسط/النموذج، لا من شرط خاص باسم Mars.

### 3.3 Meteors and impacts

يجب التفريق بين:
- موجة صدمية/صوتية تنتقل في الغلاف الجوي.
- اهتزاز زلزالي ينتقل في قشرة الكوكب بعد الاصطدام.
- إشارة راديوية أو كهرومغناطيسية مرتبطة بأثر الشهاب، تُحوّل إلى صوت لأغراض الرصد.

لكل منها domain adapter مختلف. لا يُسمح بخلط مصدر الإشارة أو نوع الموجة في واجهة واحدة مبهمة.

### 3.4 Stars

توجد موجات صوتية/ضغطية داخل النجوم، وتُدرس اهتزازاتها بواسطة تغيرات ضوئية أو دوبلرية مرصودة من الخارج. لا ينتقل ذلك الصوت عبر الفراغ بين النجم والمستمع. يمكن بناء sonification من بيانات الرصد أو محاكاة داخلية علمية مع حفظ وصف النموذج.

### 3.5 Black holes and galaxy clusters

بعض أمثلة "أصوات الثقوب السوداء" مبنية على موجات ضغط في غاز ساخن ضمن عنقود مجري، أو على تحويل بيانات رصدية إلى صوت. لا يعني ذلك وجود ميكروفون يسمع الثقب الأسود عبر الفراغ.

مثال منشور: موجات الضغط المرتبطة بالثقب الأسود في عنقود Perseus موجودة في الغاز الساخن المحيط. جرى رفع الترددات إلى المجال المسموع بعشرات الأوكتافات لأغراض sonification.

---

## 4. Dimensional language: what it does and does not mean

يجب ألا تكون "عدد الأبعاد" تسمية شكلية للصوت أو ميزة تسويقية. عند استخدامها، يجب تحديد هل تعني:
- عدد الإحداثيات المكانية في النموذج الرياضي.
- عدد المتغيرات المستقلة في البيانات.
- تقريباً هندسياً لسطح أو قناة أو حجم.
- بعداً كسرياً يصف بنية fractal أو porous medium.
- زمناً مضافاً إلى الإحداثيات المكانية.
- مصطلحاً تجارياً لتجربة صوت مكاني.

### 4.1 Zero-dimensional (0D) models

يمكن أن تستخدم النمذجة الصوتية نماذج lumped-parameter لا تحل تغير المجال مكانياً بالتفصيل، وتتعامل مع عناصر مثل compliance وinertance وresistance. هذا **تبسيط/تجميع للنظام** وليس وسطاً فيزيائياً حقيقياً ذا صفر اتجاهات مكانية ينتشر فيه الصوت.

### 4.2 One-dimensional (1D) models

تستخدم مثلاً لتقريب انتشار الصوت في قناة أو أنبوب عندما تسمح الافتراضات الهندسية/الترددية بذلك، أو في دراسة اهتزاز وتر/قضيب/موجّه موجي. قد تكون مفيدة لنموذج نفق ضيق أو قناة صوتية كجزء من تقريب، لكنها ليست وصفاً كاملاً لكل المشهد ثلاثي الأبعاد.

### 4.3 Two-dimensional (2D) models

تستخدم في مسائل مثل اهتزاز غشاء أو صفيحة، أو تقريب موجي في مجال ثنائي الأبعاد. يجب التمييز بين موجة على سطح مادي ثنائي الأبعاد وبين موجة ضغط في هواء ثلاثي الأبعاد حُسبت باستخدام مقطع/تقريب ثنائي الأبعاد.

### 4.4 Three-dimensional (3D) models

هذا هو التمثيل الهندسي الأساسي لعالم Carnivores Remake: حجم ثلاثي الأبعاد، مصادر ومستمعون في 3D، أسطح، مواد، أوساط، فراغات وفتحات.

### 4.5 2.5D and fractional dimensions

المصطلح 2.5D يستخدم في مجالات مختلفة ولا يدل دائماً على المفهوم نفسه. قد يعني:
- تمثيلاً هندسياً محدوداً أو إسقاطاً/مقطعاً quasi-3D.
- نموذجاً عددياً يستغل تماثلاً أو اتجاه انتشار محدداً.
- بعداً كسرياً fractal/effective dimension يصف بنية مادة أو وسط مسامي.

يوجد بحث صوتي في نمذجة انتقال موجات داخل مواد مسامية ذات بنية fractal، باستخدام أبعاد غير صحيحة (non-integer dimensions) ومعادلات تفاضلية كسرية. هذه نماذج متخصصة تصف خواص الوسط وبنيته المجهرية، وليست دليلاً على وجود فضاء عام ذي 2.5 محور مكاني. وبما أن هذا النوع قد يفيد استجابة المواد في عالمنا ثلاثي الأبعاد، فقد فُصلت له خطة نموذج أولي محدودة في الوثيقة 06؛ أما التوسعات الفلكية وتحويل البيانات إلى صوت فتبقى مؤجلة.

ينبغي اعتبار fractal acoustics امتداداً بحثياً متخصصاً قد يفيد لاحقاً في وصف مواد مثل الصخور المسامية أو الأوساط المعقدة، لا ميزة مطلوبة للنسخة الأولى.

### 4.6 Four-dimensional (4D) audio

قد تستخدم بعض المنتجات تسمية 4D Audio لوصف أجسام صوتية تتحرك في فضاء ثلاثي الأبعاد مع تحكم زمني أو تتبع أو تجربة غامرة. هذا لا يعني وجود محور مكاني رابع في المحرك.

في المعالجة الرياضية للصوت، الإشارة غالباً دالة في المكان والزمن؛ وجود الزمن كمتغير لا يحوله إلى فضاء صوتي رباعي الأبعاد بالمعنى المكاني.

### 4.7 Five to fifteen spatial dimensions

يمكن تعميم معادلات الموجة رياضياً إلى عدد عام من الأبعاد المكانية، وتُدرس مسائل wave equation في فضاءات عالية الأبعاد في الرياضيات. لكن ذلك لا يقدم بحد ذاته وسطاً فيزيائياً معروفاً أو طريقة عملية لإنتاج صوت مسموع من خمسة إلى خمسة عشر محوراً مكانياً.

لا نضيف هذه الأبعاد إلى World Coordinates أو Audio Listener API. يمكن الاحتفاظ بها كموضوع رياضي/بحثي مستقل إذا ظهر تطبيق واضح مستقبلاً.

### 4.8 Negative dimensions

لم نعثر في المراجع الصوتية العملية التي تمت مراجعتها على نموذج معياري لانتشار صوت ميكانيكي في فضاء مكاني ذي أبعاد سالبة. لا ينبغي التعامل مع -1 كقيمة لبعد مكاني في المحرك. أي مفهوم رياضي يستخدم "negative dimension" يحتاج إلى تعريف مستقل وسياق علمي قبل النظر في علاقته بالمحاكاة.

---

## 5. Proposed extension architecture

### 5.1 Separate physical propagation and sonification

لا ينبغي تمرير كل البيانات عبر Acoustic Propagation. بدلاً من ذلك:

- **Physical Acoustic Domain:** يحسب انتقال الموجات الميكانيكية داخل وسط.
- **Signal Acquisition / Domain Adapter:** يستقبل بيانات أو إشارات من مصدر متخصص، مثل قياسات بلازمية أو زلزالية أو فلكية.
- **Sonification Mapper:** يربط المتغيرات العلمية بخصائص صوتية وفق إعدادات وخرائط معلنة.
- **Creative Audio Layer:** يسمح بإضافة أصوات تفسيرية/فنية مع وسمها بأنها غير حرفية.
- **Audio Output Pipeline:** يستقبل الناتج الصوتي النهائي ويمزجه أو يعرضه مكانياً.

### 5.2 Metadata and provenance

كل مادة sonified يجب أن تحمل وصفاً يحدد:
- source dataset or sensor.
- physical phenomenon measured.
- measurement units.
- sampling rate and time basis.
- mapping profile and version.
- frequency/time scaling applied.
- normalization and filtering.
- missing-data handling.
- whether the result is measured, inferred, simulated, or artistic.

### 5.3 External data profiles

يمكن تعريف mapping بملفات خارجية بعد اعتماد schema. مثال توضيحي غير نهائي:

    [mapping]
    id = "example-plasma-sonification"
    input_domain = "plasma_measurement"
    output_mode = "audio_signal"
    mapping_profile = "frequency_and_amplitude"
    provenance_required = true

هذا المثال يوضح الفكرة فقط؛ لم يُعتمد TOML ولا أسماء الحقول بعد.

### 5.4 Plugin boundary

كل domain adapter اختياري ويطبق عقداً عاماً. لا يجب أن يفرض على نواة الصوت معرفة تفاصيل بيانات NASA أو Cassini أو InSight أو صيغة علمية محددة.

---

## 6. Relevance and priority for Carnivores Remake

### 6.1 Immediate game value

القيمة المباشرة للمشروع حالياً هي:
- صوت واقعي في أجواء مختلفة.
- اختلاف الصوت في الهواء والماء والمواد.
- اهتزازات وصوتيات الكهوف والأنفاق.
- أصوات داخل الصخور/المنشآت عبر النماذج البنيوية عند الحاجة.
- نظام عام لا يرتبط بتسمية البيئة.

### 6.2 Long-term reusable-engine value

قد تكون امتدادات sonification مفيدة:
- في لعبة فضائية أو كوكبية لاحقاً.
- في أدوات تحليل واستكشاف البيانات.
- في أدوات تصحيح المحرك.
- في تجارب تعليمية أو علمية.
- في مؤثرات فنية مبنية على بيانات حقيقية مع إظهار طبيعتها.

### 6.3 Priority decision

- 3D terrestrial and enclosed-space acoustics: **Core priority**.
- Different planetary media: **Future profile capability**, not a planet-specific hardcoded system.
- Plasma / EM / seismic / astronomy sonification: **Optional extension, deferred**.
- Fractional/fractal porous acoustics: **Research topic, deferred**.
- Generalized 4D–15D spatial propagation and negative dimensions: **Not a current implementation target**.

يجب ألا تؤخر هذه المجالات تأسيس محاكاة العالم الثلاثي الأبعاد أو تستهلك ميزانية الأداء الخاصة باللعبة.

---

## 7. Research references

1. NASA — [Data Sonifications: Black Holes](https://science.nasa.gov/science-research/astrophysics/data-sonifications/): شرح موجات الضغط في غاز عنقود Perseus ورفع الترددات لتصبح مسموعة.
2. NASA — [Sounds of Mars](https://science.nasa.gov/mission/mars-2020-perseverance/sounds-of-mars/): تسجيلات ميكروفونات Perseverance واختلاف انتشار الصوت في الغلاف المريخي.
3. NASA — [Sound of Saturn: Radio Emissions](https://science.nasa.gov/resource/sound-of-saturn-radio-emissions-of-the-planet-and-enceladus/): تحويل قياسات موجات البلازما إلى صوت.
4. University of Iowa — [Space Audio](https://space.physics.uiowa.edu/space-audio/): توضيح الفرق بين الموجات الصوتية المعتادة وموجات البلازما التي تكشفها الأجهزة.
5. ESA — [Listen to the Leonids](https://www.esa.int/Science_Exploration/Space_Science/Space_sensations/Listen_to_the_Leonids): استقبال أثر الشهب في إشارات راديوية وتحويلها إلى صوت.
6. NASA — [InSight Records the Sound of a Martian Impact](https://science.nasa.gov/resource/insight-records-the-sound-of-a-martian-impact/): تحويل إشارة زلزالية بطيئة إلى مجال مسموع.
7. NASA — [Symphony of Stars](https://science.nasa.gov/universe/exoplanets/symphony-of-stars-the-science-of-stellar-sound-waves/): موجات صوتية داخل النجوم ودراسة asteroseismology من تغيرات الضوء.
8. Paun et al. — [Acoustic Fractional Propagation in Terms of Porous Xerogel and Fractal Parameters](https://pmc.ncbi.nlm.nih.gov/articles/PMC10815917/): نموذج بحثي لانتشار صوتي في مادة مسامية ذات خصائص fractal وأبعاد غير صحيحة.
9. Cambridge University Press — [Wave Equation in Higher Dimensions](https://www.cambridge.org/core/books/abs/partial-differential-equations/wave-equation-in-higher-dimensions/60ED5A001CFCFE6F8D9F0F0DB487C3AE): تعميم رياضي لمعادلة الموجة إلى فضاءات أعلى أبعاداً.
10. Acoustic Control Systems — [Pan Immerse 4D Audio](https://www.acs.eu/pan-immerse-4d-audio/): مثال تجاري على استخدام مصطلح 4D Audio للأجسام الصوتية المتحركة ضمن فضاء ثلاثي الأبعاد مع التحكم والتتبع.

---

## 8. Acceptance criteria for future PSS work

قبل تنفيذ هذه التوسعة يجب:
1. اعتماد تعريف منفصل للصوت الفيزيائي والقياس والبيانات المحولة والمؤثر الفني.
2. تصميم domain adapter contract.
3. تصميم sonification mapping schema.
4. حفظ المصدر والوحدات والتحويلات في metadata.
5. توفير اختبار mapping حتمي يعيد نفس الناتج للمدخلات نفسها والإعدادات نفسها.
6. إثبات أن تعطيل PSS لا يؤثر في Physical Acoustic Engine.
7. إثبات أن sonification لا يدعي أنه صوت انتقل عبر وسط غير موجود.
8. تحديد استخدام حقيقي يبرر التكلفة قبل إدخال أي adapter إلى المنتج.

---

**End of CRE-AUDIO-006 — Version 0.1.0**
