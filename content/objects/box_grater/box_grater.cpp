#include "objects/Objects.h"

namespace Objects {

Object BoxGrater(Scene& scene) {
    MaterialNames materials = {
        {"steel", scene.AddMaterial(Plain("Steel", {0.75f, 0.75f, 0.77f}, 0.25f, 1.0f))},
        {"handle", scene.AddMaterial(Plain("Handle black", {0.03f, 0.03f, 0.03f}, 0.4f))},
    };
    return Object("BoxGrater", LoadShape("box_grater"), materials);
}

}  // namespace Objects
