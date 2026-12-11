#include "objects/Objects.h"

namespace Objects {

Object PhoneBooth(Scene& scene) {
    MaterialNames materials = {
        {"paint", scene.AddMaterial(Plain("Booth red", {0.72f, 0.06f, 0.05f}, 0.3f))},
        {"glass", scene.AddMaterial(Pbr("Shelter glass", {.color = {0.85f, 0.95f, 0.95f}, .roughness = 0.02f, .alpha = 0.0f}))},
        {"sign", scene.AddMaterial(Pbr("Booth sign", {.color = {}, .emission = {2.5f, 2.5f, 2.3f}}))},
        {"phone", scene.AddMaterial(Plain("Phone black", {0.04f, 0.04f, 0.045f}, 0.3f, 0.5f))},
    };
    return Object("PhoneBooth", LoadShape("phone_booth"), materials);
}

}  // namespace Objects
