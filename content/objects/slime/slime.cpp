#include "objects/Objects.h"

namespace Objects {

Object Slime(Scene& scene, float3 color, float3 eyes) {
    uint32_t goo = scene.AddMaterial(Plain("Slime", color, 0.15f));
    uint32_t glow = scene.AddMaterial(Glowing("SlimeEyes", eyes));
    Object slime("Slime", {LoadShape("slime"), {{"time", 0.0f}}}, {goo, glow});
    slime.dynamic = true;
    return slime;
}

}  // namespace Objects
