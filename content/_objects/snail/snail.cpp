#include "objects/Objects.h"

namespace Objects {

Object Snail(Scene& scene) {
    MaterialNames materials = {
        {"body", scene.AddMaterial(Plain("Snail body", {0.6f, 0.55f, 0.45f}, 0.3f))},
        {"eye", scene.AddMaterial(Plain("Eye black", {0.02f, 0.02f, 0.02f}, 0.1f))},
        {"shell", scene.AddMaterial(Plain("Snail shell", {0.55f, 0.35f, 0.15f}, 0.35f))},
    };
    return Object("Snail", LoadShape("snail"), materials);
}

}  // namespace Objects
