# World Hazard Evidence and Warning Contract

**Document ID:** CRE-AUDIO-020  
**Version:** 0.2.0  
**Status:** Proposed architecture / pre-implementation design  
**Last updated:** 2026-12-17  
**Parent:** Audio Engine — Technical Design Specification  
**Related:** Documents 08, 09, 15, 16, 17, 18 and 20

> تحدد هذه الوثيقة عقداً مشتركاً للأدلة البيئية وتقييم الأخطار والإنذار والاستجابة. وهي تفصل بين التقييم الاحتمالي الدوري، ورصد الاضطراب، والإنذار المبكر بعد بدء الحدث، واكتشاف الحوادث المفاجئة. وتحدد كيف تستفيد منها أجهزة اللاعب والمخلوقات من مصدر العالم نفسه مع قدرات استقبال وتفسير مختلفة. هذه مواصفة مقترحة وليست تنفيذاً.

---

## 1. Purpose

لا نريد أن تبدأ أنظمة الخطر عملها لحظة وقوع الكارثة فقط. قد توجد مؤشرات طويلة الأمد أو تغيرات تدريجية أو اضطرابات قصيرة الأمد يمكن رصدها وتحليلها، وقد تظهر بعض الحوادث دون مقدمات قابلة للكشف. لذلك نحتاج إلى نظام يفرق بين:

- **Hazard Assessment:** تقدير مدى تعرض منطقة ما لخطر على مدى زمني طويل.
- **Forecast:** تقدير احتمالي قابل للتحديث حول نشاط أو حدث خلال فترة زمنية.
- **Unrest / Anomaly Monitoring:** رصد تغيرات غير معتادة مقارنة بخط الأساس الطبيعي.
- **Early Warning:** تنبيه يصدر بعد بدء حدث أو بعد التقاط إشارة مبكرة له، وقبل وصول أثره إلى مستقبِل آخر حيث تسمح الفيزياء والاتصالات.
- **Incident Detection:** اكتشاف حادث بدأ بالفعل، مثل انفجار مفاجئ أو ظهور مخلوق غير متوقع.
- **Response / Preparedness:** اتخاذ احتياطات أو اختيار مسار أو سلوك يقلل الضرر، دون الادعاء أن الخطر أصبح معدوماً.

الهدف هو إنشاء عقود بيانات وواجهات مشتركة، لا بناء solver واحد يعرف كل أنواع الكوارث. لكل خطر نموذج أدلة متخصص، لكنه يشارك في تعريف عام للأدلة والتقديرات والتحذيرات.

---

## 2. Critical scientific terminology

### 2.1 Long-term earthquake hazard and probabilities

يمكن لحركة الصفائح ومعدلات انزلاق الصدوع والسجل الجيولوجي والزلازل التاريخية أن تسهم في تقييم الخطر الزلزالي واحتمالات وقوع زلازل ضمن مناطق وفترات زمنية طويلة. ويمكن أن تتغير التقديرات عندما تتحسن القياسات أو تتغير النماذج.

لكن لا ينبغي تمثيل ذلك على أنه معرفة موثوقة بيوم وساعة وموقع ومقدار زلزال مستقبلي محدد. التنبؤ الزلزالي الحتمي بهذه العناصر ليس قدرة علمية متاحة حالياً. كما أن بعض التوقعات الأقصر مدى تكون ممكنة إحصائياً بعد حدث معروف، مثل نماذج احتمال الهزات الارتدادية بعد زلزال رئيسي.

### 2.2 Earthquake early warning

أنظمة الإنذار الزلزالي المبكر ليست تنبؤاً قبل بدء الزلزال. إنها تكتشف الموجات الأولى بعد بدء التمزق، وتستخدم زمن انتقال الموجات ومواقع المحطات لتقدير الاهتزازات اللاحقة في مواقع أخرى. قد توفر مهلة قصيرة لبعض المواقع، وقد لا توفر مهلة مفيدة للمناطق القريبة جداً من المصدر.

يمكن أن تستجيب المخلوقات أو الأجهزة إلى موجة تصل أولاً، إذا كانت قادرة على التقاطها. يجب أن يظل ذلك رصداً لإشارة بدأت بالفعل، لا تنبؤاً غيبياً.

