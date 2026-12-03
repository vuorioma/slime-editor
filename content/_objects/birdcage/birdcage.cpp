#include "objects/Objects.h"

namespace Objects {

Object Birdcage(Scene& scene) {
    MaterialNames materials = {
        {"brass", scene.AddMaterial(Plain("Brass", {0.85f, 0.65f, 0.3f}, 0.3f, 1.0f))},
        {"bird", scene.AddMaterial(Plain("Canary", {0.98f, 0.82f, 0.15f}, 0.6f))},
        {"beak", scene.AddMaterial(Plain("Beak", {0.95f, 0.5f, 0.1f}, 0.5f))},
        {"eye", scene.AddMaterial(Plain("Black", {0.03f, 0.03f, 0.03f}, 0.45f))},
    };
    return Object("Birdcage", LoadShape("birdcage"), materials);
}

}  // namespace Objects
