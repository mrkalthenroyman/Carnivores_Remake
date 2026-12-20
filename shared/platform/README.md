# Shared Platform Layer — Architecture and Target Matrix

**Document ID:** CRE-SHARED-PLATFORM-001  
**Version:** 0.2.0  
**Status:** Adopted architectural direction; implementation not started  
**Last updated:** 2026-12-20  
**Owner:** shared/platform/

## 1. Purpose

تحدد هذه الوثيقة المعمارية المشتركة لدعم أنظمة التشغيل والمعماريات المختلفة في Carnivores Remake. الهدف هو امتلاك **قاعدة مصدرية واحدة**، مع اختيار تنفيذ المنصة ومعمارية الهدف أثناء إعداد البناء، بحيث لا يترجم كل build إلا الكود المشترك ومحولات الهدف المختار.

هذه وثيقة قرار وتخطيط، وليست دليلاً على تنفيذ أي Adapter أو خدمة أو بناء متعدد المنصات.

## 2. Adopted principle

**Unified Source Tree with Build-Time Platform and ABI Selection**

1. يحتفظ المشروع بشجرة مصدر واحدة لكل المنصات.
2. تملك `shared/platform/` العقود والخدمات العامة التي يحتاجها أكثر من محرك أو أداة.
3. تظل المحركات مالكة لواجهات الأجهزة والأنظمة المتخصصة بها: Audio Device Backend ملك Audio Engine، وGraphics Backend ملك Renderer.
4. يحدد إعداد البناء منصة الهدف ومعمارية المعالج وABI وSDK/toolchain المطلوبين.
5. يضم البناء الملفات المشتركة ومحولات الهدف المحدد فقط؛ ولا يترجم محولات المنصات الأخرى.
6. لا تنتشر شروط المنصة داخل منطق المحركات. تبقى الاستدعاءات الأصلية داخل Adapter أو حدود ضيقة مبررة.
7. لا نفترض أن منصتين متشابهتان لمجرد أنهما تستخدمان ARM أو واجهات POSIX-like.
8. يمكن أن توفر الواجهة الأساسية خدمات مشتركة مع امتدادات اختيارية لقدرات خاصة بمنصة أو جهاز.
9. إضافة منصة جديدة يجب أن تكون غالباً إضافة Adapter وملف Toolchain/SDK والتحقق الملائم، لا إعادة كتابة منطق المحركات.

## 3. Separate target dimensions

كل Build Target هو تركيبة صريحة من أبعاد مستقلة:

| Dimension | Examples |
|---|---|
| OS / platform model | Windows Desktop, Linux, macOS, iOS, iPadOS, Android, HarmonyOS |
| CPU architecture | x86, x86_64, ARMv7-A, AArch64 |
| ABI | Win32, Windows ARM64, SysV x86-64, armeabi-v7a, arm64-v8a |
| SDK / minimum OS | Windows SDK, Apple SDK, Android API level, HarmonyOS SDK |
| Toolchain / sysroot | GCC, Clang, Apple Clang, NDK toolchain |
| Build configuration | Debug, Release, RelWithDebInfo |
| Product features | Audio Engine, Renderer, optional acoustic modules |

لا ننشئ كل حاصل الضرب الممكن بين هذه الأبعاد. نعرّف التركيبات التي يدعمها النظام والـSDK والـABI ويمكن التحقق منها فقط.

## 4. Initial platform and ABI matrix

هذه مصفوفة **أهداف توافق مخططة** وليست ادعاءً بأن الدعم نُفذ:

| Target family | Relevant target ABIs | Constraints / status |
|---|---|---|
| Windows Desktop | x86, x86_64, ARM64 | أهداف سطح المكتب الرئيسية. ARM32 يدرس فقط لملفات legacy/IoT محددة، لا كهدف desktop عام. |
| Linux | x86, x86_64, ARMv7-A, AArch64 | يجب تحديد التوزيعة وlibc وABI والحد الأدنى للنظام لكل هدف. |
| macOS | x86_64, arm64 | Universal binary ممكن عند الحاجة. لا يوجد هدف حديث 32-bit. |
| iOS | arm64 للأجهزة | 32-bit غير مدعوم في الإصدارات الحديثة. Simulator targets منفصلة وليست ABIs لتوزيع تطبيق على جهاز. |
| iPadOS | arm64 للأجهزة | هدف SDK وتوزيع منفصل، مع مشاركة ما يمكن من Apple mobile foundation مع iOS. |
| Android | armeabi-v7a, arm64-v8a, x86, x86_64 | ABIs التي يسردها Android NDK. يجب مراعاة متطلبات Google Play لـ64-bit عند نشر native code. |
| HarmonyOS | armeabi-v7a, arm64-v8a, x86_64 | ABIs موثقة لدى Huawei NDK؛ يلزم التحقق من SDK وDevEco/CMake وطريق البناء لكل ABI. |
| Windows Phone / Windows 10 Mobile — Legacy | ARM32 للأجهزة التاريخية؛ x86 ربما للمحاكيات القديمة بحسب SDK | هدف legacy/archival منفصل وليس التزام إنتاج حديث. Windows Phone 8.x وWindows 10 Mobile ليسا هدفاً واحداً. |

