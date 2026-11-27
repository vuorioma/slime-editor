#include "materials/Materials.h"

namespace Materials {

namespace {

// Bulbs glow at this multiple of their color; the demo drew them unlit at their color.
constexpr float kBulbBrightness = 4.0f;

// Book covers share a roughness.
Material Book(const char* name, float3 color) { return Plain(name, color, 0.7f); }

}  // namespace

Material FloorTiles() { return Textured("FloorTiles", "FloorTiles", 3, 0.9f); }
Material Plaster() { return Tinted("Plaster", {1, 0.96f, 0.9f}, "Plaster", 2, 0.85f); }
Material Brick() { return Textured("Brick", "Brick", 1.4f, 0.9f); }
Material BeamWood() { return Textured("BeamWood", "BeamWood", 2, 0.7f, 0.85f); }
Material Concrete() { return Textured("Concrete", "Concrete", 2, 0.85f); }
Material Marble() { return Textured("Marble", "Marble", 1, 0.25f); }
Material Crate() { return Textured("Crate", "CrateWood", 1.2f, 0.75f); }
Material CrateDark() { return Textured("CrateDark", "CrateWood", 1.2f, 0.75f, 0.88f); }
Material MetalOrange() { return Tinted("MetalOrange", {1, 0.6f, 0.3f}, "MetalPlates", 1.5f, 0.45f); }
Material MetalBlue() { return Tinted("MetalBlue", {0.5f, 0.75f, 1}, "MetalPlates", 1.5f, 0.45f); }
Material TableWood() { return Textured("TableWood", "TableWood", 0.74f, 0.5f); }
Material DarkWood() { return Textured("DarkWood", "DarkWood", 1.5f, 0.6f); }
Material ShelfWood() { return Textured("ShelfWood", "DarkWood", 1.5f, 0.6f, 0.85f); }

Material MetalDark() { return Plain("MetalDark", {0.12f, 0.12f, 0.13f}, 0.35f, 1.0f); }
Material Cord() { return Plain("Cord", {0.1f, 0.1f, 0.1f}, 0.8f); }
Material RedPaint() { return Plain("RedPaint", {0.8f, 0.1f, 0.1f}, 0.35f); }
Material Iron() { return Plain("Iron", {0.25f, 0.24f, 0.23f}, 0.5f, 1.0f); }

Material BulbWarm() { return Glowing("BulbWarm", float3{1, 0.85f, 0.6f} * kBulbBrightness); }
Material BulbCool() { return Glowing("BulbCool", float3{0.3f, 0.52f, 1.04f} * kBulbBrightness); }

Material BookRed() { return Book("BookRed", {0.55f, 0.12f, 0.1f}); }
Material BookBlue() { return Book("BookBlue", {0.12f, 0.25f, 0.5f}); }
Material BookGreen() { return Book("BookGreen", {0.15f, 0.4f, 0.2f}); }
Material BookTan() { return Book("BookTan", {0.7f, 0.6f, 0.35f}); }
Material BookPurple() { return Book("BookPurple", {0.35f, 0.2f, 0.4f}); }
Material BookWhite() { return Book("BookWhite", {0.75f, 0.75f, 0.7f}); }

}  // namespace Materials
