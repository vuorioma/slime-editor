#include "objects/Objects.h"

namespace Objects {

Object Surfboard(Scene& scene) {
    MaterialNames materials = {
        {"stripe", scene.AddMaterial(Plain("Stripe blue", {0.1f, 0.45f, 0.75f}, 0.2f))},
        {"board", scene.AddMaterial(Plain("Beach white", {0.94f, 0.94f, 0.92f}, 0.4f))},
        {"fin", scene.AddMaterial(Plain("Fin black", {0.04f, 0.04f, 0.04f}, 0.3f))},
        {"leash", scene.AddMaterial(Plain("Leash", {0.95f, 0.5f, 0.1f}, 0.5f))},
    };
    return Object("Surfboard", LoadShape("surfboard"), materials);
}

}  // namespace Objects
