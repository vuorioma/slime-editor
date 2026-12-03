#include "objects/Objects.h"

namespace Objects {

Object Whisk(Scene& scene) {
    MaterialNames materials = {
        {"handle", scene.AddMaterial(Plain("Steel", {0.75f, 0.75f, 0.77f}, 0.25f, 1.0f))},
        {"wire", scene.AddMaterial(Plain("Steel", {0.75f, 0.75f, 0.77f}, 0.25f, 1.0f))},
    };
    return Object("Whisk", LoadShape("whisk"), materials);
}

}  // namespace Objects
