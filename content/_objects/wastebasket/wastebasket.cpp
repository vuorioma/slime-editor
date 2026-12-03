#include "objects/Objects.h"

namespace Objects {

Object Wastebasket(Scene& scene) {
    MaterialNames materials = {
        {"metal", scene.AddMaterial(Plain("Black wire", {0.05f, 0.05f, 0.05f}, 0.4f, 1.0f))},
        {"paper", scene.AddMaterial(Plain("Paper", {0.92f, 0.92f, 0.9f}, 0.8f))},
    };
    return Object("Wastebasket", LoadShape("wastebasket"), materials);
}

}  // namespace Objects
