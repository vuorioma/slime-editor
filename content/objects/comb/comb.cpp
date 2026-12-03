#include "objects/Objects.h"

namespace Objects {

Object Comb(Scene& scene) {
    MaterialNames materials = {
        {"shell", scene.AddMaterial(Plain("Tortoiseshell", {0.4f, 0.2f, 0.06f}, 0.2f))},
    };
    return Object("Comb", LoadShape("comb"), materials);
}

}  // namespace Objects
