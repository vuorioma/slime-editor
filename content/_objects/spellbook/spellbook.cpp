#include "objects/Objects.h"

namespace Objects {

Object Spellbook(Scene& scene) {
    MaterialNames materials = {
        {"leather", scene.AddMaterial(Plain("Leather", {0.35f, 0.2f, 0.1f}, 0.7f))},
        {"page", scene.AddMaterial(Plain("Old paper", {0.88f, 0.8f, 0.62f}, 0.85f))},
        {"rune", scene.AddMaterial(Pbr("Rune glow", {.color = {}, .emission = {0.8f, 1.6f, 3.0f}}))},
        {"brass", scene.AddMaterial(Plain("Brass", {0.85f, 0.65f, 0.3f}, 0.3f, 1.0f))},
        {"ribbon", scene.AddMaterial(Plain("Ribbon", {0.6f, 0.05f, 0.05f}, 0.6f))},
    };
    return Object("Spellbook", LoadShape("spellbook"), materials);
}

}  // namespace Objects
