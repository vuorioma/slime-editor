# Texture credits

All CC0, base color maps from the shared texture library (`tools/omni-slurp`, `library/textures/`).

| File | Source material | Real size |
|---|---|---|
| WhiteSandstoneBricks03_Albedo.jpg | Poly Haven, White Sandstone Bricks 03 | - |
| ClayRoofTiles02_Albedo.jpg | Poly Haven, Clay Roof Tiles 02 | - |
| Grass005_Albedo.jpg | ambientCG, Grass 005 | - |
| CobblestoneFloor01_Albedo.jpg | Poly Haven, Cobblestone Floor 01 | - |
| MarbleWhite006_Albedo.jpg | 3D Textures, Marble White 006 | - |
| Hedge001_Albedo.jpg | 3D Textures, Hedge 001 | - |
| BarkPine002_Albedo.jpg | 3D Textures, Bark Pine 002 | - |

`sky.hdr` is a copy of the Hall's sky, standing in for the demo's Kloofendal 48d Partly Cloudy (Poly Haven), which is not here.

The build compresses each JPEG or PNG to a BC7 DDS with mips, 1024 x 1024, in `build/<preset>/assets/courtyard/textures/` (see `add_example_textures` in `CMakeLists.txt`). Color maps are sRGB; `_ORM` and `_Normal` maps are data, so they are linear. The `.import` files are left over from the Godot demo and unused.
