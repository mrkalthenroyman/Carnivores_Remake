# Audio Engine — Development Environment and Executable Foundation

**Document ID:** CRE-AUDIO-025  
**Version:** 0.8.0  
**Status:** Active execution plan; initial Windows x86_64 UCRT64 toolchain, C23 probe, and CMake/Ninja configure/build verified; BUILD-001 complete  
**Last updated:** 2026-12-20

## 1. Purpose and scope

تحدد هذه الوثيقة الانتقال من المواصفات إلى بيئة تطوير C قابلة لإعادة الإنتاج، ثم إلى بنية تنفيذية أولية لمحرك Audio Engine.

هذه المرحلة لا تبدأ بمحاكاة الانتشار أو الكهوف أو الذكاء الاصطناعي. هدفها إنشاء أساس هندسي يمكن توسيعه دون خلط منطق المحرك بواجهات Windows أو Android، ودون إدخال مكتبات أو أنظمة فرعية قبل الحاجة إليها.

نميز بين:
- **Toolchain setup:** تثبيت والتحقق من المترجم وأدوات البناء والتصحيح.
- **Build foundation:** مشروع C قابل للتكوين والبناء بصورة متكررة.
- **Executable foundation:** برنامج تأسيسي صغير ودورة حياة واضحة للمحرك.
- **Audio functionality:** الإخراج الصوتي والموارد والمزج، وهي مراحل لاحقة بعد تثبيت الواجهات الضرورية.

وجود هذه الخطة لا يعني أن الأدوات ثُبتت على جهاز المطور أو أن المحرك أصبح قابلاً للبناء.

## 2. Verified project constraints

- لغة التنفيذ المستهدفة: C؛ يجب اختيار معيار محدد والتحقق من المترجم فعلياً.
- عائلات الأهداف المخططة: Windows Desktop وLinux وmacOS وiOS وiPadOS وAndroid وHarmonyOS، مع Windows Phone/Windows 10 Mobile كهدف legacy بحثي منفصل.
- أول هدف تنفيذ فعلي: Windows x64 على جهاز التطوير الحالي.
- يجب التعامل مع OS/Platform وCPU architecture وABI وSDK/toolchain كأبعاد مستقلة؛ لا ننشئ حاصل ضرب افتراضياً لكل التركيبات.
- مصفوفة الأهداف الرسمية ومستويات النضج محفوظة في [Shared Platform Layer](../../../shared/platform/README.md).
- 32-bit لا يُفرض على الأنظمة التي لا تدعمه؛ macOS وiOS/iPadOS الحديثة أهداف 64-bit فقط، بينما Android وHarmonyOS وLinux وWindows لها مصفوفات ABIs خاصة بكل SDK.
- يجب عزل تفاصيل نظام التشغيل وجهاز الصوت داخل Platform/Backend.
- يجب أن تبقى Core مستقلة عن WASAPI أو XAudio2 أو أي API آخر.
- لا نمزج object files أو static libraries مبنية لبيئات CRT/ABI مختلفة مثل UCRT وMSVCRT دون عقد توافق صريح.
- نتبع سياسة الاختبارات ذات الطبقات الأربع: مراجعة الكود والتجارب والتحقق المرحلي مسموحة أثناء التطوير؛ التأهيل الشامل يبدأ عند `1.0.0-rc1`.

**Host baseline previously recorded:** Windows 10 x64, build 19045. يجب إعادة تسجيل الإصدارات الفعلية للأدوات من الجهاز قبل اعتمادها نهائياً.

## 3. Toolchain evaluation and recommendation

### 3.1 Primary compiler candidate — GCC / MSYS2 UCRT64

التوصية الحالية هي **MSYS2 UCRT64 + GCC 16.x** بوصفهما البيئة والمترجم الأساسيين لنسخة Windows الأولى.

