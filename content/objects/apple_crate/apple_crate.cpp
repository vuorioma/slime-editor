#include "objects/Objects.h"

namespace Objects {

Object AppleCrate(Scene& scene) {
    MaterialNames materials = {
        {"wood", scene.AddMaterial(Pbr("Crate wood", {.colorTexture = "apple_crate/CrateWood_Albedo", .roughness = 0.75f, .scale = 1.0f}))},
        {"apple", scene.AddMaterial(Plain("Apple red", {0.65f, 0.06f, 0.05f}, 0.3f))},
    };
    return Object("AppleCrate", LoadShape("apple_crate"), materials);
}

}  // namespace Objects
