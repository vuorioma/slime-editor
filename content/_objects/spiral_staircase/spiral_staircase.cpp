#include "objects/Objects.h"

namespace Objects {

Object SpiralStaircase(Scene& scene) {
    MaterialNames materials = {
        {"iron", scene.AddMaterial(Plain("Wrought iron", {0.05f, 0.05f, 0.05f}, 0.5f, 0.8f))},
    };
    return Object("SpiralStaircase", LoadShape("spiral_staircase"), materials);
}

}  // namespace Objects