### 2.3 Volcanic forecasting

تسمح بعض البراكين بفترات unrest أطول يمكن خلالها تحديث التوقعات الاحتمالية من شبكات مراقبة مستمرة. قد تجمع الأدلة الزلزالية والجيوفيزيائية وتشوه الأرض والغازات والحرارة والهيدرولوجيا والسجل الجيولوجي. ويمكن تمثيل النتائج كمسارات أو سيناريوهات احتمالية متعددة، وتتغير الاحتمالات مع الأدلة الجديدة.

لا يعني وجود نشاط غير معتاد أن الثوران مؤكد، ولا يعني غياب إشارة واحدة أن الخطر معدوم. تختلف قابلية الرصد وسلوك كل بركان.

### 2.4 External objects and sudden incidents

قد تكون بعض الأجسام الفضائية معروفة ومداراتها قابلة للتتبع لسنوات، وقد تتيح بيانات إضافية تحسين تقدير مسارها واحتمالات اصطدامها. لكن الأجسام الصغيرة أو الخافتة قد تُكتشف متأخرة، وبعض الأجسام لا تكون معروفة قبل دخولها الغلاف الجوي أو وقوع الحدث.

وبالمثل، قد يحدث انفجار مفاجئ أو انهيار أو ظهور كائن غير معروف دون precursor يمكن الاعتماد عليه. عندئذ يكون النظام مسؤولاً عن اكتشاف الإشارة أو الحادث والاستجابة السريعة، لا اختلاق إنذار مسبق لم تكن هناك أدلة تدعمه.

---

## 3. A common Hazard Evidence Record

تستطيع الأنظمة المختلفة نشر evidence records باستخدام عقد عام. هذه أسماء مفاهيمية وليست حقول C نهائية:

- **evidence_id:** هوية الملاحظة أو الدليل.
- **hazard_family:** فئة الخطر أو unknown/unclassified.
- **evidence_kind:** world_state, direct_measurement, propagated_signal, external_tracking, historical_baseline, model_output.
- **observation_status:** observed, inferred, forecast, assumed, unavailable, stale.
- **source_handle / sensor_id:** مصدر البيانات أو الجهاز الذي التقطها.
- **origin_region / observation_location:** المنطقة أو موضع الاستقبال.
- **time_observed / valid_time / time_window:** زمن القياس والفترة التي تخصها المعلومة.
- **world_revision / environment_revision / propagation_revision:** المراجعات التي بُني عليها الدليل.
- **modality:** seismic, airborne, waterborne, ground, structure, visual, thermal, gas, hydrological, meteorological, orbital or other supported channel.
- **measurement / units:** قيمة القياس ووحدتها إذا توفرت.
- **uncertainty / confidence / quality:** عدم اليقين وجودة القياس وحدود الثقة.
- **provenance:** مصدر الدليل وطريقة إنتاجه ومعايرته.

يجب أن يظل الدليل قابلاً للتتبع إلى مصدره. لا تتحول مخرجات نموذج أو تخمين AI إلى world fact من دون اعتماد النظام المالك.

---

## 4. Forecast and warning are different products

### 4.1 Hazard assessment

تقييم الخطر يصف حالة منطقة على مدى طويل نسبياً: نوع الأخطار المحتملة، قابلية التأثر، التعرض، البنية الجيولوجية أو المناخية، وتواتر الأحداث أو نطاق شدتها المحتمل.

يمكن أن يبقى التقييم مرتفعاً حتى عندما لا توجد إشارات على حدث وشيك. لذلك لا ينبغي أن يطلق إنذاراً عاجلاً في كل لحظة.

### 4.2 Probabilistic forecast

التوقع يصف احتمالات أحداث أو سيناريوهات ضمن نافذة زمنية محددة. يجب أن يذكر:

- ما الحدث الذي يقدر احتماله؟
- أين أو ضمن أي منطقة؟
- ما النافذة الزمنية؟
- ما نطاق الشدة/الحجم المحتمل؟
- ما الأدلة والنموذج المستخدمان؟
- ما الثقة وعدم اليقين؟
- متى يجب تحديثه أو إلغاؤه؟

