#include "objects/Objects.h"

namespace Objects {

Object Microwave(Scene& scene) {
    MaterialNames materials = {
        {"white", scene.AddMaterial(Plain("Appliance white", {0.9f, 0.9f, 0.9f}, 0.3f))},
        {"glass", scene.AddMaterial(Plain("Dark glass", {0.02f, 0.02f, 0.025f}, 0.05f))},
        {"dark", scene.AddMaterial(Plain("Black", {0.03f, 0.03f, 0.035f}, 0.4f))},
        {"display", scene.AddMaterial(Pbr("Display green", {.color = {}, .emission = {0.3f, 1.5f, 0.5f}}))},
    };
    return Object("Microwave", LoadShape("microwave"), materials);
}

}  // namespace Objects
