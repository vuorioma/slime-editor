#include "objects/Objects.h"

namespace Objects {

Object Sedan(Scene& scene) {
    MaterialNames materials = {
        {"glass", scene.AddMaterial(Plain("Car glass", {0.05f, 0.07f, 0.09f}, 0.05f))},
        {"paint", scene.AddMaterial(Plain("Car blue", {0.08f, 0.2f, 0.5f}, 0.2f, 0.5f))},
        {"trim", scene.AddMaterial(Plain("Bumper", {0.08f, 0.08f, 0.09f}, 0.5f))},
        {"headlight", scene.AddMaterial(Pbr("Headlight", {.color = {}, .emission = {6.0f, 6.0f, 5.0f}}))},
        {"taillight", scene.AddMaterial(Pbr("Taillight", {.color = {}, .emission = {4.0f, 0.2f, 0.1f}}))},
        {"tire", scene.AddMaterial(Plain("Black rubber", {0.03f, 0.03f, 0.03f}, 0.7f))},
        {"rim", scene.AddMaterial(Plain("Rim silver", {0.75f, 0.76f, 0.78f}, 0.25f, 1.0f))},
    };
    return Object("Sedan", LoadShape("sedan"), materials);
}

}  // namespace Objects
