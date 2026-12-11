#include "objects/Objects.h"

namespace Objects {

Object ToyRocket(Scene& scene) {
    MaterialNames materials = {
        {"white", scene.AddMaterial(Plain("White", {0.92f, 0.92f, 0.9f}, 0.5f))},
        {"red", scene.AddMaterial(Plain("Red", {0.7f, 0.06f, 0.05f}, 0.35f))},
        {"brass", scene.AddMaterial(Plain("Brass", {0.85f, 0.65f, 0.3f}, 0.3f, 1.0f))},
        {"glass", scene.AddMaterial(Plain("Porthole", {0.2f, 0.45f, 0.7f}, 0.05f))},
        {"steel", scene.AddMaterial(Plain("Steel", {0.7f, 0.71f, 0.72f}, 0.3f, 1.0f))},
        {"flame", scene.AddMaterial(Pbr("Rocket flame", {.color = {}, .emission = {10.0f, 5.0f, 1.2f}}))},
    };
    return Object("ToyRocket", LoadShape("toy_rocket"), materials);
}

}  // namespace Objects
