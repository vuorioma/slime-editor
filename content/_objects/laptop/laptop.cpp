#include "objects/Objects.h"

namespace Objects {

Object Laptop(Scene& scene) {
    MaterialNames materials = {
        {"aluminium", scene.AddMaterial(Plain("Aluminium", {0.78f, 0.79f, 0.81f}, 0.3f, 1.0f))},
        {"keys", scene.AddMaterial(Plain("Black plastic", {0.03f, 0.03f, 0.035f}, 0.45f))},
        {"screen", scene.AddMaterial(Pbr("Screen", {.color = {}, .emission = {0.5f, 0.75f, 1.1f}}))},
    };
    return Object("Laptop", LoadShape("laptop"), materials);
}

}  // namespace Objects
