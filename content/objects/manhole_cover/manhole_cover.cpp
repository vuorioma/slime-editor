#include "objects/Objects.h"

namespace Objects {

Object ManholeCover(Scene& scene) {
    MaterialNames materials = {
        {"paving", scene.AddMaterial(Textured("Paving", "fluted_column/Concrete", 1.0f, 0.9f))},
        {"iron", scene.AddMaterial(Plain("Cast iron", {0.08f, 0.08f, 0.08f}, 0.55f, 0.8f))},
        {"slot", scene.AddMaterial(Plain("Slot dark", {0.01f, 0.01f, 0.01f}, 0.9f))},
    };
    return Object("ManholeCover", LoadShape("manhole_cover"), materials);
}

}  // namespace Objects
