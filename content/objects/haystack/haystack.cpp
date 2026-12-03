#include "objects/Objects.h"

namespace Objects {

Object Haystack(Scene& scene) {
    MaterialNames materials = {
        {"straw", scene.AddMaterial(Plain("Straw", {0.78f, 0.65f, 0.3f}, 0.9f))},
        {"wood", scene.AddMaterial(Textured("Handle wood", "dining_table/TableWood", 0.3f, 0.5f))},
        {"steel", scene.AddMaterial(Plain("Steel", {0.62f, 0.63f, 0.65f}, 0.3f, 1.0f))},
    };
    return Object("Haystack", LoadShape("haystack"), materials);
}

}  // namespace Objects
