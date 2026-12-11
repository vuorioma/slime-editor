#include "objects/Objects.h"

namespace Objects {

Object Bed(Scene& scene) {
    MaterialNames materials = {
        {"wood", scene.AddMaterial(Pbr("Dark wood", {.colorTexture = "bed/DarkWood_Albedo", .roughness = 0.6f, .scale = 1.5f}))},
        {"sheet", scene.AddMaterial(Plain("Sheet", {0.92f, 0.92f, 0.9f}, 0.85f))},
        {"blanket", scene.AddMaterial(Plain("Blanket", {0.25f, 0.35f, 0.6f}, 0.9f))},
    };
    return Object("Bed", LoadShape("bed"), materials);
}

}  // namespace Objects
