#pragma once

// The shared materials, ported from sdf-demo/sdf/materials/Materials.cs. Textures are the demo's
// albedo JPGs (examples/hall/textures/, see CREDITS.md there), BC7-compressed at build time; texture
// scales are the real-world sizes from the texture library. The demo had color only, so metallic
// and roughness values here are picked by eye.

#include "core/Scene.h"

#include <array>

struct MaterialIds {
    uint32_t floorTiles, plaster, brick, beamWood, concrete, marble, crate, crateDark, metalOrange, metalBlue;
    uint32_t tableWood, darkWood, shelfWood, metalDark, cord, redPaint, iron;
    uint32_t bulbWarm, bulbCool;
    std::array<uint32_t, 6> bookCovers;
};

// Adds every shared material to the scene.
MaterialIds AddMaterials(Scene& scene);
