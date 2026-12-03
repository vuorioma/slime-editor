#include "objects/Objects.h"

namespace Objects {

Object Fireplace(Scene& scene) {
    MaterialNames materials = {
        {"brick", scene.AddMaterial(Textured("Brick", "wall_with_doorway/Brick", 1.0f, 0.85f))},
        {"soot", scene.AddMaterial(Plain("Soot", {0.03f, 0.03f, 0.03f}, 0.95f))},
        {"stone", scene.AddMaterial(Textured("Hearth stone", "fluted_column/Concrete", 1.0f, 0.8f))},
        {"wood", scene.AddMaterial(Textured("Dark wood", "chair/DarkWood", 1.0f, 0.6f))},
        {"wax", scene.AddMaterial(Plain("Wax", {0.93f, 0.9f, 0.8f}, 0.45f))},
        {"flame", scene.AddMaterial(Glowing("Candle flame", {9.0f, 4.5f, 1.2f}))},
        {"iron", scene.AddMaterial(Plain("Grate iron", {0.1f, 0.1f, 0.1f}, 0.6f, 1.0f))},
        {"log", scene.AddMaterial(Plain("Log", {0.25f, 0.16f, 0.1f}, 0.9f))},
        {"fire", scene.AddMaterial(Glowing("Fire", {10.0f, 4.0f, 0.8f}))},
    };
    return Object("Fireplace", LoadShape("fireplace"), materials);
}

}  // namespace Objects
