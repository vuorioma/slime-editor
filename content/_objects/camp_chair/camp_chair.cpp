#include "objects/Objects.h"

namespace Objects {

Object CampChair(Scene& scene) {
    MaterialNames materials = {
        {"frame", scene.AddMaterial(Plain("Frame", {0.25f, 0.25f, 0.27f}, 0.4f, 1.0f))},
        {"fabric", scene.AddMaterial(Plain("Chair green", {0.15f, 0.35f, 0.2f}, 0.85f))},
        {"arm", scene.AddMaterial(Plain("Black", {0.03f, 0.03f, 0.03f}, 0.5f))},
    };
    return Object("CampChair", LoadShape("camp_chair"), materials);
}

}  // namespace Objects
