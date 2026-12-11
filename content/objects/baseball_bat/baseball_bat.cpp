#include "objects/Objects.h"

namespace Objects {

Object BaseballBat(Scene& scene) {
    MaterialNames materials = {
        {"wood", scene.AddMaterial(Pbr("Bat ash", {.colorTexture = "baseball_bat/TableWood_Albedo", .roughness = 0.35f, .scale = 1.0f}))},
        {"tape", scene.AddMaterial(Plain("Black rubber", {0.03f, 0.03f, 0.03f}, 0.6f))},
        {"ball", scene.AddMaterial(Plain("White leather", {0.92f, 0.92f, 0.9f}, 0.45f))},
        {"stitch", scene.AddMaterial(Plain("Red", {0.75f, 0.05f, 0.05f}, 0.4f))},
    };
    return Object("BaseballBat", LoadShape("baseball_bat"), materials);
}

}  // namespace Objects
