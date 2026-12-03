#include "objects/Objects.h"

namespace Objects {

Object TowelStand(Scene& scene) {
    MaterialNames materials = {
        {"chrome", scene.AddMaterial(Plain("Chrome", {0.85f, 0.85f, 0.87f}, 0.1f, 1.0f))},
        {"white", scene.AddMaterial(Plain("White towel", {0.92f, 0.92f, 0.9f}, 0.95f))},
        {"blue", scene.AddMaterial(Plain("Blue towel", {0.2f, 0.35f, 0.6f}, 0.95f))},
    };
    return Object("TowelStand", LoadShape("towel_stand"), materials);
}

}  // namespace Objects
