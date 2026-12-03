#include "objects/Objects.h"

namespace Objects {

Object CobblestonePatch(Scene& scene) {
    MaterialNames materials = {
        {"earth", scene.AddMaterial(Plain("Earth", {0.15f, 0.11f, 0.08f}, 0.95f))},
        {"stone", scene.AddMaterial(Textured("Stone", "fluted_column/Concrete", 0.5f, 0.85f, 0.75f))},
    };
    return Object("CobblestonePatch", LoadShape("cobblestone_patch"), materials);
}

}  // namespace Objects
