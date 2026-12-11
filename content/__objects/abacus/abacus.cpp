#include "objects/Objects.h"

namespace Objects {

Object Abacus(Scene& scene) {
    MaterialNames materials = {
        {"wood", scene.AddMaterial(Pbr("Toy wood", {.colorTexture = "abacus/TableWood_Albedo", .roughness = 0.5f, .scale = 0.5f}))},
        {"steel", scene.AddMaterial(Plain("Rod steel", {0.7f, 0.71f, 0.72f}, 0.25f, 1.0f))},
        {"red", scene.AddMaterial(Plain("Toy red", {0.8f, 0.08f, 0.06f}, 0.35f))},
        {"orange", scene.AddMaterial(Plain("Toy orange", {0.95f, 0.45f, 0.05f}, 0.35f))},
        {"yellow", scene.AddMaterial(Plain("Toy yellow", {0.95f, 0.8f, 0.1f}, 0.35f))},
        {"green", scene.AddMaterial(Plain("Toy green", {0.15f, 0.6f, 0.2f}, 0.35f))},
        {"blue", scene.AddMaterial(Plain("Toy blue", {0.1f, 0.3f, 0.8f}, 0.35f))},
    };
    return Object("Abacus", LoadShape("abacus"), materials);
}

}  // namespace Objects
