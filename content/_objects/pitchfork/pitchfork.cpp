#include "objects/Objects.h"

namespace Objects {

Object Pitchfork(Scene& scene) {
    MaterialNames materials = {
        {"wood", scene.AddMaterial(Textured("Ash handle", "dining_table/TableWood", 1.0f, 0.5f))},
        {"steel", scene.AddMaterial(Plain("Tool steel", {0.45f, 0.46f, 0.48f}, 0.35f, 1.0f))},
    };
    return Object("Pitchfork", LoadShape("pitchfork"), materials);
}

}  // namespace Objects
