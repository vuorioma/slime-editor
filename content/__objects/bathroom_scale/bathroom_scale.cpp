#include "objects/Objects.h"

namespace Objects {

Object BathroomScale(Scene& scene) {
    MaterialNames materials = {
        {"housing", scene.AddMaterial(Plain("Scale base", {0.05f, 0.05f, 0.06f}, 0.5f))},
        {"glass", scene.AddMaterial(Pbr("Scale glass", {.color = {0.85f, 0.95f, 0.95f}, .roughness = 0.02f, .alpha = 0.0f}))},
        {"display", scene.AddMaterial(Pbr("Scale display", {.color = {}, .emission = {0.6f, 1.6f, 2.0f}}))},
    };
    return Object("BathroomScale", LoadShape("bathroom_scale"), materials);
}

}  // namespace Objects