لا يعرض Probability على أنها موعد مضمون. قد تكون هناك عدة نتائج ممكنة باحتمالات مختلفة.

### 4.3 Unrest / anomaly watch

تظهر عندما تتحرك القياسات بعيداً عن خط الأساس المعروف. قد يتطلب ذلك رفع معدل القياس أو تشغيل نماذج إضافية أو طلب قراءة من محطة أخرى. لا تعني anomaly وحدها أن الكارثة مؤكدة.

### 4.4 Early warning

يعتمد على حدث بدأ أو إشارة قابلة للرصد مرتبطة به، ويقدر أي مستقبلات ستتأثر ومتى. يحترم زمن الانتشار والاتصال والمهلة الفعلية. قد يكون إنذاراً لثوانٍ أو دقائق حسب نوع الحدث والمسافة والنظام.

### 4.5 Incident alert

يستخدم عندما يكتشف النظام حدثاً مفاجئاً بدأ بالفعل، مثل انفجار أو اصطدام نيزكي أو انهيار أو حركة كتلة كبيرة أو ظهور مخلوق. يمكن أن يتضمن التحذير «خطر قريب/حدث جارٍ» حتى إذا لم يكن ممكناً إصدار forecast سابق.

---

## 5. Time horizons and update cadence

لا ينبغي دمج كل التقديرات في عداد خطر واحد. تتغير نافذة الزمن حسب الظاهرة:

| Horizon | Example | Main function |
|---|---|---|
| Long-range | سنوات أو عقود في تقييم الصدوع أو تاريخ البركان | تخطيط المناطق والموارد والاستعداد |
| Periodic assessment | يومي/أسبوعي أو حسب نظام العالم | مقارنة اتجاهات القياس وتحديث الاحتمالات |
| Unrest watch | ساعات/أيام أو حسب الظاهرة | رصد التغير غير المعتاد ورفع المراقبة |
| Early warning | ثوانٍ/دقائق عندما تسمح الفيزياء | تنبيه المستقبلين قبل وصول الأثر الأقوى |
| Immediate detection | وقت الحدث أو بعد بدايته | تجنب الخطر المباشر والاستجابة |

هذه أمثلة تصنيفية وليست مواعيد موحدة لكل كارثة. يجب أن يحدد model profile نافذة الزمن ودورية التحديث والحد الأدنى من الأدلة.

---

## 6. Hazard-family evidence adapters

يستخدم كل خطر adapter متخصص يقرأ أدلة المجال المناسب، ثم ينشر النتائج إلى Hazard Assessment.

### 6.1 Seismic / tectonic

- long-term fault slip and geological history.
- region exposure and known fault geometry.
- seismic event history and aftershock sequence models.
- continuous station observations when available.
- P/S/surface-wave arrival estimates after event onset.
- ground deformation or other supported evidence.

المخرج قد يكون long-term probability أو aftershock forecast أو early warning أو confirmed shaking event. لا يسمح العقد بإخراج deterministic date/time/magnitude claim من بيانات plate motion وحدها.

### 6.2 Volcanic

- long-term geological eruption history.
- baseline seismicity, deformation, gas, thermal and hydrological readings.
- changes in event rate, tremor, deformation or gas release.
- scenario/event-tree probabilities.
- evolving eruption style, ash/lava/pyroclastic/lahar impact model when supported.

يحدث التوقع مع ورود بيانات جديدة، وقد يتراجع أو يتصاعد أو يتفرع إلى عدة سيناريوهات.

### 6.3 Flood and hydrological

- rainfall and upstream precipitation.
- water level and rate-of-rise.
- flow/discharge and direction.
- soil saturation, watershed state, channel capacity and blockage.
- dam/ice/landslide interactions if modeled.
- downstream travel-time estimate.

يمكن للخريطة وحقول الانتشار المائي/الصوتي أن تساعد في قراءة الحركة أو الاضطراب، لكنها لا تحل محل حالة مستوى الماء والتدفق المملوكة للنظام الهيدرولوجي.

### 6.4 Avalanche / snow / ice

