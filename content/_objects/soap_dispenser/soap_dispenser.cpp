#include "objects/Objects.h"

namespace Objects {

Object SoapDispenser(Scene& scene) {
    MaterialNames materials = {
        {"glass", scene.AddMaterial(Pbr("Dispenser glass", {.color = {0.95f, 0.97f, 0.97f}, .roughness = 0.02f, .alpha = 0.0f}))},
        {"soap", scene.AddMaterial(Plain("Liquid soap", {0.25f, 0.6f, 0.3f}, 0.1f))},
        {"chrome", scene.AddMaterial(Plain("Chrome", {0.85f, 0.85f, 0.87f}, 0.1f, 1.0f))},
    };
    return Object("SoapDispenser", LoadShape("soap_dispenser"), materials);
}

}  // namespace Objects
