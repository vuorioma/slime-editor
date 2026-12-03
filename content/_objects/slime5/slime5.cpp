#include "objects/Objects.h"

namespace Objects {

Object Slime5(Scene& scene, float3 color, float3 eyes) {
    // The slime's materials, on a shape of five of it.
    Object group = Slime(scene, color, eyes);
    group.name = "Slime5";
    group.shape = LoadShape("slime5");
    return group;
}

}  // namespace Objects
