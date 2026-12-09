#include "objects/Objects.h"

namespace Objects {

Object BathroomScale(Scene& scene) {
    MaterialNames materials = {
        {"housing", scene.AddMaterial(Plain("Scale base", {0.05f, 0.05f, 0.06f}, 0.5f))},
        {"glass", scene.AddMaterial(Glass("Scale glass", {0.85f, 0.95f, 0.95f}, 0.2f))},
        {"display", scene.AddMaterial(Glowing("Scale display", {0.6f, 1.6f, 2.0f}))},
    };
    return Object("BathroomScale", LoadShape("bathroom_scale"), materials);
}

}  // namespace Objects
