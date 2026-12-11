#include "objects/Objects.h"

namespace Objects {

Object Monitor(Scene& scene) {
    MaterialNames materials = {
        {"plastic", scene.AddMaterial(Plain("Black plastic", {0.03f, 0.03f, 0.035f}, 0.45f))},
        {"screen", scene.AddMaterial(Pbr("Screen", {.color = {}, .emission = {0.5f, 0.75f, 1.1f}}))},
    };
    return Object("Monitor", LoadShape("monitor"), materials);
}

}  // namespace Objects
