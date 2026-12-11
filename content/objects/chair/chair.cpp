#include "objects/Objects.h"

namespace Objects {

Object Chair(Scene& scene) {
    uint32_t wood = scene.AddMaterial(Pbr("DarkWood", {.colorTexture = "chair/DarkWood_Albedo", .roughness = 0.6f, .scale = 1.5f}));
    return Object("Chair", LoadShape("chair"), MaterialNames{{"wood", wood}});
}

}  // namespace Objects
