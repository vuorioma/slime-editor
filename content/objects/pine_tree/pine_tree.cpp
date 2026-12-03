#include "objects/Objects.h"

namespace Objects {

Object PineTree(Scene& scene) {
    MaterialNames materials = {
        {"bark", scene.AddMaterial(Plain("Bark", {0.22f, 0.15f, 0.1f}, 0.9f))},
        {"needles", scene.AddMaterial(Plain("Pine needles", {0.07f, 0.22f, 0.1f}, 0.75f))},
    };
    return Object("PineTree", LoadShape("pine_tree"), materials);
}

}  // namespace Objects
