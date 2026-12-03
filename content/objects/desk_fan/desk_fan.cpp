#include "objects/Objects.h"

namespace Objects {

Object DeskFan(Scene& scene) {
    MaterialNames materials = {
        {"body", scene.AddMaterial(Plain("Fan cream", {0.85f, 0.82f, 0.72f}, 0.35f))},
        {"dark", scene.AddMaterial(Plain("Black", {0.03f, 0.03f, 0.03f}, 0.45f))},
        {"blade", scene.AddMaterial(Plain("Blade", {0.7f, 0.72f, 0.74f}, 0.3f, 1.0f))},
        {"guard", scene.AddMaterial(Plain("Wire", {0.75f, 0.76f, 0.78f}, 0.25f, 1.0f))},
    };
    return Object("DeskFan", LoadShape("desk_fan"), materials);
}

}  // namespace Objects
