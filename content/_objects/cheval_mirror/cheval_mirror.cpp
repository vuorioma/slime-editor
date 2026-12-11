#include "objects/Objects.h"

namespace Objects {

Object ChevalMirror(Scene& scene) {
    MaterialNames materials = {
        {"wood", scene.AddMaterial(Pbr("Dark wood", {.colorTexture = "chair/DarkWood_Albedo", .roughness = 0.6f, .scale = 1.5f}))},
        {"brass", scene.AddMaterial(Plain("Brass", {0.85f, 0.65f, 0.3f}, 0.25f, 1.0f))},
        {"mirror", scene.AddMaterial(Plain("Mirror", {0.95f, 0.95f, 0.95f}, 0.0f, 1.0f))},
    };
    return Object("ChevalMirror", LoadShape("cheval_mirror"), materials);
}

}  // namespace Objects
