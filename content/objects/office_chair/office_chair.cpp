#include "objects/Objects.h"

namespace Objects {

Object OfficeChair(Scene& scene) {
    MaterialNames materials = {
        {"plastic", scene.AddMaterial(Plain("Black plastic", {0.03f, 0.03f, 0.035f}, 0.45f))},
        {"chrome", scene.AddMaterial(Plain("Chrome", {0.85f, 0.85f, 0.87f}, 0.1f, 1.0f))},
        {"fabric", scene.AddMaterial(Plain("Chair fabric", {0.12f, 0.13f, 0.16f}, 0.9f))},
    };
    return Object("OfficeChair", LoadShape("office_chair"), materials);
}

}  // namespace Objects