- snowpack layers and bonding.
- loading, temperature, moisture, slope and terrain.
- crack/fracture evidence and ground vibration.
- moving-mass detection after release.
- runout/impact region estimates.

يجب فصل احتمال عدم الاستقرار عن كشف حركة الانهيار التي بدأت بالفعل.

### 6.5 Wind / water / severe storms

- pressure trend, wind speed/direction/gusts.
- rainfall, visibility, lightning and cloud evidence when available.
- wave, surge, tide, current and water level.
- terrain exposure and path/impact estimates.
- acoustic evidence such as thunder or structural vibration as supplemental observations.

لا يستنتج نوع العاصفة أو قوتها من صوت واحد إذا كانت هناك متغيرات جوية مباشرة لازمة.

### 6.6 Meteoroid / asteroid / external impact

- known-object orbit and observation history.
- trajectory fit and uncertainty updates.
- incoming object visibility/thermal/radar evidence when available.
- atmospheric entry, shock, infrasound, flash and ground-impact signals.
- post-impact crater, debris, fire or secondary effects.

قد يكون الخطر معروفاً مسبقاً من tracking، أو يظهر متأخراً، أو يُكتشف فقط عند الدخول/الاصطدام. الأجسام الصغيرة غير المكتشفة ليست خطأ في نظام الإنذار إذا لم تتوفر إشارة أو بيانات سابقة؛ بل هي حالة sudden incident يجب أن يعالجها incident-response path.

### 6.7 Unknown creature / unclassified biological threat

لا يطلب من نظام البيئة التنبؤ بهوية مخلوق لم يكتشفه أحد. لكنه يستطيع إصدار أدلة غير مصنفة:

- footsteps or contact vibration.
- airborne call / breathing / movement sound.
- vegetation, water or debris disturbance.
- visual/thermal observation if present.
- repeated source movement with estimated direction and confidence.

يبدأ التصنيف كـ unknown biological/environmental disturbance ثم يتطور عند ورود أدلة كافية. لا يمنع عدم معرفة النوع إصدار تحذير خطر قريب إذا كانت شدة الإشارة/الحركة وموقعها تبرر ذلك.

### 6.8 Sudden explosion / collapse / external force

إذا لم توجد إشارات أو حالة مصدر سابقة يمكن رصدها، لا يمكن أن يضمن النظام إنذاراً قبل الحدث. عند بداية الانفجار أو الانهيار، ينشر World Event بسرعة، وتنتشر قنوات الضغط والاهتزاز والحطام والحرارة/الضوء حيث تدعمها الأنظمة. تستجيب المستقبلات وفق أزمنة الوصول وحدودها. ثم تتبع الآثار الثانوية كسلسلة أحداث جديدة.

---

## 7. Warning state, confidence and severity must remain separate

لا نستخدم قيمة واحدة تخلط الاحتمال والشدة والثقة والوقت. يجب أن تحمل التقديرات، حسب ما يتيحه النموذج:

- **likelihood/probability:** احتمال السيناريو ضمن نافذة زمنية واضحة.
- **severity/intensity:** شدة الأثر المحتمل، لا احتمال وقوعه.
- **exposure:** من أو ماذا يقع ضمن المنطقة المتأثرة.
- **vulnerability:** مدى تأثر الجسم/الكيان/البنية.
- **confidence:** جودة الأدلة وصلاحية النموذج.
- **lead_time:** الوقت المتوقع قبل وصول التأثير، إذا أمكن حسابه.
- **local_impact_window:** نطاق زمني أو فترة وصول، وليس لحظة مؤكدة إن لم تكن البيانات تسمح.
- **affected_region / uncertainty_region:** المنطقة المتأثرة والمنطقة المحتملة/عدم يقين الموقع.
- **recommended_action:** نصيحة/إجراء Game Design/Gameplay معتمد.

قد يكون الحدث عالي الشدة ومنخفض الاحتمال؛ وقد يكون الاحتمال مرتفعاً لكن الأثر المحلي ضعيفاً؛ وقد تكون الثقة منخفضة رغم ظهور anomaly. يجب أن تكون هذه الحالات قابلة للتمييز.

---

## 8. Shared evidence, different receivers

### 8.1 One world evidence source