### 4.1 Platform constraints

- **macOS:** تطبيقات 32-bit لا تعمل بدءاً من macOS Catalina 10.15.
- **iOS/iPadOS:** Xcode 14 يبني تطبيقات 64-bit فقط؛ وiOS 11 أنهى تشغيل تطبيقات 32-bit على الأجهزة.
- **Android:** Android NDK يسرد `armeabi-v7a`, `arm64-v8a`, `x86`, `x86_64`. تشترط Google Play دعم 64-bit للتطبيقات التي تحتوي native code.
- **HarmonyOS:** توثق Huawei ABIs الثلاثة أعلاه وملف CMake toolchain الخاص بها. وجود ABI في الدليل لا يغني عن التحقق من توفره في SDK/IDE وطريقة التوزيع.
- **Windows Phone:** انتهى دعم Windows 10 Mobile في 10 ديسمبر 2019؛ يبقى هدفاً تاريخياً اختيارياً.
- **Windows on ARM:** نفضل بناء ARM64 أصلياً عند توفر SDK وجهاز مناسبين؛ تشغيل x86/x64 بالمحاكاة ليس بديلاً عن ARM64 native.
- **Linux:** لا توجد قائمة واحدة تضمن التوافق مع كل التوزيعات؛ يجب تعريف libc والحد الأدنى للنظام.

### 4.2 HarmonyOS and OpenHarmony

هذا القرار يستهدف HarmonyOS عبر SDK/NDK الرسمي الخاص به. لا نعلن توافق OpenHarmony تلقائياً لمجرد تشارك بعض تعريفات ABI أو الأصول التقنية؛ يضاف OpenHarmony كهدف مستقل بعد مراجعة SDK ونموذج التطبيق والـtoolchain والـAPI والتوزيع.

## 5. One source tree and build-time adapter selection

البنية المنطقية المقترحة، وليست مجلدات يجب إنشاؤها فارغة:

```text
shared/platform/
├── include/platform/
│   ├── platform.h
│   ├── memory.h
│   ├── threads.h
│   ├── synchronization.h
│   ├── time.h
│   ├── filesystem.h
│   └── dynamic_library.h
├── src/
│   ├── common/
│   ├── windows/
│   ├── linux/
│   ├── apple/
│   │   ├── common/
│   │   ├── macos/
│   │   └── mobile/
│   ├── android/
│   ├── harmonyos/
│   └── windows_phone_legacy/
└── docs/
```

لكل target يترجم CMake:
- الملفات المشتركة المنطبقة من `src/common/`.
- Adapter المنصة المحددة.
- ملفات family-common أو POSIX helper فقط عندما تتطابق الدلالات والـABI فعلياً.
- لا يترجم محولات الأنظمة الأخرى.
- يرفض target غير معروف أو toolchain/SDK مفقوداً برسالة واضحة.

يستخدم كل OS/ABI/toolchain/configuration مجلد بناء مستقلاً، مثل:
- `out/windows-x86_64-gcc-debug/`
- `out/linux-x86_64-clang-debug/`
- `out/android-arm64-v8a-clang-debug/`
- `out/macos-universal2-appleclang-release/`

لا نشارك CMake cache أو object files بين ABI أو SDK أو toolchains مختلفة.

## 6. Shared implementation boundaries

تبدأ الخدمات المشتركة فقط عندما تحتاجها محركات متعددة:
- هوية المنصة ومعلومات النظام.
- monotonic/high-resolution time.
- إنشاء وإدارة threads.
- synchronization primitives بعقود واضحة.
- filesystem/path and dynamic-library services.
- memory/page services فقط عند وجود حاجة مشتركة حقيقية.
- logging/debug output عند الحاجة.

لا نستبدل مكتبة C القياسية لمجرد إخفائها، ولا ننشئ wrapper لكل function. يجب أن يبرر كل API اختلافاً حقيقياً أو حاجة إلى عقد موحد للملكية أو التشخيص أو الميزانية.

### 6.1 Family sharing is not equivalence

