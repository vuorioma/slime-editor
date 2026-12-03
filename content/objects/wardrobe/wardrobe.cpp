#include "objects/Objects.h"

namespace Objects {

Object Wardrobe(Scene& scene) {
    MaterialNames materials = {
        {"wood", scene.AddMaterial(Textured("Dark wood", "chair/DarkWood", 1.5f, 0.6f))},
        {"brass", scene.AddMaterial(Plain("Brass", {0.85f, 0.65f, 0.3f}, 0.3f, 1.0f))},
    };
    return Object("Wardrobe", LoadShape("wardrobe"), materials);
}

}  // namespace Objects