لا نبني خط بيانات خاصاً للاعب وخطاً آخر للمخلوقات. تصدر أنظمة العالم والسجلات والأجهزة والمجسات الأدلة إلى عقود مشتركة ذات IDs وtimestamps وrevisions وprovenance. ويمكن أن تستخدم عدة subsystems هذه الأدلة نفسها والحقول المكانية نفسها.

### 8.2 Receiver-specific access and interpretation

لكن «المصدر نفسه» لا يعني أن كل مستقبل يحصل على نفس القياسات أو يفسرها بالطريقة نفسها:

- جهاز اللاعب لا يتلقى إلا ما يقع ضمن حساسيته ونطاقه واتصاله وموقعه.
- المخلوق لا يتلقى إلا القنوات التي يدعمها ملفه الحيوي والسطح/الوسط الذي يتصل به.
- لاعب يحمل محطة إنذار بعيدة أو يتلقى شبكة محطات قد يحصل على بيانات لمخلوق بري قريب لا يملكها.
- قد يلتقط مخلوق اهتزازاً أرضياً أو مكوناً منخفض التردد لا يستطيع اللاعب إدراكه طبيعياً.
- قد يملك لاعب جهازاً ذا نطاق رصد أوسع من السمع الطبيعي، لكنه يظل محدوداً بمدخلاته ومعايرته.

لا نرسل إلى كل مستقبل كل الأدلة المخفية لمجرد أنها موجودة في الخادم. يحدد World/Network Authority ما هو متاح ومتى، وتحدد Receiver/Sensor Profiles ما يمكن التقاطه. يجب ألا يؤدي التخصيص المحلي إلى تغيير الحدث أو العالم المشترك.

### 8.3 Behavior is a separate consumer

يقوم Hazard Assessment بتقدير الخطر، وPlayer Equipment/UI بعرض التحذير، بينما يقرر AI/Gameplay سلوك المخلوق. يمكن أن يتوقف أو يلتفت أو يهرب أو يحقق أو يحذر أفراداً أخرى، لكن Audio Engine لا يصدر أمراً سلوكياً.

---

## 8.4 One physical truth and derived observations

يستهلك Hazard Assessment وSensors وAI حالة العالم التي يملكها World/Environment/Physics، ويستهلكون حقول الانتشار التي يملكها Acoustic/Physical Propagation. لا ينشئ كل جهاز نسخة من مستوى الماء أو حالة الثلج أو ضغط الغاز أو سلامة الصخر.

يمكن الاحتفاظ بمعلومات مشتقة صغيرة مثل observation أو feature summary أو bearing أو confidence أو warning state، بشرط أن ترتبط بمصدرها وزمنها وworld/propagation revisions وأن يكون لها عمر واضح. هذه ليست نسخة من المحاكاة الفيزيائية. ولا يرى كل مستقبل جميع evidence؛ يحدد الملف الحسي والموقع والاتصال والصلاحيات ما يصل إليه.

## 8.5 Emergent incidents and causal lineage

لا يلزم أن يكون الحدث الثانوي مكتوباً مسبقاً في موقع/وقت محدد. تحدد البيانات والمواد والخصائص والقواعد العامة، ثم تنتج النتيجة عندما تحقق حالة العالم شروط الانتقال الفيزيائي. يمكن أن يسبب اللاعب انهياراً ثلجياً عبر تحميل طبقة ضعيفة، أو يؤدي اندفاع قطيع إلى إضافة حمل غير مخطط، أو ينتج عن حدث طبيعي انهيار ثانوي. يجب أن يحفظ النظام السبب والحدث والنتائج عبر event lineage.

لا يجوز أن يسبب صوت عادي انهياراً لمجرد رفع PCM/mixer volume. إذا كان لمصدر خيالي تأثير ميكانيكي فعلي، فيجب أن يصف emission/pressure/vibration energy والاقتران بالوسط وما يصل إلى المادة. وتشرح الوثيقة 20 الفرق بين النداء الصوتي والاهتزاز/الحمل الميكانيكي، مع نموذج avalanche واقعي وأمثلة emergent chains.

## 9. Preparedness is not safety

