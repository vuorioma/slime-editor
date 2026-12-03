#include "objects/Objects.h"

namespace Objects {

Object Camera(Scene& scene) {
    MaterialNames materials = {
        {"body", scene.AddMaterial(Plain("Black plastic", {0.03f, 0.03f, 0.035f}, 0.35f))},
        {"lens", scene.AddMaterial(Plain("Lens black", {0.05f, 0.05f, 0.05f}, 0.3f, 0.3f))},
        {"ring", scene.AddMaterial(Plain("Grip rubber", {0.02f, 0.02f, 0.02f}, 0.85f))},
        {"glass", scene.AddMaterial(Plain("Lens glass", {0.05f, 0.08f, 0.12f}, 0.02f))},
    };
    return Object("Camera", LoadShape("camera"), materials);
}

}  // namespace Objects
