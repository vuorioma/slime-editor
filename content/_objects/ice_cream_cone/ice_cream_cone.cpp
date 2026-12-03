#include "objects/Objects.h"

namespace Objects {

Object IceCreamCone(Scene& scene) {
    MaterialNames materials = {
        {"wire", scene.AddMaterial(Plain("Wire", {0.75f, 0.76f, 0.78f}, 0.25f, 1.0f))},
        {"waffle", scene.AddMaterial(Plain("Waffle", {0.8f, 0.58f, 0.3f}, 0.7f))},
        {"strawberry", scene.AddMaterial(Plain("Strawberry ice cream", {0.95f, 0.6f, 0.65f}, 0.5f))},
        {"vanilla", scene.AddMaterial(Plain("Vanilla ice cream", {0.96f, 0.92f, 0.8f}, 0.5f))},
    };
    return Object("IceCreamCone", LoadShape("ice_cream_cone"), materials);
}

}  // namespace Objects