تساعد التقييمات طويلة الأمد والقياسات المستمرة وأجهزة الإنذار والاحتياطات على تقليل التعرض والضرر، لكنها لا تجعل المنطقة آمنة بشكل مطلق.

يجب أن يحافظ تصميم اللعب على:
- مناطق ذات خطر معروف وتوقعات قابلة للتحديث.
- مناطق تبدو مستقرة لكن لها أخطار نادرة.
- حوادث مفاجئة دون precursor قابل للرصد.
- فقدان أجهزة أو انقطاع شبكة أو قراءات غير مكتملة.
- نتائج تتجاوز التوقع السابق أو تحدث في مكان غير متوقع.
- خيارات إعداد/مسارات/مخابئ تقلل الخطر دون ضمان النجاة.

لا ينبغي أن يخدع الجهاز اللاعب بعبارة «آمن تماماً» اعتماداً على غياب الإنذار. الأفضل أن يوضح «لا توجد مؤشرات نشطة الآن ضمن نطاق القياس» أو «التغطية غير كافية».

---

## 10. Evidence fusion and revision handling

- يمكن دمج الأدلة من sensors متعددة، لكن مع الاحتفاظ بالهوية والمصدر والتوقيت وعدم اليقين لكل دليل.
- لا تعامل القياسات المترابطة من نفس المصدر على أنها أدلة مستقلة بالكامل.
- لا تخلط observation مع model output أو historical baseline.
- استخدم hysteresis لتجنب تغيير حالة التحذير باستمرار بسبب ضوضاء القياس.
- يجب أن تحمل كل نتيجة world/environment/propagation revision وvalid-time.
- ترفض أو تخفض درجة الثقة عند وصول بيانات قديمة أو تعارض مصادر غير محلول.
- عند فقدان مستشعر أو محطة، تصبح التغطية degraded/unknown، لا hazard-free.
- يجب حفظ event lineage عندما يؤدي الخطر إلى ثانويات كالسقوط والانهيار والفيضان والحريق.

---

## 11. Multiplayer authority

- World Hazard Assessment يستهلك الحالة المشتركة المصرح بها.
- لا يحق للعميل أن يغير احتمال الخطر العالمي أو يخلق كارثة مشتركة من قراءة محلية غير موثقة.
- يمكن لملاحظة جهاز اللاعب أن تنتج تحذيراً محلياً فورياً؛ وإذا أثرت في Gameplay المشترك يجب إرسال observation موثوقة إلى Authority للتحقق.
- شبكات المحطات المشتركة تنشر القياسات/النتائج المصرح بها مع timestamps وquality.
- كل لاعب يرى التحذير الذي تسمح به أجهزته ومعلوماته وصلاحيات العالم، وليس نسخة متطابقة بالضرورة.
- يظل AI البيئي والمخلوقات مستقبلاً من العالم المشترك، لا من PCM اللاعب أو جهازه.
- الأحداث المفاجئة تنشر كـ world events واحدة، ثم تتوزع الموجات والنتائج حسب الموقع والقنوات.

---

## 12. Verification scenarios

