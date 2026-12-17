# Carnivores Remake

مشروع إعادة بناء وتطوير سلسلة Carnivores بمحرك حديث قابل للتوسع، مع دراسة الأنظمة الأصلية وتوثيق القرارات والميزات المخطط لها.

## Project documentation

### Audio Engine

بدأ تأسيس المحرك الصوتي في مجموعة وثائق مستقلة. الوثائق تصف التصميم والخطط ولا تعني أن التنفيذ البرمجي قد اكتمل.

- [Audio Engine — Technical Design Specification](Audio%20Engine.md) — المرجع المعماري الرئيسي.
- [Audio Engine Documentation Index](docs/audio-engine/README.md) — فهرس الوثائق.
- [Natural Acoustics and Simulation](docs/audio-engine/01-natural-acoustics.md) — نماذج انتشار الصوت والانعكاس والمواد والارتداد.
- [World Geometry and Acoustic Interface](docs/audio-engine/02-world-geometry-contract.md) — عقد الاتصال مع العالم ثلاثي الأبعاد والحفر والكهوف والأنفاق.
- [Roadmap and Workflow](docs/audio-engine/03-roadmap-and-workflow.md) — المراحل، سير العمل، وبوابات التحقق.
- [Project Status and Engineering Log](docs/audio-engine/04-status-and-decision-log.md) — المهام والإنجازات والقرارات والملاحظات والأسئلة المفتوحة.
- [Extended Phenomena and Sonification](docs/audio-engine/05-extended-phenomena-and-sonification.md) — بحث توسعي مؤجل حول صوت الكواكب والموجات البلازمية والبيانات الفلكية والأبعاد الكسرية.
- [Fractional Material Acoustics](docs/audio-engine/06-fractional-material-acoustics.md) — مقترح محدود لدعم خصائص المواد المسامية والكسرية داخل محاكاة ثلاثية الأبعاد.
- [Acoustic Preprocessing and Baking](docs/audio-engine/07-acoustic-preprocessing-and-baking.md) — التحضير المسبق للبيانات الصوتية للخريطة والـ probes والتحديث الموضعي أثناء اللعب.
- [ECS, DOD and World Acoustics](docs/audio-engine/08-ecs-data-oriented-world-acoustics.md) — محاكاة الأحداث الصوتية في العالم وإدراك المخلوقات واستقلال المحاكاة عن اللاعب.

## Project principles

- Modular architecture with explicit subsystem boundaries.
- Data-driven configuration and content definitions.
- Physics-inspired behavior rather than hard-coded per-location cases.
- Clear separation between engine systems and platform backends.
- Documented tasks, evidence, tests and engineering decisions.
- No feature is marked complete until its acceptance criteria are verified.

## Contributing and development

التغييرات المعمارية والميزات الجديدة تُطوّر في فروع مستقلة وتُراجع عبر Pull Requests. يجب تحديث الوثائق وسجل حالة المشروع مع كل تقدم مهم.

