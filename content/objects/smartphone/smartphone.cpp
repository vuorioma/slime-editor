#include "objects/Objects.h"

namespace Objects {

Object Smartphone(Scene& scene) {
    MaterialNames materials = {
        {"body", scene.AddMaterial(Plain("Black plastic", {0.03f, 0.03f, 0.035f}, 0.45f))},
        {"screen", scene.AddMaterial(Glowing("Screen", {0.5f, 0.75f, 1.1f}))},
        {"lens", scene.AddMaterial(Glass("Camera lens", {0.3f, 0.35f, 0.4f}, 0.002f))},
    };
    return Object("Smartphone", LoadShape("smartphone"), materials);
}

}  // namespace Objects