1. تقييم طويل الأمد لصدع زلزالي يعرض احتمالاً زمنياً دون موعد مؤكد.
2. تحديث aftershock forecast بعد حدث رئيسي مع تغيير النتيجة عند وصول بيانات جديدة.
3. نظام إنذار زلزالي يرصد حدثاً بدأ ويصدر تحذيراً لبعض المواقع قبل وصول الموجات الأقوى، مع blind-zone قرب المصدر.
4. نموذج بركاني يحتفظ baseline هادئاً ثم يرفع unrest status عند تغير عدة قنوات، ويغير الاحتمالات مع الأدلة.
5. نموذج فيضان يدمج المطر ومستوى الماء ومعدل الارتفاع والتدفق ويقدر زمن وصول تقريبي عند توفر البيانات.
6. نموذج ثلجي يميز خطر عدم الاستقرار عن رصد كتلة بدأت بالتحرك.
7. جسم فضائي معروف يمكن تعقب مداره على مدى طويل؛ جسم صغير غير مكتشف يمر عبر sudden-incident path.
8. ظهور مخلوق غير معروف يولد unknown disturbance evidence قبل اكتمال تصنيفه، دون ادعاء معرفة مسبقة بنوعه.
9. انفجار مفاجئ دون precursor لا ينتج warning سابقاً، لكن يصدر incident alert عند بدء الموجة/الأثر.
10. نفس evidence record لا يصل إلى كل اللاعبين/المخلوقات بالتساوي؛ receiver location/profile/equipment يحدد النتيجة.
11. جهاز لاعب يحصل على forecast بعيد المدى، بينما مخلوق قريب يلتقط اهتزازاً محلياً آنياً لا يسمعه اللاعب.
12. مخلوقان من النوع نفسه يختلفان في detection/attention مع بقاء العالم والحدث واحدين.
13. تعارض أو تأخر قياس محطة يغير confidence ويمنع تطبيق stale result.
14. تغطية مستشعر مفقودة تظهر كـ unknown/degraded لا كمنطقة آمنة.
15. قياس محلي غير موثوق لا يستطيع تغيير hazard state أو event replication على الخادم.
16. لا يعرقل hazard fusion أو sensor processing Audio Callback.
17. preparedness actions تقلل exposure/vulnerability في اختبارات Gameplay دون أن تلغي hazard probability أو تضمن الأمان.

---

## 13. Open decisions

- ما فئات hazard models المطلوبة فعلياً لكل خريطة/منطقة؟
- هل تكون هناك شبكة محطات ثابتة في العالم، وما مدى اتصالها وتغطيتها؟
- ما مصادر البيانات الخارجية التي ستدخل العالم، وهل هي جزء من gameplay أم خلفية محاكاة؟
- ما النطاقات الزمنية ودورية التحديث المناسبة لكل hazard adapter؟
- ما سياسة دمج الأدلة المترابطة أو المتعارضة؟
- ما العتبات التي تغير مستوى التحذير، وكيف نزن false positives/false negatives؟
- ما الصلاحيات التي تسمح لمحطة/لاعب بنشر observation ذات أثر مشترك؟
- متى يستطيع AI إرسال تحذير صوتي أو اجتماعي إلى مخلوقات أخرى؟
- كيف نميز تغيراً بيئياً عادياً عن حدث غير معروف لا نملك له classifier بعد؟
- كيف تعرض واجهة اللاعب غياب التغطية أو ضعف الثقة من دون إيهامه بالأمان؟

---

## 14. Research references

- [USGS — Earthquake early warning, forecasts, probabilities and prediction](https://www.usgs.gov/faqs/what-difference-between-earthquake-early-warning-earthquake-forecasts-earthquake-probabilities): يميز احتمالات الخطر طويلة الأمد والتوقعات والإنذار بعد بدء الزلزال عن التنبؤ الحتمي بموعد وموقع ومقدار.
- [USGS — Can you predict earthquakes?](https://www.usgs.gov/faqs/can-you-predict-earthquakes): يوضح حدود التنبؤ الزلزالي الحتمي، وأن بعض المؤشرات الأولية لا تتبعها زلازل كبيرة في معظم الحالات.
- [USGS — Volcano monitoring and forecasts](https://www.usgs.gov/programs/VHP/vhp-uses-monitoring-data-and-volcanic-history-forecast-eruptions): يشرح استخدام التاريخ الجيولوجي والمراقبة الحية والاحتمالات وسيناريوهات النشاط البركاني.
- [USGS — Monitoring Cascade Volcanoes](https://www.usgs.gov/observatories/cvo/science/monitoring-cascade-volcanoes): يشرح تعدد التخصصات والأجهزة المطلوبة لفهم النشاط البركاني.
- [NASA/JPL — Asteroid Watch](https://www.jpl.nasa.gov/asteroid-watch/): يوضح تتبع الأجسام المعروفة وتحسين المدارات مع تزايد الملاحظات.
- [NASA — Small asteroid impact detection example](https://www.nasa.gov/solar-system/nasa-system-predicts-impact-of-small-asteroid/): مثال على جسم صغير لا يصبح قابلاً للرصد إلا في الساعات الأخيرة قبل دخوله/اصطدامه.

---

**End of CRE-AUDIO-020 — Version 0.2.0**
