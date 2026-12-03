#include "objects/Objects.h"

namespace Objects {

Object Trumpet(Scene& scene) {
    MaterialNames materials = {
        {"brass", scene.AddMaterial(Plain("Brass", {0.88f, 0.68f, 0.3f}, 0.2f, 1.0f))},
        {"pearl", scene.AddMaterial(Plain("Pearl", {0.95f, 0.93f, 0.9f}, 0.2f))},
    };
    return Object("Trumpet", LoadShape("trumpet"), materials);
}

}  // namespace Objects
