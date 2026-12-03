#include "objects/Objects.h"

namespace Objects {

Object StoneWell(Scene& scene) {
    MaterialNames materials = {
        {"stone", scene.AddMaterial(Textured("Stone", "fluted_column/Concrete", 1.0f, 0.85f, 0.75f))},
        {"water", scene.AddMaterial(Plain("Well water", {0.02f, 0.04f, 0.05f}, 0.05f))},
        {"wood", scene.AddMaterial(Textured("Wood", "crate/CrateWood", 1.0f, 0.75f))},
        {"roof", scene.AddMaterial(Plain("Shingles", {0.35f, 0.22f, 0.15f}, 0.8f))},
        {"rope", scene.AddMaterial(Plain("Rope", {0.75f, 0.68f, 0.5f}, 0.9f))},
    };
    return Object("StoneWell", LoadShape("stone_well"), materials);
}

}  // namespace Objects
