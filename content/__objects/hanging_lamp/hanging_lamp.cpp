#include "objects/Objects.h"

namespace Objects {

Object HangingLamp(Scene& scene, float cordLength, float3 bulb) {
    uint32_t cord = scene.AddMaterial(Plain("Cord", {0.1f, 0.1f, 0.1f}, 0.8f));
    uint32_t glow = scene.AddMaterial(Pbr("Bulb", {.color = {}, .emission = bulb}));
    return Object("HangingLamp", LoadShape("hanging_lamp"), {{"cord_length", cordLength}}, MaterialNames{{"cord", cord}, {"bulb", glow}});
}

}  // namespace Objects
