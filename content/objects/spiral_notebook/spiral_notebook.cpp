#include "objects/Objects.h"

namespace Objects {

Object SpiralNotebook(Scene& scene) {
    MaterialNames materials = {
        {"cover", scene.AddMaterial(Plain("Cover red", {0.7f, 0.1f, 0.1f}, 0.6f))},
        {"paper", scene.AddMaterial(Plain("Paper", {0.93f, 0.93f, 0.9f}, 0.85f))},
        {"wire", scene.AddMaterial(Plain("Chrome", {0.8f, 0.8f, 0.82f}, 0.15f, 1.0f))},
        {"band", scene.AddMaterial(Plain("Band black", {0.05f, 0.05f, 0.05f}, 0.6f))},
        {"pencil", scene.AddMaterial(Plain("Pencil yellow", {0.95f, 0.75f, 0.1f}, 0.4f))},
        {"wood", scene.AddMaterial(Plain("Pencil wood", {0.85f, 0.7f, 0.5f}, 0.7f))},
        {"eraser", scene.AddMaterial(Plain("Eraser pink", {0.9f, 0.5f, 0.55f}, 0.8f))},
    };
    return Object("SpiralNotebook", LoadShape("spiral_notebook"), materials);
}

}  // namespace Objects
