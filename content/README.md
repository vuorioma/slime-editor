# Content

Predefined content that programs built on the engine can reuse. Its C++ compiles into `engine_core`, and
its headers are included by folder, for example `#include "shapes/Shapes.h"`.

- `materials/`: the shared materials, each added to a scene on its own:
  `scene.AddMaterial(Materials::CrateDark())`. The builders they use (`Textured`, `Tinted`, `Plain`,
  `Glowing`) are in `src/core/MaterialBuilders.h`.
- `shapes/`: the shape library. Each shape is a `.slang` file built around its own origin (see `Slang.md` and
  `IShape` in `shaders/sdf/core.slang`), read at run time. `Shapes.h` has a function per shape that names its file
  and gives its parameters values (`Shapes::Box({20, 1, 20})`, `Shapes::FlutedColumn(0.3f, 3)`), and
  `Shapes::Load("name", {...})` for the rest. Another shape file can import one of these by name
  (`import fluted_column;`); `prism.slang` and `pointed_arch.slang` are only parts for other files.
