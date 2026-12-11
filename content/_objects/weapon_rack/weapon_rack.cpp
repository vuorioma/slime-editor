#include "objects/Objects.h"

namespace Objects {

Object WeaponRack(Scene& scene, float3 paint) {
    uint32_t wood = scene.AddMaterial(Pbr("RackWood", {.color = {0.7f, 0.7f, 0.7f}, .colorTexture = "barrel/CrateWood_Albedo", .roughness = 0.8f, .scale = 3}));
    uint32_t iron = scene.AddMaterial(Plain("Iron", {0.2f, 0.19f, 0.18f}, 0.45f, 1.0f));
    uint32_t shield = scene.AddMaterial(Plain("ShieldPaint", paint, 0.7f));
    return Object("WeaponRack", LoadShape("weapon_rack"), {wood, iron, shield});
}

}  // namespace Objects
