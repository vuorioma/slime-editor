#include "objects/Objects.h"

namespace Objects {

Object Crate(Scene& scene, float size, float tint) {
    uint32_t wood = scene.AddMaterial(Pbr("CrateWood", {.color = {tint, tint, tint}, .colorTexture = "crate/CrateWood_Albedo", .roughness = 0.75f, .scale = 1.2f}));
    return Object("Crate", LoadShape("crate"), {{"size", size}}, MaterialNames{{"wood", wood}});
}

}  // namespace Objects
