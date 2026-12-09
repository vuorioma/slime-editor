#include "objects/Objects.h"

namespace Objects {

Object Armchair(Scene& scene) {
    MaterialNames materials = {
        {"fabric", scene.AddMaterial(Plain("Armchair velvet", {0.45f, 0.1f, 0.12f}, 0.85f))},
        {"wood", scene.AddMaterial(Textured("Dark wood", "armchair/DarkWood", 1.0f, 0.6f))},
    };
    return Object("Armchair", LoadShape("armchair"), materials);
}

}  // namespace Objects
