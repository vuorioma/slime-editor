#include "objects/Objects.h"

namespace Objects {

Object TrafficCone(Scene& scene) {
    MaterialNames materials = {
        {"base", scene.AddMaterial(Plain("Black rubber", {0.03f, 0.03f, 0.03f}, 0.85f))},
        {"band", scene.AddMaterial(Plain("Reflective white", {0.95f, 0.95f, 0.95f}, 0.25f))},
        {"orange", scene.AddMaterial(Plain("Cone orange", {0.95f, 0.3f, 0.03f}, 0.45f))},
    };
    return Object("TrafficCone", LoadShape("traffic_cone"), materials);
}

}  // namespace Objects
