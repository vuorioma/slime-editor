#include "objects/Objects.h"

namespace Objects {

Object Keyboard(Scene& scene) {
    MaterialNames materials = {
        {"case", scene.AddMaterial(Plain("Keyboard case", {0.12f, 0.12f, 0.13f}, 0.5f))},
        {"keys", scene.AddMaterial(Plain("Keycaps", {0.85f, 0.85f, 0.83f}, 0.5f))},
    };
    return Object("Keyboard", LoadShape("keyboard"), materials);
}

}  // namespace Objects
