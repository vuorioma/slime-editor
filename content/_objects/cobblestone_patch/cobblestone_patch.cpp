#include "objects/Objects.h"

namespace Objects {

Object CobblestonePatch(Scene& scene) {
    MaterialNames materials = {
        {"earth", scene.AddMaterial(Plain("Earth", {0.15f, 0.11f, 0.08f}, 0.95f))},
        {"stone", scene.AddMaterial(Pbr("Stone", {.color = {0.75f, 0.75f, 0.75f}, .colorTexture = "fluted_column/Concrete_Albedo", .roughness = 0.85f, .scale = 0.5f}))},
    };
    return Object("CobblestonePatch", LoadShape("cobblestone_patch"), materials);
}

}  // namespace Objects
