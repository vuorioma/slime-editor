#include "objects/Objects.h"

namespace Objects {

Object Paintbrush(Scene& scene) {
    MaterialNames materials = {
        {"wood", scene.AddMaterial(Pbr("Tool handle", {.colorTexture = "dining_table/TableWood_Albedo", .roughness = 0.55f, .scale = 0.3f}))},
        {"steel", scene.AddMaterial(Plain("Tool steel", {0.62f, 0.63f, 0.65f}, 0.3f, 1.0f))},
        {"paint", scene.AddMaterial(Plain("Blue paint", {0.08f, 0.2f, 0.65f}, 0.2f))},
        {"bristle", scene.AddMaterial(Plain("Bristle", {0.75f, 0.62f, 0.42f}, 0.8f))},
    };
    return Object("Paintbrush", LoadShape("paintbrush"), materials);
}

}  // namespace Objects
