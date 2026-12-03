#include "objects/Objects.h"

namespace Objects {

Object Teacup(Scene& scene) {
    MaterialNames materials = {
        {"china", scene.AddMaterial(Plain("China", {0.95f, 0.95f, 0.93f}, 0.15f))},
        {"tea", scene.AddMaterial(Plain("Tea", {0.35f, 0.15f, 0.04f}, 0.05f))},
        {"gold", scene.AddMaterial(Plain("Gold", {1.0f, 0.78f, 0.35f}, 0.25f, 1.0f))},
    };
    return Object("Teacup", LoadShape("teacup"), materials);
}

}  // namespace Objects
