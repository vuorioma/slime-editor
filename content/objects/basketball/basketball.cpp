#include "objects/Objects.h"

namespace Objects {

Object Basketball(Scene& scene) {
    MaterialNames materials = {
        {"seam", scene.AddMaterial(Plain("Black", {0.03f, 0.03f, 0.03f}, 0.5f))},
        {"leather", scene.AddMaterial(Plain("Basketball leather", {0.8f, 0.3f, 0.06f}, 0.75f))},
    };
    return Object("Basketball", LoadShape("basketball"), materials);
}

}  // namespace Objects
