#include "objects/Objects.h"

namespace Objects {

Object Crate(Scene& scene, float size, float tint) {
    uint32_t wood = scene.AddMaterial(Textured("CrateWood", "crate/CrateWood", 1.2f, 0.75f, tint));
    return Object("Crate", LoadShape("crate"), {{"size", size}}, MaterialNames{{"wood", wood}});
}

}  // namespace Objects
