#include "objects/Objects.h"

namespace Objects {

Object StoneArch(Scene& scene) {
    MaterialNames materials = {
        {"stone", scene.AddMaterial(Pbr("Stone", {.colorTexture = "fluted_column/Concrete_Albedo", .roughness = 0.85f, .scale = 1.0f}))},
    };
    return Object("StoneArch", LoadShape("stone_arch"), materials);
}

}  // namespace Objects
