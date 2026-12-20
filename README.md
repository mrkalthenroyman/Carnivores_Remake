# Carnivores Remake

مشروع لإعادة بناء وتطوير سلسلة Carnivores بمحرك حديث، معياري وقابل للتوسع، مع دراسة الأنظمة الأصلية وتوثيق الأدلة والقرارات والتصميمات والميزات المخطط لها.

## Project structure

يُدار المشروع داخل مستودع واحد. لكل محرك مجلد مستقل يجمع مواصفاته ووثائقه ويومياته ومصدره واختباراته المستقبلية. تبقى الأنظمة والواجهات المشتركة في مجلد واحد لمنع تكرار الملكية أو ظهور نسخ متعارضة.

- [Engines](engines/README.md) — المحركات المستقلة داخل المستودع.
- [Audio Engine](engines/audio-engine/README.md) — أول محرك موثق بالتفصيل؛ يحتوي على المواصفة و24 وثيقة مساندة ودفتره الهندسي.
- [Shared](shared/README.md) — العقود والمكونات المشتركة، بما فيها [Shared Platform Layer](shared/platform/README.md) ومصفوفة المنصات والمعماريات.
- [Tools](tools/README.md) — أدوات التطوير والتحرير والتحليل.
- [Tests](tests/README.md) — اختبارات التكامل على مستوى المشروع.
- [Project Documentation](docs/README.md) — الوثائق والسياسات المشتركة.
- [Project Engineering Journal](docs/engineering-journal/README.md) — التاريخ الهندسي العام للمشروع.

## Project principles

- One repository and one canonical project tree.
- One permanent integration branch: main.
- Engine ownership is defined by directory boundaries.
- Shared contracts and reusable infrastructure have one owner under shared.
- One cross-platform source tree selects only the requested OS/ABI adapters at build time; runtime capabilities remain a separate concern.
- Modular architecture with explicit subsystem interfaces.
- Data-driven configuration and content definitions.
- Physics-inspired behavior rather than hard-coded per-location cases.
- Specifications, plans, observations, hypotheses and verified implementation status remain distinct.
- No feature is marked complete until its acceptance criteria and verification evidence exist.

## Development and integration

The main branch is the canonical project state. Focused working branches may be used temporarily for isolated changes, but they are not permanent homes for engines or their documentation. Work is integrated back into main through reviewable commits or pull requests, then the temporary branch can be retired.

See the [Branch and Integration Policy](docs/engineering-journal/branch-model-and-integration-status.md).

## Current implementation status

The repository currently contains architecture and planning documentation for Audio Engine. The presence of a specification or roadmap does not mean that the runtime, solvers, device backends or production tests have been implemented.
