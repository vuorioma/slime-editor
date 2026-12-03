#include "objects/Objects.h"

namespace Objects {

Object Potato(Scene& scene) {
    MaterialNames materials = {
        {"potato", scene.AddMaterial(Plain("Potato", {0.6f, 0.45f, 0.28f}, 0.85f))},
    };
    return Object("Potato", LoadShape("potato"), materials);
}

}  // namespace Objects
