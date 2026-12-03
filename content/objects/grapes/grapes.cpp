#include "objects/Objects.h"

namespace Objects {

Object Grapes(Scene& scene) {
    MaterialNames materials = {
        {"grape", scene.AddMaterial(Plain("Grape", {0.25f, 0.08f, 0.3f}, 0.25f))},
        {"stem", scene.AddMaterial(Plain("Stem brown", {0.3f, 0.2f, 0.1f}, 0.8f))},
    };
    return Object("Grapes", LoadShape("grapes"), materials);
}

}  // namespace Objects