- POSIX-like APIs لا تجعل Linux وAndroid وHarmonyOS وApple متطابقة في libc أو sandbox أو ملفات النظام أو الصوت.
- يمكن أن تشترك أنظمة Apple في أجزاء foundation، لكن macOS وiOS وiPadOS تظل أهداف SDK وتوزيع منفصلة.
- Windows Desktop وWindows Phone لا يشتركان في كل نموذج التطبيق أو lifecycle.
- Android وHarmonyOS لهما ABIs متقاربة أحياناً لكن runtimes وNDKs ونماذج التطبيق والتوزيع مختلفة.

نشارك implementation فقط بعد التحقق من التكافؤ السلوكي والـABI، ونسمح بملفات override خاصة بالمنصة.

## 7. Runtime capabilities

اختيار المنصة وقت البناء يحدد الـAdapter الممكن، لكنه لا يثبت أن كل قدرة متاحة على كل جهاز. عند الحاجة، يستعلم Runtime عن القدرات الفعلية.

الحالات:
- **Supported**
- **Partially Supported**
- **Unavailable**
- **Requires Configuration**
- **Unknown**

أمثلة: دقة الساعة، أولوية threads، حدود الذاكرة، صلاحيات الملفات وsandbox، توفر جهاز صوت أو GPU feature عبر Backend المحرك المختص، وتعليمات CPU الاختيارية.

لا يبدل runtime capability check الـOS Adapter؛ فالـAdapter اختير وقت البناء. يستخدم الاختبار لاختيار fallback أو ميزة اختيارية ضمن الهدف.

## 8. C and ABI portability rules

لمنع أخطاء ILP32 وLP64 وLLP64 وغيرها:
- لا تفترض أحجام `int` أو `long` أو pointer.
- استخدم `size_t` للأحجام و`ptrdiff_t` للفروق و`intptr_t`/`uintptr_t` عند الحاجة إلى تمثيل pointer integer.
- استخدم fixed-width types من `stdint.h` في تنسيقات الملفات والبروتوكولات.
- لا تحفظ pointers أو `long` أو `wchar_t` في ملفات دائمة أو بروتوكولات.
- لا تجعل struct packing أو compiler layout صيغة تخزين أو wire format؛ استخدم serialization صريحاً وversioned schema.
- وثّق alignment وcalling convention وownership عند حدود C ABI.
- لا تفترض أن atomics كلها lock-free أو أن دقة الوقت وأولويات threads متماثلة.
- اعتمد UTF-8 للبيانات الداخلية متى كان مناسباً، وحوّل إلى تمثيل النظام داخل Adapter.
- حدد endianness صراحةً عند serialization.
- لا تفترض أن `long double` له الدقة أو التنسيق نفسه على كل ABI.
- افصل architecture baseline عن CPU extensions الاختيارية؛ لا تستخدم AVX/NEON أو غيرها بلا baseline موثق ومسار fallback أو runtime feature detection عند الحاجة.

## 9. Support maturity levels

لا نصف منصة بأنها "مدعومة" دون مستوى دليل محدد:

| Level | Name | Evidence |
|---|---|---|
| 0 | Architecture Planned | target tuple and adapter boundary documented |
| 1 | Configure Verified | target toolchain/SDK configures successfully |
| 2 | Compile Verified | shared code and selected adapter compile/link |
| 3 | Runtime Verified | bounded executable runs on device or suitable emulator/VM |
| 4 | Integration Verified | relevant engine APIs work with native services |
| 5 | Distribution Verified | packaging, signing, installation and distribution path verified |

المستوى الأعلى لا ينتج تلقائياً من الأدنى.

## 10. Rollout strategy

نخطط لجميع العائلات في المصفوفة، لكن التنفيذ مرحلي:

### Stage A — First native foundation
- Windows Desktop x86_64 on current Windows 10 host.
- shared contracts and adapter selection.
- verify compiler, C23 subset, CMake/Ninja and minimal bootstrap.

### Stage B — Desktop and first mobile portability
- Linux x86_64.
- Android arm64-v8a.
- Windows ARM64 عندما تتوفر toolchain/device access مناسبة.

### Stage C — Apple and HarmonyOS
- macOS arm64 and x86_64; Universal2 when useful.
- iOS arm64.
- iPadOS arm64.
- HarmonyOS arm64-v8a first, then assess armeabi-v7a and x86_64.

بناء Apple SDK الأصلي والتحقق من التطبيق/الجهاز يحتاج بيئة macOS/Xcode؛ جهاز Windows وحده لا يوفر دورة العمل الأصلية كاملة.