الأسباب:
- MSYS2 يدعم بيئة التطوير على Windows 10 x64 ابتداءً من الإصدار 1809.
- UCRT64 يستخدم mingw-w64 مع Universal C Runtime، والمتوفر ضمن Windows 10 وما بعده.
- GCC يوفر وضع ISO C23 باستخدام `-std=c23`؛ وضع C23 متوفر في GCC منذ الإصدارات الحديثة، وتعرض حزمة MSYS2 الحالية GCC 16.2.0 وقت إعداد الوثيقة.
- تتوفر حزم GCC وCMake وNinja وGDB في مستودع MSYS2.
- ينتج ملفات Windows تنفيذية أصلية، ولا يفرض تشغيل المحرك داخل بيئة POSIX فرعية.

**Adoption status:** Adopted for the initial Windows x86_64 UCRT64 development target on 2026-12-20. The recorded GCC 16.2.0 toolchain, exact package versions, bounded C23 feature probe and initial repository CMake/Ninja configure/build are verified for Windows x86_64.

### 3.2 Secondary compiler candidate — Clang/LLVM

نحتفظ ببيئة **MSYS2 CLANG64** كمترجم ثانوي للمراجعة والتوافق، لا كمترجم أساسي في البداية.

- Clang يقبل `-std=c23`، لكن جدول توافقه الرسمي يصف دعم C23 بأنه جزئي؛ لذلك لا نفترض تطابقه الكامل مع GCC.
- توثيق MSYS2 يذكر توفر AddressSanitizer في بيئة LLVM/Clang.
- لا نفترض توفر sanitizer runtimes في GCC-based MinGW toolchains؛ لذلك لا نضع `-fsanitize=address,undefined` في إعداد GCC UCRT64 دون تحقق.

عند إدخال Clang لاحقاً، نختبر كل sanitizer بصورة مستقلة، ونتحقق من توافق CRT والـlinker والـruntime. لا نخلط مخرجات toolchains مختلفة في build واحد دون عقد ABI واضح.

### 3.3 Why MSVC is not the first toolchain

لا نوصي حالياً بجعل Visual Studio 2026 بيئة المشروع الأساسية: متطلبات النظام المنشورة له تسرد Windows 11 وأنظمة Windows Server المدعومة، ولا تسرد Windows 10. كما تسرد وثائق خيارات معيار C في MSVC C11 وC17 و`clatest`، ولا تعرض وضعاً صريحاً مستقراً مماثلاً لـGCC `-std=c23`.

يمكن إعادة تقييم MSVC إذا تغير نظام التشغيل أو متطلبات التوزيع أو دعم C23؛ لكنه ليس شرطاً لبدء المشروع.

## 4. Build system

### 4.1 CMake

التوصية هي اعتماد **CMake** بوصفه وصف البناء الموحد:
- تعريف الأهداف والمصادر والواجهات والاعتماديات في `CMakeLists.txt`.
- عدم ربط المشروع بمحرر أو IDE.
- استخدام إعدادات target-level بدلاً من متغيرات عامة غير مضبوطة.
- استخدام `C_STANDARD 23` و`C_STANDARD_REQUIRED YES` و`C_EXTENSIONS NO` لكل هدف C بعد اعتماد C23 محلياً؛ هذا يمنع خفض معيار اللغة بصمت.
- يدعم CMake قيمة C23 في `C_STANDARD` منذ الإصدار 3.21.

### 4.2 Ninja

التوصية هي استخدام **Ninja** مع CMake في البداية. CMake هو وصف البناء، وNinja ينفذ أوامر البناء. ويمكن إنشاء ملفات Ninja على Windows والمنصات الرئيسية.

### 4.3 CMake Presets and target tuples

بعد تثبيت الأدوات والتحقق من مساراتها، نضيف `CMakePresets.json` بأسماء تصف المنصة والمعمارية والإعداد، مثل `windows-x86_64-debug` و`windows-x86_64-release`، ثم أهداف Linux وAndroid وApple وHarmonyOS عندما تتوفر toolchains/SDKs اللازمة. يمكن استخدام preset مستقل لكل ABI؛ ولا نعيد استخدام build directory أو CMake cache بين أهداف مختلفة.

