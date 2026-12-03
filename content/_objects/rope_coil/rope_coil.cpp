#include "objects/Objects.h"

namespace Objects {

Object RopeCoil(Scene& scene) {
    MaterialNames materials = {
        {"rope", scene.AddMaterial(Plain("Rope", {0.72f, 0.6f, 0.4f}, 0.9f))},
    };
    return Object("RopeCoil", LoadShape("rope_coil"), materials);
}

}  // namespace Objects