### Stage D — Secondary ABIs and legacy
- Windows x86; ARM32 فقط لهدف legacy/IoT محدد.
- Linux x86 and ARMv7-A.
- Android armeabi-v7a and x86/x86_64 حسب الحاجة.
- HarmonyOS armeabi-v7a and x86_64 بعد تحقق SDK والجهاز.
- Windows Phone/Windows 10 Mobile كدراسة جدوى أرشيفية منفصلة فقط.

إدراج هدف في المصفوفة لا يعني أنه سينفذ في المرحلة الحالية.

## 11. Validation through hosted runners, emulators and remote devices

التحقق متعدد المنصات لا يشترط امتلاك كل جهاز محلياً. يمكن استخدام CI runners والآلات الافتراضية والمحاكيات والأجهزة الحقيقية المستضافة عن بُعد، بشرط تسجيل **نوع البيئة** وحدود ما تثبته. هذه البيئات مكملة للاختبارات المحلية وليست بديلاً واحداً عن الآخر.

### 11.1 Evidence boundaries

| Environment | What it can establish | What it cannot establish by itself |
|---|---|---|
| Cross-compile toolchain | Target configuration, headers, ABI selection, compile and link | Successful execution on target OS/device |
| Native hosted OS runner / VM | Configure, compile, link and bounded runtime checks for the exact hosted OS/architecture image | Every OS release, vendor driver or physical-device behavior |
| Emulator / simulator | Selected OS APIs, lifecycle, filesystem/sandbox behavior and functional flows implemented by that emulator | Physical performance, power, thermal behavior, real driver behavior, exact audio latency or hardware routing |
| Cloud-hosted physical device | Device-specific API integration and bounded behavior on the actual remote model | All devices in the product family, local acoustic quality, or release/distribution correctness |
| Locally attached target device | Final device integration, hardware paths and user-facing behavior for that device | Coverage of every other model or ABI |

A successful cross-build must never be recorded as Runtime Verified. An emulator result must name the emulator and image/version; it must not be described as a physical-device result. Provider-hosted devices must be identified as physical or virtual.

### 11.2 Initial environment candidates

| Target family | Candidate validation environment | Qualification notes |
|---|---|---|
| Windows Desktop x86_64 | Windows x64 hosted runner; Windows 10 x64 developer host | Record exact Windows image and compiler/CRT tuple. |
| Windows Desktop ARM64 | Windows ARM64 hosted runner where available; compatible remote hardware later | Current hosted Windows ARM runners use Windows 11 ARM; they do not prove Windows 10 ARM compatibility. |
| Linux x86_64 / AArch64 | Linux x64 and ARM64 hosted VMs; additional containers/VMs for selected distro and libc variants | A container validates its user-space image, not every host-kernel or device behavior. |
| macOS | macOS Intel and Apple Silicon hosted runners with the required Xcode/SDK | Record Xcode, SDK and runner image. |
| iOS / iPadOS | Xcode Simulator on a macOS host; remote physical iPhone/iPad when available (for example, AWS Device Farm) | Simulator functional results are not physical hardware or performance qualification. Confirm hardware-specific APIs and audio behavior on real devices; recheck device catalog, region and billing before selecting a farm. |
| Android | Android Studio Emulator/AVD; Google Cloud Developer Device Platform; optional physical-device farm (for example, AWS Device Farm) | Keep NDK compile checks separate from emulator/device runtime results. Developer Device Platform is currently Preview and its available workflows/ABIs must be rechecked before use. Firebase Test Lab is scheduled for shutdown on 2027-09-30, so it is transitional rather than a long-term dependency. Recheck provider device catalog, region and billing before adoption. |
| HarmonyOS | DevEco Studio Emulator; Huawei Remote Device service for cloud-hosted physical devices | The emulator has documented graphics, multimedia, performance and resource limitations. Use remote/physical devices for behavior that depends on actual hardware. |
| Windows Phone / Windows 10 Mobile legacy | Archival SDK/emulator or preserved hardware if a justified research task arises | No modern release or continuous-integration commitment is made. |

GitHub-hosted runner labels and images change over time. The workflow must pin or record the selected runner label and image/software versions at execution time rather than assuming that a moving `*-latest` label is immutable. Some runner classes are containers rather than full VMs; use a full VM runner when the evidence requires an operating-system environment. Availability, minutes, quotas and charges must be checked against the repository visibility and account terms before enabling recurring jobs.

### 11.3 Audio Engine-specific restrictions

For Audio Engine, an emulator or remote device is useful for bounded API and lifecycle checks, but it is not automatically evidence of real audio hardware behavior. Every audio-related record must state which path was exercised:

