#include "objects/Objects.h"

namespace Objects {

Object Shovel(Scene& scene) {
    MaterialNames materials = {
        {"wood", scene.AddMaterial(Textured("Tool handle", "dining_table/TableWood", 0.3f, 0.55f))},
        {"steel", scene.AddMaterial(Plain("Tool steel", {0.62f, 0.63f, 0.65f}, 0.3f, 1.0f))},
    };
    return Object("Shovel", LoadShape("shovel"), materials);
}

}  // namespace Objects