كل preset يستدعي toolchain/SDK المناسب ويختار ملفات المصدر المشتركة ومحولات الهدف المطلوب فقط. المصفوفة الكاملة ومستويات دعمها في [Shared Platform Layer](../../../shared/platform/README.md). لا نضيف presets بمسارات محلية مطلقة، ولا نزعم تهيئة هدف قبل توفر toolchain/SDK الخاص به.

## 5. Windows environment setup

### 5.1 Install and update MSYS2

1. استخدم مثبت MSYS2 الرسمي لإصدار Windows x64.
2. افتح اختصار **MSYS2 UCRT64** من قائمة Start، وليس MSYS أو MINGW64.
3. حدّث النظام وقاعدة الحزم:

```bash
pacman -Syu
```

إذا طلبت الأداة إغلاق النافذة، أغلقها وافتح MSYS2 UCRT64 مجدداً، ثم أكمل التحديث بحسب الرسالة.

### 5.2 Install initial tools

من نافذة MSYS2 UCRT64 نفسها:

```bash
pacman -S --needed \
  mingw-w64-ucrt-x86_64-gcc \
  mingw-w64-ucrt-x86_64-gdb \
  mingw-w64-ucrt-x86_64-cmake \
  mingw-w64-ucrt-x86_64-ninja
```

لا نثبت Clang أو مكتبات صوت أو DSP في هذه الخطوة؛ نضيفها عندما يظهر احتياج فعلي وتُراجع ملاءمتها.

### 5.3 Capture tool versions

نفّذ الأوامر التالية واحفظ المخرجات كما تظهر:

```bash
gcc --version
gcc -dumpmachine
cmake --version
ninja --version
gdb --version
pacman -Q mingw-w64-ucrt-x86_64-gcc
pacman -Q mingw-w64-ucrt-x86_64-cmake
pacman -Q mingw-w64-ucrt-x86_64-ninja
pacman -Q mingw-w64-ucrt-x86_64-gdb
```

المتوقع أن يكون target triple من عائلة `x86_64-w64-mingw32`. نسجل النتيجة الحقيقية ولا نستبدلها بالقيمة المتوقعة.

### 5.4 Initial Windows UCRT64 toolchain capture

**Capture status:** Initial command-line verification received from the developer on 2026-12-20. The commands ran in the MSYS2 UCRT64 shell and returned:

| Command | Observed output | Evidence status |
|---|---|---|
| gcc --version | GCC 16.2.0 (Rev7, built by MSYS2 project) | Version output captured |
| gcc -dumpmachine | x86_64-w64-mingw32 | Native target triple captured |
| cmake --version | CMake 4.5.2 | Version output captured |
| ninja --version | Ninja 1.13.2 | Version output captured |
| gdb --version | GDB 18.1 | Version output captured |

This confirms that the four tools are callable from the UCRT64 shell and that GCC reports the expected 64-bit Windows MinGW target. The developer subsequently supplied the exact installed package records:

| MSYS2 package | Installed package version |
|---|---:|
| mingw-w64-ucrt-x86_64-gcc | 16.2.0-7 |
| mingw-w64-ucrt-x86_64-cmake | 4.5.2-1 |
| mingw-w64-ucrt-x86_64-ninja | 1.13.2-1 |
| mingw-w64-ucrt-x86_64-gdb | 18.1-4 |

The command and package records together establish the initial Windows UCRT64 tool installation/version baseline. They do not prove the C23 probe or verify a repository project build.

### 5.5 C23 feature probe


أنشئ ملفاً مؤقتاً خارج المستودع ثم ابنِه وشغّله:

