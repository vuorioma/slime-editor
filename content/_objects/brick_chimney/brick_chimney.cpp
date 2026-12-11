#include "objects/Objects.h"

namespace Objects {

Object BrickChimney(Scene& scene) {
    MaterialNames materials = {
        {"brick", scene.AddMaterial(Pbr("Brick", {.colorTexture = "wall_with_doorway/Brick_Albedo", .roughness = 0.85f, .scale = 1.0f}))},
        {"stone", scene.AddMaterial(Pbr("Stone", {.colorTexture = "fluted_column/Concrete_Albedo", .roughness = 0.85f, .scale = 1.0f}))},
        {"clay", scene.AddMaterial(Plain("Terracotta", {0.65f, 0.32f, 0.18f}, 0.8f))},
    };
    return Object("BrickChimney", LoadShape("brick_chimney"), materials);
}

}  // namespace Objects
