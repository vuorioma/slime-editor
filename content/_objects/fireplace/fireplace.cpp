#include "objects/Objects.h"

namespace Objects {

Object Fireplace(Scene& scene) {
    MaterialNames materials = {
        {"brick", scene.AddMaterial(Pbr("Brick", {.colorTexture = "wall_with_doorway/Brick_Albedo", .roughness = 0.85f, .scale = 1.0f}))},
        {"soot", scene.AddMaterial(Plain("Soot", {0.03f, 0.03f, 0.03f}, 0.95f))},
        {"stone", scene.AddMaterial(Pbr("Hearth stone", {.colorTexture = "fluted_column/Concrete_Albedo", .roughness = 0.8f, .scale = 1.0f}))},
        {"wood", scene.AddMaterial(Pbr("Dark wood", {.colorTexture = "chair/DarkWood_Albedo", .roughness = 0.6f, .scale = 1.0f}))},
        {"wax", scene.AddMaterial(Plain("Wax", {0.93f, 0.9f, 0.8f}, 0.45f))},
        {"flame", scene.AddMaterial(Pbr("Candle flame", {.color = {}, .emission = {9.0f, 4.5f, 1.2f}}))},
        {"iron", scene.AddMaterial(Plain("Grate iron", {0.1f, 0.1f, 0.1f}, 0.6f, 1.0f))},
        {"log", scene.AddMaterial(Plain("Log", {0.25f, 0.16f, 0.1f}, 0.9f))},
        {"fire", scene.AddMaterial(Pbr("Fire", {.color = {}, .emission = {10.0f, 4.0f, 0.8f}}))},
    };
    return Object("Fireplace", LoadShape("fireplace"), materials);
}

}  // namespace Objects
