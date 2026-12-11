#include "objects/Objects.h"

namespace Objects {

Object WineGlass(Scene& scene) {
    MaterialNames materials = {
        {"glass", scene.AddMaterial(Pbr("Wine glass", {.roughness = 0.02f, .alpha = 0.0f}))},
    };
    return Object("WineGlass", LoadShape("wine_glass"), materials);
}

}  // namespace Objects
