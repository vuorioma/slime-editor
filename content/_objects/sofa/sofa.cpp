#include "objects/Objects.h"

namespace Objects {

Object Sofa(Scene& scene) {
    MaterialNames materials = {
        {"fabric", scene.AddMaterial(Plain("Sofa fabric", {0.42f, 0.52f, 0.4f}, 0.9f))},
        {"wood", scene.AddMaterial(Pbr("Dark wood", {.colorTexture = "chair/DarkWood_Albedo", .roughness = 0.6f, .scale = 1.5f}))},
    };
    return Object("Sofa", LoadShape("sofa"), materials);
}

}  // namespace Objects
