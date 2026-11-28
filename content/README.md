# Content

Predefined content that programs built on the engine can reuse. It compiles into `engine_core`, and
its headers are included by folder, for example `#include "shapes/Shapes.h"`.

- `objects/`: ready-made Objects, a shape with its materials (and lights, where they have them).
- `materials/`: the shared materials, each added to a scene on its own:
  `scene.AddMaterial(Materials::CrateDark())`. The builders they use (`Textured`, `Tinted`, `Plain`,
  `Glowing`) are in `src/core/MaterialBuilders.h`.
- `shapes/`: the shape library, `Shapes::Table()` and friends, each built around its own origin. The `.sdf`
  files are object files (`src/core/ShapeFile.h`), loaded at run time with `ShapeFile::Load(path).Build()`.
