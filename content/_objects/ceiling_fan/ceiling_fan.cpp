#include "objects/Objects.h"

namespace Objects {

Object CeilingFan(Scene& scene) {
    MaterialNames materials = {
        {"brass", scene.AddMaterial(Plain("Brass", {0.85f, 0.65f, 0.3f}, 0.3f, 1.0f))},
        {"glass", scene.AddMaterial(Glass("Bowl glass", {0.95f, 0.92f, 0.85f}, 0.2f))},
        {"bulb", scene.AddMaterial(Glowing("Fan bulb", {8.0f, 7.0f, 5.0f}))},
        {"blade", scene.AddMaterial(Textured("Dark wood", "chair/DarkWood", 1.0f, 0.6f))},
    };
    return Object("CeilingFan", LoadShape("ceiling_fan"), materials);
}

}  // namespace Objects
