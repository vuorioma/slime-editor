#include "objects/Objects.h"

namespace Objects {

Object Slime25(Scene& scene, float3 color, float3 eyes) {
    // The slime's materials, on a shape of twenty-five of it.
    Object crowd = Slime(scene, color, eyes);
    crowd.name = "Slime25";
    crowd.shape = LoadShape("slime25");
    return crowd;
}

}  // namespace Objects
