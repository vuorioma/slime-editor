#include "objects/Objects.h"

namespace Objects {

Object Candle(Scene& scene) {
    MaterialNames materials = {
        {"brass", scene.AddMaterial(Plain("Brass", {0.85f, 0.65f, 0.3f}, 0.3f, 1.0f))},
        {"wax", scene.AddMaterial(Plain("Wax", {0.93f, 0.9f, 0.8f}, 0.45f))},
        {"wick", scene.AddMaterial(Plain("Wick", {0.05f, 0.04f, 0.03f}, 0.9f))},
        {"flame", scene.AddMaterial(Pbr("Flame", {.color = {}, .emission = {9.0f, 4.5f, 1.2f}}))},
    };
    return Object("Candle", LoadShape("candle"), materials);
}

}  // namespace Objects
