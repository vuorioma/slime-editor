#include "objects/Objects.h"

namespace Objects {

Object OnionBulb(Scene& scene) {
    MaterialNames materials = {
        {"skin", scene.AddMaterial(Plain("Onion skin", {0.6f, 0.36f, 0.16f}, 0.45f))},
        {"root", scene.AddMaterial(Plain("Onion root", {0.82f, 0.76f, 0.6f}, 0.8f))},
    };
    return Object("OnionBulb", LoadShape("onion_bulb"), materials);
}

}  // namespace Objects
