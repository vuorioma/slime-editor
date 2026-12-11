#include "objects/Objects.h"

namespace Objects {

Object Pallet(Scene& scene) {
    MaterialNames materials = {
        {"wood", scene.AddMaterial(Pbr("Wood", {.colorTexture = "crate/CrateWood_Albedo", .roughness = 0.75f, .scale = 1.0f}))},
    };
    return Object("Pallet", LoadShape("pallet"), materials);
}

}  // namespace Objects
