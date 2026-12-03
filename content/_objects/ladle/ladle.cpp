#include "objects/Objects.h"

namespace Objects {

Object Ladle(Scene& scene) {
    MaterialNames materials = {
        {"steel", scene.AddMaterial(Plain("Steel", {0.75f, 0.75f, 0.77f}, 0.25f, 1.0f))},
    };
    return Object("Ladle", LoadShape("ladle"), materials);
}

}  // namespace Objects
