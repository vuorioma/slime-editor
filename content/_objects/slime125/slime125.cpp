#include "objects/Objects.h"

namespace Objects {

Object Slime125(Scene& scene, float3 color, float3 eyes) {
    // The slime's materials, on a shape of a hundred and twenty-five of it.
    Object crowd = Slime(scene, color, eyes);
    crowd.name = "Slime125";
    crowd.shape = LoadShape("slime125");
    return crowd;
}

}  // namespace Objects
