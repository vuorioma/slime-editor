#include "objects/Objects.h"

namespace Objects {

Object Slippers(Scene& scene) {
    MaterialNames materials = {
        {"sole", scene.AddMaterial(Plain("Sole grey", {0.35f, 0.35f, 0.37f}, 0.8f))},
        {"plush", scene.AddMaterial(Plain("Plush pink", {0.95f, 0.7f, 0.78f}, 0.95f))},
    };
    return Object("Slippers", LoadShape("slippers"), materials);
}

}  // namespace Objects