```bash
cat > /tmp/audio_c23_probe.c <<'EOF'
#include <limits.h>

static_assert(CHAR_BIT == 8, "Unexpected byte width");

int main(void)
{
    bool ready = true;
    return ready ? 0 : 1;
}
EOF

gcc -std=c23 -Wall -Wextra -Wpedantic -pedantic-errors -Werror \
    /tmp/audio_c23_probe.c -o /tmp/audio_c23_probe.exe

/tmp/audio_c23_probe.exe
```

النتيجة المطلوبة: نجاح الترجمة والربط والتشغيل دون رسائل خطأ. هذا probe محدود لوضع المترجم وبعض مفردات C23، وليس اختباراً للمحرك أو دليلاً على دعم كل خصائص المعيار.

**Observed result supplied by the developer (2026-12-20):**

| Check | Output |
|---|---|
| GCC C23 compile and link | `C23_COMPILE=PASS` |
| Probe executable | `C23_RUN_EXIT=0` |

The documented probe therefore compiled, linked and ran successfully with the selected UCRT64 GCC toolchain. It verifies the tested C23 language-mode features (`static_assert` and the C23 `bool` keyword) and the Windows x86_64 executable path. It is a narrow compiler probe, not a comprehensive C23 conformance suite and not an Audio Engine build.

## 6. Compiler diagnostics and flags

لا ننقل مجموعة الأعلام السابقة بأكملها إلى Windows دون فرز.

### 6.1 Initial warning baseline candidate

بعد التحقق من المترجم، نقيّم هذه المجموعة على أهداف المحرك:

```text
-std=c23
-Wall
-Wextra
-Wpedantic
-Wconversion
-Wsign-conversion
-Wshadow
-Wstrict-prototypes
-Wmissing-prototypes
-Wformat=2
```

يمكن إضافة `-Wundef` وغيرها بعد المراجعة. نفعّل `-Werror` عندما يصبح مستوى التحذيرات مستقراً ولا ينتج ضجيجاً غير مفيد من الملفات الخارجية.

### 6.2 Toolchain-specific analysis

- `-fanalyzer` تحليل ساكن خاص بـGCC؛ يوضع في إعداد منفصل.
- يمكن تقييم Clang Static Analyzer عند إضافة CLANG64.
- لا يثبت نجاح التحليل الساكن صحة التنفيذ وقت التشغيل.

### 6.3 Flags not copied blindly

- لا نفترض أن `-fsanitize=address,undefined` يعمل مع GCC MinGW. نختبر ASan من خلال Clang/LLVM لاحقاً، ونتحقق من كل sanitizer على حدة.
- `-D_FORTIFY_SOURCE=3` مرتبط بآليات fortification في مكتبات C مثل glibc، ولا يُنقل إلى UCRT64 كإعداد عام.
- `-O2` لبناء Release بعد تحديد إعداد Debug؛ لا نستخدمه بدلاً من معلومات التصحيح.
- `-ftrivial-auto-var-init=zero` ليس إعداداً افتراضياً؛ لأن التصفير قد يخفي أخطاء تهيئة نحتاج إلى كشفها.
- نقيّم `-fstack-protector-strong` وخيارات hardening الأخرى حسب دعم المترجم والـruntime والهدف.

## 7. Proposed executable architecture

هذه شجرة مستهدفة وليست مجلدات يجب إنشاؤها فارغة. نضيف المسارات عندما يكون لها محتوى حقيقي:

```text
engines/audio-engine/
├── CMakeLists.txt
├── CMakePresets.json
├── cmake/
├── include/
│   └── audio_engine/
├── src/
│   ├── core/
│   ├── platform/
│   │   └── windows/
│   ├── backend/
│   ├── resources/
│   ├── mixer/
│   ├── dsp/
│   ├── spatial/
│   └── acoustics/
├── tests/
├── tools/
└── journal/
```

