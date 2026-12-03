#include "objects/Objects.h"

namespace Objects {

Object BirdBath(Scene& scene) {
    MaterialNames materials = {
        {"stone", scene.AddMaterial(Textured("Stone", "fluted_column/Concrete", 1.0f, 0.85f, 0.75f))},
        {"water", scene.AddMaterial(Glass("Bath water", {0.6f, 0.8f, 0.85f}, 0.2f))},
        {"bird", scene.AddMaterial(Plain("Robin", {0.45f, 0.3f, 0.2f}, 0.8f))},
        {"beak", scene.AddMaterial(Plain("Black", {0.03f, 0.03f, 0.03f}, 0.5f))},
    };
    return Object("BirdBath", LoadShape("bird_bath"), materials);
}

}  // namespace Objects
