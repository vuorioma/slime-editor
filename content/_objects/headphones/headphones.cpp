#include "objects/Objects.h"

namespace Objects {

Object Headphones(Scene& scene) {
    MaterialNames materials = {
        {"band", scene.AddMaterial(Plain("Black plastic", {0.03f, 0.03f, 0.035f}, 0.45f))},
        {"cushion", scene.AddMaterial(Plain("Cushion", {0.08f, 0.08f, 0.08f}, 0.85f))},
        {"cup", scene.AddMaterial(Plain("Cup red", {0.6f, 0.06f, 0.05f}, 0.3f))},
    };
    return Object("Headphones", LoadShape("headphones"), materials);
}

}  // namespace Objects
