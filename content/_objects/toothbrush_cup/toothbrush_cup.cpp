#include "objects/Objects.h"

namespace Objects {

Object ToothbrushCup(Scene& scene) {
    MaterialNames materials = {
        {"ceramic", scene.AddMaterial(Plain("Cup ceramic", {0.55f, 0.75f, 0.8f}, 0.25f))},
        {"blue", scene.AddMaterial(Plain("Brush blue", {0.1f, 0.3f, 0.8f}, 0.3f))},
        {"bristle", scene.AddMaterial(Plain("Bristles", {0.95f, 0.95f, 0.95f}, 0.7f))},
        {"green", scene.AddMaterial(Plain("Brush green", {0.15f, 0.6f, 0.25f}, 0.3f))},
        {"tube", scene.AddMaterial(Plain("Toothpaste tube", {0.9f, 0.9f, 0.92f}, 0.35f))},
    };
    return Object("ToothbrushCup", LoadShape("toothbrush_cup"), materials);
}

}  // namespace Objects
