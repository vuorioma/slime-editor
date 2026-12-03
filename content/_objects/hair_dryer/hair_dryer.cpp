#include "objects/Objects.h"

namespace Objects {

Object HairDryer(Scene& scene) {
    MaterialNames materials = {
        {"plastic", scene.AddMaterial(Plain("Dryer pink", {0.85f, 0.45f, 0.55f}, 0.3f))},
        {"grille", scene.AddMaterial(Plain("Grille grey", {0.3f, 0.3f, 0.32f}, 0.5f))},
        {"nozzle", scene.AddMaterial(Plain("Nozzle black", {0.05f, 0.05f, 0.05f}, 0.4f))},
        {"switch", scene.AddMaterial(Plain("Switch white", {0.9f, 0.9f, 0.9f}, 0.4f))},
        {"cord", scene.AddMaterial(Plain("Cord black", {0.05f, 0.05f, 0.05f}, 0.5f))},
    };
    return Object("HairDryer", LoadShape("hair_dryer"), materials);
}

}  // namespace Objects
