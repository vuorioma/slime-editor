#include "objects/Objects.h"

namespace Objects {

Object Barrel(Scene& scene, float tint) {
    uint32_t wood = scene.AddMaterial(Textured("BarrelWood", "barrel/CrateWood", 1.2f, 0.75f, tint));
    uint32_t iron = scene.AddMaterial(Plain("Iron", {0.25f, 0.24f, 0.23f}, 0.5f, 1.0f));
    return Object("Barrel", LoadShape("barrel"), MaterialNames{{"wood", wood}, {"iron", iron}});
}

}  // namespace Objects