قواعد الملكية:
- `include/audio_engine/` للواجهات العامة التي يستهلكها التطبيق المضيف.
- `src/core/` لدورة الحياة والحالة والأخطاء والإعدادات والعقود الداخلية المشتركة.
- `src/platform/windows/` لتفاصيل Windows التي لا تتسرب إلى Core.
- `src/backend/` لواجهات ومهايئات الإخراج الصوتي؛ لم يُحسم Backend بعد.
- مجلدات resources/mixer/DSP/spatial/acoustics تضاف عندما يبدأ تنفيذ كل نظام.
- تبقى وثائق الأدلة في `journal/` منفصلة عن الاختبارات التنفيذية التي قد توضع لاحقاً في `tests/`.
- لا نكرر الأنظمة التي ستكون ملكيتها مشتركة تحت `shared/`.
- لا ننشئ ملفات أو مجلدات فارغة لمجرد مطابقة الرسم.
- `src/build_probe.c` is a temporary BUILD-001 compile sentinel only; it is not a Core module, public API, runtime bootstrap or audio feature. Replace it when ARCH-001 defines the first meaningful implementation unit.

## 8. Initial runtime contract to design

قبل كتابة واجهة عامة، نصمم ونراجع:
- **Ownership:** من ينشئ engine handle ومن يملكه ومن يحرره.
- **Lifecycle:** تسلسل أولي للمراجعة: create → configure → initialize → start → stop → shutdown → destroy.
- **States:** حالات معلومة وانتقالات مسموحة تمنع التهيئة أو الإغلاق غير الصحيح.
- **Errors:** رموز نتيجة ثابتة ومسار تشخيص يحفظ سبب الفشل.
- **Configuration:** فصل إعدادات البناء عن إعدادات التشغيل ومحتوى العالم.
- **Threading:** لا نضيف scheduler أو أقفالاً معقدة قبل الحاجة؛ لكن Audio Callback لا ينفذ I/O أو تحميل ملفات أو انتظاراً أو تخصيصات غير محدودة.
- **Backend boundary:** Core يتعامل مع عقد محايد ولا يستدعي Windows Audio API مباشرة.
- **C ABI:** prototypes كاملة وأنواع واضحة وإخفاء التفاصيل الداخلية باستخدام opaque handles عند الحاجة.

الأسماء النهائية للدوال والأنواع، وتفاصيل الحالات، واختيار static/shared library تبقى قرارات مستقلة.

## 9. Multi-platform source and adapter strategy

تُطبق سياسة المشروع المشتركة الموثقة في [Shared Platform Layer](../../../shared/platform/README.md): شجرة مصدر واحدة، واختيار OS/ABI وقت إعداد البناء، وترجمة code common مع Adapter/overrides الهدف المختار فقط. لا نترجم adapters غير المستهدفة، ولا نجعل المنطق الصوتي يعرف أسماء الأنظمة.

### First implementation target — Windows x86_64

يبدأ التحقق العملي على Windows x64 داخل MSYS2 UCRT64. وبعد استقرار Core، نوسع المصفوفة تدريجياً بدلاً من محاولة تشغيل جميع المنصات في أول build.

### Planned platform families

- Windows Desktop: x86, x86_64, ARM64؛ وARM32 فقط لملفات legacy/IoT محددة.
- Linux: x86, x86_64, ARMv7-A, AArch64 مع تحديد libc والتوزيعة والحد الأدنى للنظام.
- macOS: x86_64 وarm64؛ Universal binary عند الحاجة. لا يوجد هدف حديث 32-bit.
- iOS وiPadOS: arm64 للأجهزة؛ المحاكيات أهداف منفصلة ولا تمثل دعم تطبيقات 32-bit.
- Android: armeabi-v7a وarm64-v8a وx86 وx86_64، مع مراعاة شرط 64-bit لقنوات Google Play.
- HarmonyOS: armeabi-v7a وarm64-v8a وx86_64 بحسب Huawei NDK والـSDK وطريق البناء الفعلي.
- Windows Phone/Windows 10 Mobile: مسار legacy/archival منفصل لا يدخل في أهداف الإنتاج الحديثة.

