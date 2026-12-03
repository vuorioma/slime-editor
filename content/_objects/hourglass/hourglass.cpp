#include "objects/Objects.h"

namespace Objects {

Object Hourglass(Scene& scene) {
    MaterialNames materials = {
        {"wood", scene.AddMaterial(Textured("Dark wood", "chair/DarkWood", 1.0f, 0.6f))},
        {"glass", scene.AddMaterial(Glass("Hourglass glass", {0.97f, 0.97f, 0.95f}, 0.5f))},
        {"sand", scene.AddMaterial(Plain("Sand", {0.85f, 0.7f, 0.45f}, 0.9f))},
    };
    return Object("Hourglass", LoadShape("hourglass"), materials);
}

}  // namespace Objects
