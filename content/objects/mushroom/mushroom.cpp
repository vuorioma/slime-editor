#include "objects/Objects.h"

namespace Objects {

Object Mushroom(Scene& scene) {
    MaterialNames materials = {
        {"white", scene.AddMaterial(Plain("Mushroom white", {0.92f, 0.9f, 0.84f}, 0.7f))},
        {"cap", scene.AddMaterial(Plain("Mushroom cap", {0.75f, 0.08f, 0.04f}, 0.35f))},
    };
    return Object("Mushroom", LoadShape("mushroom"), materials);
}

}  // namespace Objects
