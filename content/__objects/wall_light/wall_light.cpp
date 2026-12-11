#include "objects/Objects.h"

namespace Objects {

Object WallLight(Scene& scene, float3 bulb) {
    uint32_t metal = scene.AddMaterial(Plain("Lamp metal", {0.12f, 0.12f, 0.13f}, 0.35f, 1.0f));
    uint32_t glow = scene.AddMaterial(Pbr("Bulb", {.color = {}, .emission = bulb}));
    return Object("WallLight", LoadShape("wall_light"), MaterialNames{{"metal", metal}, {"bulb", glow}});
}

}  // namespace Objects
