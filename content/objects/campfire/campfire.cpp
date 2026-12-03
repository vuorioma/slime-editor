#include "objects/Objects.h"

namespace Objects {

Object Campfire(Scene& scene) {
    MaterialNames materials = {
        {"stone", scene.AddMaterial(Textured("Stone", "fluted_column/Concrete", 1.0f, 0.85f, 0.7f))},
        {"wood", scene.AddMaterial(Plain("Bark", {0.22f, 0.15f, 0.1f}, 0.9f))},
        {"ember", scene.AddMaterial(Glowing("Embers", {6.0f, 1.5f, 0.2f}))},
        {"flame", scene.AddMaterial(Glowing("Campfire flame", {10.0f, 4.0f, 0.8f}))},
    };
    return Object("Campfire", LoadShape("campfire"), materials);
}

}  // namespace Objects
