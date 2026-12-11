#include "objects/Objects.h"

namespace Objects {

Object Signpost(Scene& scene) {
    MaterialNames materials = {
        {"wood", scene.AddMaterial(Pbr("Wood", {.colorTexture = "crate/CrateWood_Albedo", .roughness = 0.75f, .scale = 1.0f}))},
        {"stone", scene.AddMaterial(Pbr("Stone", {.color = {0.75f, 0.75f, 0.75f}, .colorTexture = "fluted_column/Concrete_Albedo", .roughness = 0.85f, .scale = 1.0f}))},
    };
    return Object("Signpost", LoadShape("signpost"), materials);
}

}  // namespace Objects
