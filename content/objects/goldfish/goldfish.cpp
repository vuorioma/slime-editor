#include "objects/Objects.h"

namespace Objects {

Object Goldfish(Scene& scene) {
    MaterialNames materials = {
        {"gravel", scene.AddMaterial(Plain("Gravel", {0.5f, 0.45f, 0.6f}, 0.8f))},
        {"weed", scene.AddMaterial(Plain("Weed green", {0.15f, 0.5f, 0.15f}, 0.6f))},
        {"fish", scene.AddMaterial(Plain("Goldfish", {0.95f, 0.45f, 0.05f}, 0.3f))},
        {"eye", scene.AddMaterial(Plain("Eye black", {0.02f, 0.02f, 0.02f}, 0.1f))},
    };
    return Object("Goldfish", LoadShape("goldfish"), materials);
}

}  // namespace Objects
