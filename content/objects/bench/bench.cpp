#include "objects/Objects.h"

namespace Objects {

Object Bench(Scene& scene) {
    MaterialNames materials = {
        {"wood", scene.AddMaterial(Pbr("Crate wood", {.colorTexture = "bench/CrateWood_Albedo", .roughness = 0.7f, .scale = 1.0f}))},
    };
    return Object("Bench", LoadShape("bench"), materials);
}

}  // namespace Objects
