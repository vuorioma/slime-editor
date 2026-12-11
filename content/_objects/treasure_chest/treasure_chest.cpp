#include "objects/Objects.h"

namespace Objects {

Object TreasureChest(Scene& scene) {
    MaterialNames materials = {
        {"wood", scene.AddMaterial(Pbr("Dark wood", {.colorTexture = "chair/DarkWood_Albedo", .roughness = 0.6f, .scale = 1.0f}))},
        {"iron", scene.AddMaterial(Plain("Iron", {0.22f, 0.22f, 0.23f}, 0.6f, 1.0f))},
        {"dark", scene.AddMaterial(Plain("Black", {0.03f, 0.03f, 0.03f}, 0.45f))},
        {"gold", scene.AddMaterial(Plain("Gold", {1.0f, 0.77f, 0.34f}, 0.22f, 1.0f))},
    };
    return Object("TreasureChest", LoadShape("treasure_chest"), materials);
}

}  // namespace Objects
