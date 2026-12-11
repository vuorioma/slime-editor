#include "objects/Objects.h"

namespace Objects {

Object Xylophone(Scene& scene) {
    MaterialNames materials = {
        {"frame", scene.AddMaterial(Pbr("Frame wood", {.colorTexture = "dining_table/TableWood_Albedo", .roughness = 0.55f, .scale = 0.4f}))},
        {"red", scene.AddMaterial(Plain("Bar red", {0.8f, 0.1f, 0.1f}, 0.35f))},
        {"orange", scene.AddMaterial(Plain("Bar orange", {0.95f, 0.45f, 0.05f}, 0.35f))},
        {"yellow", scene.AddMaterial(Plain("Bar yellow", {0.95f, 0.8f, 0.1f}, 0.35f))},
        {"green", scene.AddMaterial(Plain("Bar green", {0.2f, 0.65f, 0.2f}, 0.35f))},
        {"teal", scene.AddMaterial(Plain("Bar teal", {0.1f, 0.6f, 0.6f}, 0.35f))},
        {"blue", scene.AddMaterial(Plain("Bar blue", {0.15f, 0.35f, 0.85f}, 0.35f))},
        {"violet", scene.AddMaterial(Plain("Bar violet", {0.5f, 0.2f, 0.7f}, 0.35f))},
    };
    return Object("Xylophone", LoadShape("xylophone"), materials);
}

}  // namespace Objects
