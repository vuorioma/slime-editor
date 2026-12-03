#include "objects/Objects.h"

namespace Objects {

Object BowQuiver(Scene& scene) {
    MaterialNames materials = {
        {"wood", scene.AddMaterial(Textured("Wood", "dining_table/TableWood", 0.5f, 0.55f))},
        {"leather", scene.AddMaterial(Plain("Leather", {0.35f, 0.2f, 0.1f}, 0.7f))},
        {"string", scene.AddMaterial(Plain("Bowstring", {0.85f, 0.8f, 0.65f}, 0.7f))},
        {"red", scene.AddMaterial(Plain("Fletching red", {0.8f, 0.1f, 0.08f}, 0.7f))},
    };
    return Object("BowQuiver", LoadShape("bow_quiver"), materials);
}

}  // namespace Objects
