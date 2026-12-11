#include "objects/Objects.h"

namespace Objects {

Object Barrel(Scene& scene, float tint) {
    uint32_t wood = scene.AddMaterial(Pbr("BarrelWood", {.color = {tint, tint, tint}, .colorTexture = "barrel/CrateWood_Albedo", .roughness = 0.75f, .scale = 1.2f}));
    uint32_t iron = scene.AddMaterial(Plain("Iron", {0.25f, 0.24f, 0.23f}, 0.5f, 1.0f));
    return Object("Barrel", LoadShape("barrel"), MaterialNames{{"wood", wood}, {"iron", iron}});
}

}  // namespace Objects
