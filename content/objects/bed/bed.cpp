#include "objects/Objects.h"

namespace Objects {

Object Bed(Scene& scene) {
    MaterialNames materials = {
        {"wood", scene.AddMaterial(Textured("Dark wood", "chair/DarkWood", 1.5f, 0.6f))},
        {"sheet", scene.AddMaterial(Plain("Sheet", {0.92f, 0.92f, 0.9f}, 0.85f))},
        {"blanket", scene.AddMaterial(Plain("Blanket", {0.25f, 0.35f, 0.6f}, 0.9f))},
    };
    return Object("Bed", LoadShape("bed"), materials);
}

}  // namespace Objects
