#include "objects/Objects.h"

namespace Objects {

Object Crib(Scene& scene) {
    MaterialNames materials = {
        {"paint", scene.AddMaterial(Plain("Crib white", {0.92f, 0.92f, 0.9f}, 0.45f))},
        {"mattress", scene.AddMaterial(Plain("Mattress", {0.85f, 0.88f, 0.92f}, 0.8f))},
        {"blanket", scene.AddMaterial(Plain("Baby blanket", {0.6f, 0.75f, 0.9f}, 0.9f))},
    };
    return Object("Crib", LoadShape("crib"), materials);
}

}  // namespace Objects
