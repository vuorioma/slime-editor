#include "objects/Objects.h"

namespace Objects {

Object ChevalMirror(Scene& scene) {
    MaterialNames materials = {
        {"wood", scene.AddMaterial(Textured("Dark wood", "chair/DarkWood", 1.5f, 0.6f))},
        {"brass", scene.AddMaterial(Plain("Brass", {0.85f, 0.65f, 0.3f}, 0.25f, 1.0f))},
        {"mirror", scene.AddMaterial(Plain("Mirror", {0.95f, 0.95f, 0.95f}, 0.0f, 1.0f))},
    };
    return Object("ChevalMirror", LoadShape("cheval_mirror"), materials);
}

}  // namespace Objects
