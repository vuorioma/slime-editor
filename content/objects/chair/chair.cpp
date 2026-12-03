#include "objects/Objects.h"

namespace Objects {

Object Chair(Scene& scene) {
    uint32_t wood = scene.AddMaterial(Textured("DarkWood", "chair/DarkWood", 1.5f, 0.6f));
    return Object("Chair", LoadShape("chair"), {wood});
}

Object ChairSeal(Scene& scene) {
    uint32_t wood = scene.AddMaterial(Textured("DarkWood", "chair/DarkWood", 1.5f, 0.6f));
    return Object("Chair (SEAL)", LoadSealShape("chair"), MaterialNames{{"wood", wood}});
}

}  // namespace Objects
