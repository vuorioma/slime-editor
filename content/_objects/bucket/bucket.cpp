#include "objects/Objects.h"

namespace Objects {

Object Bucket(Scene& scene) {
    MaterialNames materials = {
        {"steel", scene.AddMaterial(Plain("Galvanized steel", {0.66f, 0.68f, 0.7f}, 0.4f, 1.0f))},
        {"wood", scene.AddMaterial(Pbr("Tool handle", {.colorTexture = "dining_table/TableWood_Albedo", .roughness = 0.55f, .scale = 0.3f}))},
    };
    return Object("Bucket", LoadShape("bucket"), materials);
}

}  // namespace Objects
