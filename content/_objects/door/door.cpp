#include "objects/Objects.h"

namespace Objects {

Object Door(Scene& scene) {
    MaterialNames materials = {
        {"frame", scene.AddMaterial(Plain("Door frame", {0.92f, 0.92f, 0.9f}, 0.5f))},
        {"paint", scene.AddMaterial(Plain("Door blue", {0.08f, 0.15f, 0.35f}, 0.3f))},
        {"brass", scene.AddMaterial(Plain("Brass", {0.85f, 0.65f, 0.3f}, 0.3f, 1.0f))},
    };
    return Object("Door", LoadShape("door"), materials);
}

}  // namespace Objects
