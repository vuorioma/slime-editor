#include "objects/Objects.h"

namespace Objects {

Object Staircase(Scene& scene) {
    MaterialNames materials = {
        {"wood", scene.AddMaterial(Textured("Wood", "dining_table/TableWood", 1.0f, 0.55f))},
        {"rail", scene.AddMaterial(Textured("Rail wood", "chair/DarkWood", 1.0f, 0.5f))},
    };
    return Object("Staircase", LoadShape("staircase"), materials);
}

}  // namespace Objects