- OS audio API call path and negotiated format;
- actual output/input endpoint, virtual endpoint or emulator-provided route;
- whether the test measured only successful API operation or measured real acoustic output;
- whether latency, underruns, route changes, suspend/resume, CPU and memory were measured on physical hardware.

Do not use emulator or shared-runner timing as a production latency, glitch-rate, power or performance claim. When a backend requires an actual audio endpoint, obtain a remote physical device or locally attached target for that integration gate.

### 11.4 Required evidence metadata

Each hosted, emulated or remote-device run should record:
- target tuple: OS, architecture, ABI, SDK/minimum OS and toolchain;
- environment kind: cross compiler, full VM, container, emulator, simulator, remote physical device or local physical device;
- provider, runner label/image, emulator/device model and OS image/version;
- relevant runtime/SDK and hypervisor configuration;
- tested API/feature and explicit exclusions;
- logs/artifacts, date, costs/quotas where applicable, and reproducible invocation.

This strategy is adopted as a validation-planning rule only. No hosted runner, emulator, cloud account, device session or multi-platform build has been configured or executed by this document update.

## 12. Relationship to Audio Engine

تستهلك Audio Engine خدمات OS العامة من `shared/platform/` حين تكون مشتركة حقاً. أما هذه العمليات فتبقى ملك Audio Engine:
- audio device enumeration and endpoint negotiation.
- audio stream lifecycle and recovery.
- callback/buffer contract.
- sample format and channel layout negotiation.
- audio-specific scheduling semantics.

تنفذ Windows/Android/Linux/Apple/HarmonyOS Audio Backends عقد Audio Engine؛ ولا تتحول إلى Platform Core عام.

## 13. Official references

- [Microsoft — Windows on Arm](https://learn.microsoft.com/windows/arm/overview)
- [Microsoft — App package architectures](https://learn.microsoft.com/en-us/windows/msix/package/device-architecture)
- [Microsoft — Windows 10 Mobile end of support](https://learn.microsoft.com/en-us/lifecycle/announcements/windows-10-mobile-end-of-support)
- [Apple — 32-bit app compatibility with macOS](https://support.apple.com/en-mide/103076)
- [Apple Developer — 32-bit app support discontinued in Xcode 14](https://developer.apple.com/support/upcoming-requirements/requirement-20220606a)
- [Apple Developer — Building a universal macOS binary](https://developer.apple.com/documentation/apple-silicon/building-a-universal-macos-binary)
- [Android NDK — ABI guide](https://developer.android.com/ndk/guides/abis)
- [Android Developers — 64-bit requirement](https://developer.android.com/google/play/requirements/64-bit)
- [Huawei — HarmonyOS NDK overview](https://developer.huawei.com/consumer/en/doc/harmonyos-guides/ndk-development-overview/)
- [Huawei — HarmonyOS ABIs](https://developer.huawei.com/consumer/en/doc/harmonyos-guides/ohos-abi/)
- [Huawei — Building with the HarmonyOS NDK](https://developer.huawei.com/consumer/en/doc/harmonyos-guides/build-with-ndk-overview)
- [GitHub Actions — Hosted runners and architectures](https://docs.github.com/en/actions/reference/runners/github-hosted-runners)
- [Apple — Running on simulated or physical devices](https://developer.apple.com/documentation/xcode/running-your-app-on-simulated-or-physical-devices)
- [Apple — Differences between Simulator and physical devices](https://help.apple.com/simulator/mac/current/en.lproj/devb0244142d.html)
- [Android Developers — Android Emulator](https://developer.android.com/studio/run/emulator)
- [Google Cloud — Developer Device Platform overview](https://docs.cloud.google.com/developer-device-platform/overview)
- [Google Cloud — Developer Device Platform Device Run](https://docs.cloud.google.com/developer-device-platform/device-run)
- [Firebase — Migration from Firebase Test Lab to Developer Device Platform](https://firebase.google.com/docs/test-lab/migrate)
- [Huawei — DevEco Studio IDE tools and emulator](https://developer.huawei.com/consumer/en/doc/harmonyos-guides/ide-tools-overview/)
- [Huawei — HarmonyOS emulator specification and limitations](https://developer.huawei.com/consumer/en/doc/harmonyos-guides/ide-emulator-specification/)
- [Huawei — Running on a cloud-hosted remote device](https://developer.huawei.com/consumer/en/doc/harmonyos-guides-V2/ide-remote-real-device-0000001167977777-V2/)
- [AWS — Device Farm real-device testing](https://docs.aws.amazon.com/devicefarm/latest/developerguide/welcome.html)

---

**End of CRE-SHARED-PLATFORM-001 — Version 0.2.0**
