#include "objects/Objects.h"

namespace Objects {

Object HoneyJar(Scene& scene) {
    MaterialNames materials = {
        {"glass", scene.AddMaterial(Pbr("Glass", {.color = {0.95f, 0.97f, 0.97f}, .roughness = 0.02f, .alpha = 0.0f}))},
        {"honey", scene.AddMaterial(Plain("Honey", {0.85f, 0.5f, 0.06f}, 0.05f))},
        {"cloth", scene.AddMaterial(Plain("Gingham", {0.8f, 0.2f, 0.2f}, 0.9f))},
        {"string", scene.AddMaterial(Plain("String", {0.85f, 0.8f, 0.65f}, 0.9f))},
        {"wood", scene.AddMaterial(Pbr("Dipper wood", {.colorTexture = "dining_table/TableWood_Albedo", .roughness = 0.5f, .scale = 0.2f}))},
    };
    return Object("HoneyJar", LoadShape("honey_jar"), materials);
}

}  // namespace Objects