لا يعني إدراج هدف في هذه الخطة أنه قابل للبناء أو التشغيل الآن. لكل هدف مستوى نضج مستقل من Architecture Planned إلى Distribution Verified. يتطلب بناء Apple SDK الأصلي الوصول إلى بيئة macOS/Xcode؛ جهاز Windows وحده لا يحقق دورة البناء والتحقق الأصلية.

### Audio backend selection remains separate

بعد تحديد حدود Backend، نقارن خيارات إخراج الصوت داخل كل platform family وفق دعم النظام والكمون والـbuffering وفقد الجهاز واستعادته والأجهزة ومعدلات العينة والقنوات والاعتماديات والترخيص والصيانة. لا تعتمد هذه الوثيقة WASAPI أو XAudio2 أو AAudio أو Core Audio أو غيرها بعد.

## 10. Hosted, emulated and remote-device validation strategy

لا يشترط اختبار كل منصة امتلاك جهاز فعلي محلياً. سنستخدم بيئات CI المستضافة والمحاكيات والمحاكيات الافتراضية والأجهزة السحابية الحقيقية كلما كانت متاحة، مع تحديد ما تثبته كل بيئة وما لا تثبته. العقد المرجعي وحدود الأدلة موجودان في [Shared Platform Layer — Validation Environments](../../../shared/platform/README.md#11-validation-through-hosted-runners-emulators-and-remote-devices).

الترتيب المقترح للتحقق من كل هدف:
1. **Configure / cross-compile:** إثبات أن CMake وtoolchain وSDK يختاران ABI والمصادر الصحيحة.
2. **Compile / link:** إثبات ترجمة الملفات المشتركة وAdapter المحدد وربطهما للهدف.
3. **Hosted native OS runner:** تشغيل فحوص محدودة على VM/runner مطابق قدر الإمكان للهدف.
4. **Emulator / simulator:** التحقق من واجهات النظام ودورة الحياة والتدفقات الوظيفية التي يدعمها المحاكي.
5. **Remote physical device:** التحقق من تكامل الجهاز الفعلي عندما يكون الجهاز بعيداً أو غير متوفر محلياً.
6. **Local physical device / distribution:** تأكيد السلوك النهائي والتعبئة والتوقيع والتثبيت عند الحاجة.

لا نساوي بين هذه المستويات: نجاح cross-compilation لا يثبت التشغيل، ونتيجة المحاكي لا تثبت أداء العتاد أو استهلاك الطاقة أو سلوك driver حقيقي. بالنسبة للصوت، نسجل تحديداً هل جرى استدعاء API فقط، أو استخدام endpoint افتراضي، أو إخراج فعلي إلى جهاز صوتي؛ ولا نستخدم المحاكيات أو زمن CI لإعلان latency أو جودة صوت إنتاجية.

الخيارات الأولية التي سنعيد فحص توافرها عند إعداد CI هي:
- GitHub-hosted runners لأنظمة Windows وLinux وmacOS، بما فيها صور x64 وبعض صور ARM64؛ ويجب تسجيل runner label والصورة وإصدارات SDK الفعلية. لا نفترض أن `latest` اسم صورة ثابت.
- Xcode Simulator على مضيف macOS لاختبارات iOS/iPadOS الوظيفية، مع اختبار الأجهزة الفعلية لاحقاً.
- Android Studio Emulator، ثم Google Cloud Developer Device Platform للأجهزة البعيدة عند الحاجة. الخدمة الجديدة Preview وتحتاج مراجعة دعم الأجهزة والتكلفة؛ Firebase Test Lab مقرر إيقافه في 2027-09-30، ولذلك لا نعتمده كأساس طويل الأمد.
- DevEco Studio Emulator، ثم Huawei Remote Device للوصول السحابي إلى أجهزة HarmonyOS فعلية.
- Windows Phone يظل مساراً أرشيفياً؛ لا نضعه ضمن CI أو بوابة إصدار حديثة.

تُسجل في كل نتيجة: target tuple، نوع البيئة، المضيف/المزود، صورة النظام وإصدارها، SDK/toolchain، نوع الجهاز أو المحاكي، نطاق الاختبار والاستثناءات والآثار والتكلفة/الحصة عند انطباقها.

هذه خطة اختيار بيئات فقط. لم تُنشأ بعد أي workflow أو حساب سحابي ولم يُنفذ أي بناء أو جلسة محاكاة متعددة المنصات.

## 11. Phased execution and exit gates

| ID | Work | Exit evidence |
|---|---|---|
| ENV-01 | Install/update MSYS2 UCRT64 and initial tools | Actual tool/package versions captured from the PC |
| ENV-02 | Verify C23 mode and native x64 target | C23 probe builds and runs; output is recorded |
| BUILD-01 | Establish CMake project and Ninja presets | Clean configure/build from a fresh build directory |
| ARCH-01 | Finalize source/header boundaries | Reviewed source tree and module ownership map |
| API-01 | Design public C API, error model and ownership | Reviewed API contract |
| RT-01 | Define runtime lifecycle and state transitions | Lifecycle and failure-path contract reviewed |
| EXE-01 | Build minimal bootstrap executable | Reproducible program starts, reports state and exits cleanly |
| WIN-01 | Compare Windows audio output APIs | Backend decision record |
| WIN-02 | Implement bounded Windows output proof of concept | Simple output path with targeted verification record |
| AND-01 | Validate Core with Android NDK Clang | Separate Android configure/build evidence |
| CLOUD-01 | Select and configure hosted/virtual/remote validation environments | Exact provider, runner/image/device and evidence limits recorded before use |

إن بناء وتشغيل bootstrap يعد تحققاً من الطبقة الثالثة ضمن سياسة الاختبارات، ولا يبدأ حملة التأهيل الشامل للمحرك.

## 12. Immediate next action

اكتملت بوابات ENV-01/02/03 للهدف الأول Windows x86_64، واكتملت الآن أيضاً مهمة **BUILD-001 — Done / Verified** بعد نجاح إعداد CMake وبناء Ninja النظيف من مجلد Debug أُزيل قبل التنفيذ.

**Next task: ARCH-001** — review and finalize the public/internal source layout and dependency boundaries. The build sentinel remains temporary until the first real implementation unit is selected. API-001 and RT-001 remain subsequent design gates; no public API, runtime lifecycle implementation or audio backend is implied by BUILD-001.

The comprehensive Audio Engine qualification gate remains unchanged: it begins at `1.0.0-rc1`. This incremental build verification does not start that campaign.

## 13. BUILD-001 — CMake/Ninja configure and build verification

**Recorded:** 2026-12-20  
**Status:** Done / Verified — initial native Windows x86_64 Debug target only.  
**Branch:** `build/audio-engine-cmake-foundation`

The developer cloned the focused branch from GitHub and ran the clean Debug configure/build from the MSYS2 UCRT64 shell, after removing the preset's build directory:

```bash
cd engines/audio-engine
rm -rf ../../out/audio-engine/windows-x86_64-debug
cmake --preset windows-x86_64-debug
cmake --build --preset windows-x86_64-debug --verbose
```

Observed configure results:
- CMake identified the C compiler as GNU 16.2.0.
- Compiler ABI detection completed successfully.
- C compile-feature detection completed successfully.
- CMake completed configuration and generation and wrote the Ninja build files to `out/audio-engine/windows-x86_64-debug`.

Observed Ninja build results:
- Step `[1/2]` compiled `src/build_probe.c` using the UCRT64 `cc.exe`, with `-g -std=c2x`.
- Step `[2/2]` created `libaudio_engine_build_probe.a` using `ar.exe` and `ranlib.exe`.
- Ninja returned control to the shell prompt without a reported compiler, archiver or linker error. The pasted transcript did not include a separate numeric `echo $?` line.

**C23 flag clarification:** the generated compile command contains `-std=c2x`, not the newer spelling `-std=c23`. GCC 16.2 documents `c2x` as a deprecated alias for the ISO C23 mode; therefore the observed command still selects C23, and is consistent with CMake's GNU compiler mapping for `C_STANDARD 23`. This is a naming transition, not a fallback to C17 or an older standard.

The developer repeated the configure/build after an unnecessary nested `cd engines/audio-engine` failed because the shell was already in that directory. Bash continued with the following commands; the configure/build output repeated successfully from the correct working directory. The navigation error did not invalidate the build result.

**Scope and limitations:** this verifies fresh CMake configuration and compilation/link-archive creation for the one Windows x86_64 Debug preset. It does not verify the Release preset, a runnable engine executable, runtime lifecycle, audio-device output, any other platform/ABI, or comprehensive Audio Engine qualification. The static-library target is a temporary compile sentinel, not implemented engine functionality.

## 14. References

## 14. References

- [MSYS2 — Supported Windows Versions](https://www.msys2.org/docs/windows_support/)
- [MSYS2 — Environments and CRT distinctions](https://www.msys2.org/docs/environments/)
- [MSYS2 — Getting Started](https://www.msys2.org/)
- [GCC — C Status and C23 Support](https://gcc.gnu.org/projects/c-status.html)
- [MSYS2 package — UCRT64 GCC](https://packages.msys2.org/packages/mingw-w64-ucrt-x86_64-gcc)
- [MSYS2 package — UCRT64 CMake](https://packages.msys2.org/packages/mingw-w64-ucrt-x86_64-cmake)
- [MSYS2 package — UCRT64 Ninja](https://packages.msys2.org/packages/mingw-w64-ucrt-x86_64-ninja)
- [MSYS2 package — UCRT64 GDB](https://packages.msys2.org/packages/mingw-w64-ucrt-x86_64-gdb)
- [Clang — C Language Support Status](https://clang.llvm.org/c_status.html)
- [CMake — C_STANDARD](https://cmake.org/cmake/help/latest/prop_tgt/C_STANDARD.html)
- [CMake — Ninja Generator](https://cmake.org/cmake/help/latest/generator/Ninja.html)
- [Android NDK — CMake](https://developer.android.com/ndk/guides/cmake)
- [Visual Studio 2026 — System Requirements](https://learn.microsoft.com/en-us/visualstudio/releases/2026/VS-system-requirements)
- [MSVC — C and C++ Standard Options](https://learn.microsoft.com/en-us/cpp/build/reference/std-specify-language-standard-version)
- [GitHub Actions — Hosted runners and architectures](https://docs.github.com/en/actions/reference/runners/github-hosted-runners)
- [Apple — Running on simulated or physical devices](https://developer.apple.com/documentation/xcode/running-your-app-on-simulated-or-physical-devices)
- [Android Developers — Android Emulator](https://developer.android.com/studio/run/emulator)
- [Google Cloud — Developer Device Platform](https://docs.cloud.google.com/developer-device-platform/overview)
- [Firebase — Test Lab migration and shutdown schedule](https://firebase.google.com/docs/test-lab/migrate)
- [Huawei — DevEco Studio tools and emulator](https://developer.huawei.com/consumer/en/doc/harmonyos-guides/ide-tools-overview/)
- [Huawei — Emulator limitations](https://developer.huawei.com/consumer/en/doc/harmonyos-guides/ide-emulator-specification/)
- [Huawei — Cloud-hosted remote physical devices](https://developer.huawei.com/consumer/en/doc/harmonyos-guides-V2/ide-remote-real-device-0000001167977777-V2/)

---

**End of CRE-AUDIO-025 — Version 0.8.0**
