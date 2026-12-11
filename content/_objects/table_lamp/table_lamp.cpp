#include "objects/Objects.h"

namespace Objects {

Object TableLamp(Scene& scene) {
    MaterialNames materials = {
        {"ceramic", scene.AddMaterial(Plain("Teal glaze", {0.1f, 0.45f, 0.45f}, 0.2f))},
        {"brass", scene.AddMaterial(Plain("Brass", {0.85f, 0.65f, 0.3f}, 0.3f, 1.0f))},
        {"bulb", scene.AddMaterial(Pbr("Lamp bulb", {.color = {}, .emission = {10.0f, 8.0f, 5.0f}}))},
        {"shade", scene.AddMaterial(Plain("Linen shade", {0.93f, 0.88f, 0.76f}, 0.9f))},
    };
    return Object("TableLamp", LoadShape("table_lamp"), materials);
}

}  // namespace Objects
