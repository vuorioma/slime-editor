#include "objects/Objects.h"

namespace Objects {

Object KickScooter(Scene& scene) {
    MaterialNames materials = {
        {"deck", scene.AddMaterial(Plain("Deck blue", {0.1f, 0.3f, 0.7f}, 0.35f, 0.3f))},
        {"grip", scene.AddMaterial(Plain("Grip", {0.04f, 0.04f, 0.04f}, 0.9f))},
        {"wheel", scene.AddMaterial(Plain("Wheel", {0.95f, 0.9f, 0.7f}, 0.4f))},
        {"steel", scene.AddMaterial(Plain("Steel", {0.7f, 0.71f, 0.72f}, 0.3f, 1.0f))},
    };
    return Object("KickScooter", LoadShape("kick_scooter"), materials);
}

}  // namespace Objects
