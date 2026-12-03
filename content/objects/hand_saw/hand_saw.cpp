#include "objects/Objects.h"

namespace Objects {

Object HandSaw(Scene& scene) {
    MaterialNames materials = {
        {"steel", scene.AddMaterial(Plain("Tool steel", {0.62f, 0.63f, 0.65f}, 0.3f, 1.0f))},
        {"wood", scene.AddMaterial(Textured("Tool handle", "dining_table/TableWood", 0.3f, 0.55f))},
        {"brass", scene.AddMaterial(Plain("Brass", {0.85f, 0.65f, 0.3f}, 0.3f, 1.0f))},
    };
    return Object("HandSaw", LoadShape("hand_saw"), materials);
}

}  // namespace Objects
