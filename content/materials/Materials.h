#pragma once

// The shared materials, ported from sdf-demo/sdf/materials/Materials.cs. Textures are the demo's
// albedo JPGs (examples/hall/textures/, see CREDITS.md there), BC7-compressed at build time; texture
// scales are the real-world sizes from the texture library. The demo had color only, so metallic
// and roughness values here are picked by eye.
//
// Each function returns a Material for a scene to add: scene.AddMaterial(Materials::Brick()).

#include "core/MaterialBuilders.h"

namespace Materials {

// Textured.
Material FloorTiles();
Material Plaster();
Material Brick();
Material BeamWood();
Material Concrete();
Material Marble();
Material Crate();
Material CrateDark();
Material MetalOrange();
Material MetalBlue();
Material TableWood();
Material DarkWood();
Material ShelfWood();

// Plain colors.
Material MetalDark();
Material Cord();
Material RedPaint();
Material Iron();

// Light bulbs.
Material BulbWarm();
Material BulbCool();

// Book covers, for the book slots of Shapes::Bookshelf.
Material BookRed();
Material BookBlue();
Material BookGreen();
Material BookTan();
Material BookPurple();
Material BookWhite();

}  // namespace Materials
