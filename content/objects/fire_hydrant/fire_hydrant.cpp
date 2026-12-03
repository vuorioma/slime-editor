#include "objects/Objects.h"

namespace Objects {

Object FireHydrant(Scene& scene) {
    MaterialNames materials = {
        {"red", scene.AddMaterial(Plain("Hydrant red", {0.7f, 0.05f, 0.03f}, 0.35f, 0.2f))},
        {"metal", scene.AddMaterial(Plain("Hydrant caps", {0.55f, 0.55f, 0.55f}, 0.4f, 1.0f))},
    };
    return Object("FireHydrant", LoadShape("fire_hydrant"), materials);
}

}  // namespace Objects
