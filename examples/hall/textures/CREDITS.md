# Texture credits

All CC0, base color maps copied from sdf-demo (`sdf-demo/sdf/materials/textures/`), which took them from the shared texture library (`tools/texture-slurp`).

| File | Source material | Real size |
|---|---|---|
| FloorTiles_Albedo.jpg | Poly Haven, Floor Tiles 06 | 3 m |
| Plaster_Albedo.jpg | cgbookcase, White Stucco Wall 01 | - |
| Brick_Albedo.jpg | Poly Haven, Red Brick | 1.4 m |
| BeamWood_Albedo.jpg | Poly Haven, Dark Wooden Planks | 2 m |
| TableWood_Albedo.jpg | Poly Haven, Coated Pine | 0.74 m |
| DarkWood_Albedo.jpg | Poly Haven, Wood Table 001 | 1.5 m |
| CrateWood_Albedo.jpg | Poly Haven, Oak Wood Planks | 1.2 m |
| Concrete_Albedo.jpg | 3dtextures, Concrete 017 | - |
| Marble_Albedo.jpg | ShareTextures, Marble 1 | - |
| MetalPlates_Albedo.jpg | ambientCG, Metal Plates 001 | - |

The build compresses each JPEG or PNG to a BC7 DDS with mips, 1024 x 1024, in `build/<preset>/assets/hall/textures/` (see `add_example_textures` in `CMakeLists.txt`). Color maps are sRGB; `_ORM` and `_Normal` maps are data, so they are linear.
