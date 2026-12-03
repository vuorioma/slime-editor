#include "objects/Objects.h"

namespace Objects {

Object Tent(Scene& scene) {
    MaterialNames materials = {
        {"canvas", scene.AddMaterial(Plain("Canvas", {0.62f, 0.58f, 0.42f}, 0.85f))},
        {"flap", scene.AddMaterial(Plain("Canvas flap", {0.55f, 0.5f, 0.36f}, 0.85f))},
        {"pole", scene.AddMaterial(Plain("Pole", {0.4f, 0.4f, 0.42f}, 0.4f, 1.0f))},
        {"rope", scene.AddMaterial(Plain("Rope", {0.75f, 0.68f, 0.5f}, 0.9f))},
    };
    return Object("Tent", LoadShape("tent"), materials);
}

}  // namespace Objects
