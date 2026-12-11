#include "objects/Objects.h"

namespace Objects {

Object Slime(Scene& scene, float3 color, float3 eyes) {
    // Jelly: 0.25x of the light that is not reflected passes through, taking on more of the slime's color the deeper it
    // goes (halfway to it over every meter), so its thin arms are pale and its body's middle is deep.
    Material jelly = Plain("Slime", color, 0.15f);
    jelly.transmission = 0.25f;
    jelly.attenuationColor = 0.5f * (color + float3{1, 1, 1});
    jelly.attenuationDistance = 1.0f;
    uint32_t goo = scene.AddMaterial(jelly);
    uint32_t glow = scene.AddMaterial(Pbr("SlimeEyes", {.color = {}, .emission = eyes}));
    Object slime("Slime", {LoadShape("slime"), {{"time", 0.0f}}}, {goo, glow});
    slime.dynamic = true;
    return slime;
}

}  // namespace Objects
