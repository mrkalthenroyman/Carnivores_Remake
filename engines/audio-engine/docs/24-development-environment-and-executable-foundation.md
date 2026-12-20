# Audio Engine — Development Environment and Executable Foundation

**Document ID:** CRE-AUDIO-025  
**Version:** 0.1.0  
**Status:** Active foundation plan; toolchain recommendation pending local verification  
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
- المنصة الأولى: Windows x64.
- هدف النقل اللاحق: Android عبر Android NDK.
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

**Adoption status:** Recommended, not yet locally verified. لا نعتمد رقم الحزمة الظاهر في موقع الحزم بديلاً عن نتيجة `gcc --version` على الجهاز.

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

### 4.3 CMake Presets

بعد تثبيت الأدوات والتحقق من مساراتها، نضيف `CMakePresets.json` بأسماء إعدادات واضحة:
- `windows-gcc-debug`
- `windows-gcc-release`
- `windows-clang-debug` لاحقاً إذا اعتمدنا Clang.
- `android-arm64` لاحقاً باستخدام ملف NDK toolchain الرسمي.

لا نضيف presets بمسارات محلية مطلقة قبل معرفة مسارات التثبيت الفعلية. ولا نثبت نسخة CMake واحدة على أنها إلزامية قبل التأكد من توافقها مع Android Gradle/NDK لاحقاً.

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

### 5.4 C23 feature probe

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

## 9. Windows first, Android later

### Windows

يبدأ البناء على Windows x64 داخل UCRT64. وبعد تحديد حدود Backend، نقارن خيارات إخراج الصوت وفق:
- توافق Windows 10 والمنصات المستهدفة.
- ملاءمة C والواجهات المتاحة.
- الكمون وbuffering.
- فقد الجهاز واستعادته.
- الأجهزة ومعدلات العينة والقنوات.
- إمكان اختبار المسار دون جهاز صوت فعلي.
- الاعتماديات والترخيص والصيانة.

لا تعتمد هذه الوثيقة WASAPI أو XAudio2 أو غيرهما بعد.

### Android

عند بدء النقل نستخدم ملف Android NDK الرسمي:
`<NDK>/build/cmake/android.toolchain.cmake`، ونحدد ABI وAPI level في preset مستقل. لا نعيد استخدام compiler أو CRT الخاصين بـWindows.

يستخدم NDK مترجم Clang الخاص به؛ ودعم C23 في Clang موصوف بأنه جزئي، لذا نثبت subset اللغة المستخدم ببناء Core على NDK قبل إعلان النقل متحققاً.

## 10. Phased execution and exit gates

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

إن بناء وتشغيل bootstrap يعد تحققاً من الطبقة الثالثة ضمن سياسة الاختبارات، ولا يبدأ حملة التأهيل الشامل للمحرك.

## 11. Immediate next action

ابدأ بتثبيت MSYS2، وتحديثه، وتثبيت الحزم المذكورة في القسم 5. لا نكتب بعد `CMakeLists.txt` أو واجهات C النهائية قبل معرفة إصدارات الأدوات والهدف الحقيقي للمترجم على جهازك.

بعد إرسال مخرجات أوامر التحقق ونتيجة C23 probe، نسجل البيئة الفعلية ثم نبدأ CMake skeleton وتصميم API/runtime.

## 12. References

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

---

**End of CRE-AUDIO-025 — Version 0.1.0**
