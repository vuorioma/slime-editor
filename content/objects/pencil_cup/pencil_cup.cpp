#include "objects/Objects.h"

namespace Objects {

Object PencilCup(Scene& scene) {
    MaterialNames materials = {
        {"cup", scene.AddMaterial(Plain("Steel", {0.62f, 0.63f, 0.65f}, 0.3f, 1.0f))},
        {"pencil", scene.AddMaterial(Plain("Pencil yellow", {0.95f, 0.75f, 0.1f}, 0.4f))},
        {"wood", scene.AddMaterial(Plain("Pencil wood", {0.85f, 0.65f, 0.42f}, 0.8f))},
        {"lead", scene.AddMaterial(Plain("Graphite", {0.08f, 0.08f, 0.09f}, 0.4f, 0.5f))},
        {"ferrule", scene.AddMaterial(Plain("Ferrule", {0.8f, 0.75f, 0.6f}, 0.3f, 1.0f))},
        {"eraser", scene.AddMaterial(Plain("Eraser", {0.9f, 0.45f, 0.5f}, 0.8f))},
    };
    return Object("PencilCup", LoadShape("pencil_cup"), materials);
}

}  // namespace Objects
