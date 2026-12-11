#include "objects/Objects.h"

namespace Objects {

Object DeskLamp(Scene& scene) {
    MaterialNames materials = {
        {"paint", scene.AddMaterial(Plain("Lamp paint", {0.1f, 0.35f, 0.55f}, 0.35f))},
        {"steel", scene.AddMaterial(Plain("Steel", {0.62f, 0.63f, 0.65f}, 0.3f, 1.0f))},
        {"bulb", scene.AddMaterial(Pbr("Desk bulb", {.color = {}, .emission = {10.0f, 8.5f, 6.0f}}))},
    };
    return Object("DeskLamp", LoadShape("desk_lamp"), materials);
}

}  // namespace Objects
