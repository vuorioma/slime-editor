#include "objects/Objects.h"

namespace Objects {

Object FloorLamp(Scene& scene) {
    MaterialNames materials = {
        {"brass", scene.AddMaterial(Plain("Brass", {0.85f, 0.65f, 0.3f}, 0.3f, 1.0f))},
        {"bulb", scene.AddMaterial(Pbr("Lamp bulb", {.color = {}, .emission = {12.0f, 9.0f, 5.0f}}))},
        {"shade", scene.AddMaterial(Plain("Lamp shade", {0.95f, 0.88f, 0.72f}, 0.9f))},
    };
    return Object("FloorLamp", LoadShape("floor_lamp"), materials);
}

}  // namespace Objects
