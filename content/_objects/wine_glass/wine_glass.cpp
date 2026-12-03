#include "objects/Objects.h"

namespace Objects {

Object WineGlass(Scene& scene) {
    MaterialNames materials = {
        {"glass", scene.AddMaterial(Glass("Wine glass"))},
    };
    return Object("WineGlass", LoadShape("wine_glass"), materials);
}

}  // namespace Objects
