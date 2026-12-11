#include "objects/Objects.h"

namespace Objects {

Object CrystalCluster(Scene& scene) {
    MaterialNames materials = {
        {"rock", scene.AddMaterial(Pbr("Rock", {.color = {0.6f, 0.6f, 0.6f}, .colorTexture = "fluted_column/Concrete_Albedo", .roughness = 0.85f, .scale = 1.0f}))},
        {"crystal", scene.AddMaterial(Pbr("Crystal glow", {.color = {}, .emission = {1.6f, 0.6f, 3.0f}}))},
    };
    return Object("CrystalCluster", LoadShape("crystal_cluster"), materials);
}

}  // namespace Objects
