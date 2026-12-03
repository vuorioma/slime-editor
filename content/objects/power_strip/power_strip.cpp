#include "objects/Objects.h"

namespace Objects {

Object PowerStrip(Scene& scene) {
    MaterialNames materials = {
        {"plastic", scene.AddMaterial(Plain("White plastic", {0.9f, 0.9f, 0.88f}, 0.4f))},
        {"socket", scene.AddMaterial(Plain("Socket white", {0.82f, 0.82f, 0.8f}, 0.5f))},
        {"switch", scene.AddMaterial(Plain("Switch red", {0.8f, 0.1f, 0.08f}, 0.3f))},
        {"cable", scene.AddMaterial(Plain("Cable white", {0.88f, 0.88f, 0.86f}, 0.5f))},
    };
    return Object("PowerStrip", LoadShape("power_strip"), materials);
}

}  // namespace Objects
