#include "objects/Objects.h"

namespace Objects {

Object Padlock(Scene& scene) {
    MaterialNames materials = {
        {"brass", scene.AddMaterial(Plain("Brass", {0.85f, 0.65f, 0.3f}, 0.3f, 1.0f))},
        {"steel", scene.AddMaterial(Plain("Steel", {0.7f, 0.71f, 0.72f}, 0.25f, 1.0f))},
    };
    return Object("Padlock", LoadShape("padlock"), materials);
}

}  // namespace Objects
