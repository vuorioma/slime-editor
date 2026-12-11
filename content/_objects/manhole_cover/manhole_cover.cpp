#include "objects/Objects.h"

namespace Objects {

Object ManholeCover(Scene& scene) {
    MaterialNames materials = {
        {"paving", scene.AddMaterial(Pbr("Paving", {.colorTexture = "fluted_column/Concrete_Albedo", .roughness = 0.9f, .scale = 1.0f}))},
        {"iron", scene.AddMaterial(Plain("Cast iron", {0.08f, 0.08f, 0.08f}, 0.55f, 0.8f))},
        {"slot", scene.AddMaterial(Plain("Slot dark", {0.01f, 0.01f, 0.01f}, 0.9f))},
    };
    return Object("ManholeCover", LoadShape("manhole_cover"), materials);
}

}  // namespace Objects
