#include "objects/Objects.h"

namespace Objects {

Object OakTree(Scene& scene) {
    MaterialNames materials = {
        {"bark", scene.AddMaterial(Plain("Bark", {0.22f, 0.15f, 0.1f}, 0.9f))},
        {"leaves", scene.AddMaterial(Plain("Oak leaves", {0.17f, 0.36f, 0.1f}, 0.7f))},
    };
    return Object("OakTree", LoadShape("oak_tree"), materials);
}

}  // namespace Objects
