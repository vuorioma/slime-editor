#include "objects/Objects.h"

namespace Objects {

Object Window(Scene& scene) {
    MaterialNames materials = {
        {"wall", scene.AddMaterial(Plain("Plaster", {0.85f, 0.8f, 0.72f}, 0.85f))},
        {"stone", scene.AddMaterial(Textured("Stone", "fluted_column/Concrete", 1.0f, 0.85f))},
        {"paint", scene.AddMaterial(Plain("Frame white", {0.93f, 0.93f, 0.9f}, 0.45f))},
        {"glass", scene.AddMaterial(Glass("Window glass", {0.9f, 0.95f, 0.95f}, 0.3f))},
        {"box", scene.AddMaterial(Plain("Box green", {0.15f, 0.3f, 0.2f}, 0.6f))},
        {"flower", scene.AddMaterial(Plain("Geranium", {0.85f, 0.1f, 0.15f}, 0.6f))},
    };
    return Object("Window", LoadShape("window"), materials);
}

}  // namespace Objects
