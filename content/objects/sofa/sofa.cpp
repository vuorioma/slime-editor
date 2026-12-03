#include "objects/Objects.h"

namespace Objects {

Object Sofa(Scene& scene) {
    MaterialNames materials = {
        {"fabric", scene.AddMaterial(Plain("Sofa fabric", {0.42f, 0.52f, 0.4f}, 0.9f))},
        {"wood", scene.AddMaterial(Textured("Dark wood", "chair/DarkWood", 1.5f, 0.6f))},
    };
    return Object("Sofa", LoadShape("sofa"), materials);
}

}  // namespace Objects
