#include "objects/Objects.h"

namespace Objects {

Object WateringCan(Scene& scene) {
    MaterialNames materials = {
        {"paint", scene.AddMaterial(Plain("Green paint", {0.12f, 0.38f, 0.2f}, 0.35f))},
        {"brass", scene.AddMaterial(Plain("Brass", {0.85f, 0.65f, 0.3f}, 0.3f, 1.0f))},
    };
    return Object("WateringCan", LoadShape("watering_can"), materials);
}

}  // namespace Objects
