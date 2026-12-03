#include "objects/Objects.h"

namespace Objects {

Object BoxingGlove(Scene& scene) {
    MaterialNames materials = {
        {"leather", scene.AddMaterial(Plain("Glove red", {0.7f, 0.04f, 0.04f}, 0.25f))},
        {"cuff", scene.AddMaterial(Plain("Cuff red", {0.6f, 0.03f, 0.03f}, 0.3f))},
        {"panel", scene.AddMaterial(Plain("White leather", {0.92f, 0.92f, 0.9f}, 0.45f))},
        {"lace", scene.AddMaterial(Plain("Strap black", {0.04f, 0.04f, 0.04f}, 0.5f))},
    };
    return Object("BoxingGlove", LoadShape("boxing_glove"), materials);
}

}  // namespace Objects
