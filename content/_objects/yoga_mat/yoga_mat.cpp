#include "objects/Objects.h"

namespace Objects {

Object YogaMat(Scene& scene) {
    MaterialNames materials = {
        {"mat", scene.AddMaterial(Plain("Mat purple", {0.45f, 0.25f, 0.6f}, 0.85f))},
        {"strap", scene.AddMaterial(Plain("Strap grey", {0.3f, 0.3f, 0.32f}, 0.7f))},
    };
    return Object("YogaMat", LoadShape("yoga_mat"), materials);
}

}  // namespace Objects
