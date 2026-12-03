#include "objects/Objects.h"

namespace Objects {

Object FlowerVase(Scene& scene) {
    MaterialNames materials = {
        {"glaze", scene.AddMaterial(Plain("Blue glaze", {0.1f, 0.22f, 0.5f}, 0.15f))},
        {"stem", scene.AddMaterial(Plain("Stem green", {0.2f, 0.45f, 0.12f}, 0.6f))},
        {"petal", scene.AddMaterial(Plain("Petal pink", {0.9f, 0.4f, 0.55f}, 0.5f))},
        {"center", scene.AddMaterial(Plain("Flower center", {0.95f, 0.75f, 0.1f}, 0.7f))},
    };
    return Object("FlowerVase", LoadShape("flower_vase"), materials);
}

}  // namespace Objects
