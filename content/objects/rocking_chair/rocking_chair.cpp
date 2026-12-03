#include "objects/Objects.h"

namespace Objects {

Object RockingChair(Scene& scene) {
    MaterialNames materials = {
        {"wood", scene.AddMaterial(Textured("Dark wood", "chair/DarkWood", 1.5f, 0.6f))},
    };
    return Object("RockingChair", LoadShape("rocking_chair"), materials);
}

}  // namespace Objects
