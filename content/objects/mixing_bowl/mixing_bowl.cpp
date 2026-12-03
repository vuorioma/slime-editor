#include "objects/Objects.h"

namespace Objects {

Object MixingBowl(Scene& scene) {
    MaterialNames materials = {
        {"glaze", scene.AddMaterial(Plain("Blue glaze", {0.2f, 0.35f, 0.6f}, 0.15f))},
        {"batter", scene.AddMaterial(Plain("Batter", {0.92f, 0.82f, 0.55f}, 0.5f))},
        {"wood", scene.AddMaterial(Textured("Beech", "dining_table/TableWood", 1.0f, 0.55f))},
    };
    return Object("MixingBowl", LoadShape("mixing_bowl"), materials);
}

}  // namespace Objects
