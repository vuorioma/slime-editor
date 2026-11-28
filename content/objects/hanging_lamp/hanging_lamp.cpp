#include "objects/Objects.h"

namespace Objects {

Object HangingLamp(Scene& scene, float cordLength, float3 bulb) {
    uint32_t cord = scene.AddMaterial(Plain("Cord", {0.1f, 0.1f, 0.1f}, 0.8f));
    uint32_t glow = scene.AddMaterial(Glowing("Bulb", bulb));
    return Object("HangingLamp", {LoadShape("hanging_lamp"), {{"cordLength", cordLength}}}, {cord, glow});
}

}  // namespace Objects
