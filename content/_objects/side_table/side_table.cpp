#include "objects/Objects.h"

namespace Objects {

Object SideTable(Scene& scene) {
    MaterialNames materials = {
        {"wood", scene.AddMaterial(Pbr("Dark wood", {.colorTexture = "chair/DarkWood_Albedo", .roughness = 0.6f, .scale = 1.0f}))},
        {"cover", scene.AddMaterial(Plain("Book cover", {0.15f, 0.25f, 0.5f}, 0.6f))},
        {"pages", scene.AddMaterial(Plain("Pages", {0.9f, 0.87f, 0.78f}, 0.85f))},
        {"mug", scene.AddMaterial(Plain("Mug white", {0.92f, 0.92f, 0.9f}, 0.3f))},
    };
    return Object("SideTable", LoadShape("side_table"), materials);
}

}  // namespace Objects
