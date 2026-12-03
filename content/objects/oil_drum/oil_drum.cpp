#include "objects/Objects.h"

namespace Objects {

Object OilDrum(Scene& scene) {
    MaterialNames materials = {
        {"band", scene.AddMaterial(Plain("Band white", {0.9f, 0.9f, 0.88f}, 0.5f))},
        {"paint", scene.AddMaterial(Plain("Drum red", {0.6f, 0.08f, 0.05f}, 0.45f, 0.3f))},
        {"steel", scene.AddMaterial(Plain("Steel", {0.62f, 0.63f, 0.65f}, 0.3f, 1.0f))},
    };
    return Object("OilDrum", LoadShape("oil_drum"), materials);
}

}  // namespace Objects
