#include "objects/Objects.h"

namespace Objects {

Object BowlingPins(Scene& scene) {
    MaterialNames materials = {
        {"stripe", scene.AddMaterial(Plain("Red", {0.75f, 0.05f, 0.05f}, 0.4f))},
        {"white", scene.AddMaterial(Plain("Pin white", {0.95f, 0.95f, 0.93f}, 0.15f))},
        {"ball", scene.AddMaterial(Plain("Ball purple", {0.3f, 0.08f, 0.45f}, 0.08f))},
    };
    return Object("BowlingPins", LoadShape("bowling_pins"), materials);
}

}  // namespace Objects
