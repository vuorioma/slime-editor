#include "objects/Objects.h"

namespace Objects {

Object Sword(Scene& scene) {
    MaterialNames materials = {
        {"steel", scene.AddMaterial(Plain("Blade steel", {0.75f, 0.76f, 0.78f}, 0.2f, 1.0f))},
        {"brass", scene.AddMaterial(Plain("Brass", {0.85f, 0.65f, 0.3f}, 0.3f, 1.0f))},
        {"leather", scene.AddMaterial(Plain("Leather", {0.35f, 0.2f, 0.1f}, 0.7f))},
    };
    return Object("Sword", LoadShape("sword"), materials);
}

}  // namespace Objects
