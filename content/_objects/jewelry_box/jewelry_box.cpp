#include "objects/Objects.h"

namespace Objects {

Object JewelryBox(Scene& scene) {
    MaterialNames materials = {
        {"wood", scene.AddMaterial(Pbr("Rosewood", {.colorTexture = "chair/DarkWood_Albedo", .roughness = 0.4f, .scale = 1.0f}))},
        {"velvet", scene.AddMaterial(Plain("Velvet", {0.45f, 0.05f, 0.12f}, 0.95f))},
        {"mirror", scene.AddMaterial(Plain("Mirror", {0.95f, 0.95f, 0.95f}, 0.02f, 1.0f))},
        {"brass", scene.AddMaterial(Plain("Gold", {1.0f, 0.78f, 0.35f}, 0.25f, 1.0f))},
        {"pearl", scene.AddMaterial(Plain("Pearl", {0.95f, 0.92f, 0.88f}, 0.15f))},
    };
    return Object("JewelryBox", LoadShape("jewelry_box"), materials);
}

}  // namespace Objects
