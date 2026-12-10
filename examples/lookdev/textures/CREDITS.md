# Texture credits

All CC0, PBR sets (base color, OpenGL normal map, and ORM: occlusion, roughness, metalness) taken from the shared asset
library (`tools/omni-slurp`, `library/pbr/`), scaled to 1024 x 1024.

| Files | Source material |
|---|---|
| BrickWall10_* | Poly Haven, Brick Wall 10 (Dimitrios Savva) |
| BrownPlanks05_* | Poly Haven, Brown Planks 05 (Rob Tuytel) |
| BatteredMetal01_* | cgbookcase, Battered Metal 01 |
| BlueMetalPlate_* | Poly Haven, Blue Metal Plate |
| ChippedConcrete_* | Poly Haven, Chipped Concrete |
| AerialRocks02_* | Poly Haven, Aerial Rocks 02 (Rob Tuytel) |

The build compresses each to a BC7 DDS with mips in `build/<preset>/assets/objects/lookdev/`. Color maps are sRGB;
`_ORM` and `_Normal` maps are data, so they are linear.

The lighting of `ball.json` is `studio_small_09_2k.hdr`: Poly Haven, Studio Small 09 (CC0), an equirectangular HDRI,
read as it is (the build does not compress skies).
