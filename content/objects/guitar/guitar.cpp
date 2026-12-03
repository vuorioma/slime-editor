#include "objects/Objects.h"

namespace Objects {

Object Guitar(Scene& scene) {
    MaterialNames materials = {
        {"wood", scene.AddMaterial(Textured("Spruce", "dining_table/TableWood", 0.6f, 0.4f))},
        {"dark", scene.AddMaterial(Textured("Dark wood", "chair/DarkWood", 1.5f, 0.6f))},
        {"ivory", scene.AddMaterial(Plain("Ivory", {0.9f, 0.86f, 0.76f}, 0.4f))},
        {"metal", scene.AddMaterial(Plain("String metal", {0.8f, 0.78f, 0.7f}, 0.25f, 1.0f))},
    };
    return Object("Guitar", LoadShape("guitar"), materials);
}

}  // namespace Objects
