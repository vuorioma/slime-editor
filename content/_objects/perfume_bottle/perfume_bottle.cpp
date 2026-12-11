#include "objects/Objects.h"

namespace Objects {

Object PerfumeBottle(Scene& scene) {
    MaterialNames materials = {
        {"perfume", scene.AddMaterial(Pbr("Perfume", {.color = {0.95f, 0.35f, 0.55f}, .roughness = 0.02f, .alpha = 0.0f}))},
        {"gold", scene.AddMaterial(Plain("Gold", {1.0f, 0.78f, 0.35f}, 0.25f, 1.0f))},
        {"tube", scene.AddMaterial(Plain("Tube gold", {0.85f, 0.65f, 0.3f}, 0.5f))},
        {"bulb", scene.AddMaterial(Plain("Bulb rose", {0.65f, 0.15f, 0.3f}, 0.6f))},
    };
    return Object("PerfumeBottle", LoadShape("perfume_bottle"), materials);
}

}  // namespace Objects
