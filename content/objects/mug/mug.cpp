#include "objects/Objects.h"

namespace Objects {

Object Mug(Scene& scene) {
    MaterialNames materials = {
        {"ceramic", scene.AddMaterial(Plain("Mug ceramic", {0.85f, 0.83f, 0.78f}, 0.35f))},
        {"coffee", scene.AddMaterial(Plain("Coffee", {0.12f, 0.06f, 0.03f}, 0.08f))},
    };
    return Object("Mug", LoadShape("mug"), materials);
}

}  // namespace Objects
