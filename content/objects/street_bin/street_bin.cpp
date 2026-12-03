#include "objects/Objects.h"

namespace Objects {

Object StreetBin(Scene& scene) {
    MaterialNames materials = {
        {"iron", scene.AddMaterial(Plain("Cast iron", {0.08f, 0.08f, 0.08f}, 0.55f, 0.8f))},
        {"band", scene.AddMaterial(Plain("Band gold", {0.85f, 0.65f, 0.25f}, 0.3f, 1.0f))},
    };
    return Object("StreetBin", LoadShape("street_bin"), materials);
}

}  // namespace Objects
