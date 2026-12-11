#include "objects/Objects.h"

namespace Objects {

Object HotAirBalloon(Scene& scene) {
    MaterialNames materials = {
        {"wicker", scene.AddMaterial(Plain("Wicker", {0.62f, 0.45f, 0.25f}, 0.85f))},
        {"leather", scene.AddMaterial(Plain("Leather", {0.3f, 0.18f, 0.1f}, 0.6f))},
        {"steel", scene.AddMaterial(Plain("Steel", {0.7f, 0.71f, 0.72f}, 0.3f, 1.0f))},
        {"flame", scene.AddMaterial(Pbr("Burner flame", {.color = {}, .emission = {10.0f, 5.0f, 1.5f}}))},
        {"yellow", scene.AddMaterial(Plain("Balloon yellow", {0.95f, 0.75f, 0.1f}, 0.6f))},
        {"red", scene.AddMaterial(Plain("Balloon red", {0.75f, 0.08f, 0.06f}, 0.6f))},
    };
    return Object("HotAirBalloon", LoadShape("hot_air_balloon"), materials);
}

}  // namespace Objects
