#include "objects/Objects.h"

namespace Objects {

Object Skateboard(Scene& scene) {
    MaterialNames materials = {
        {"grip", scene.AddMaterial(Plain("Grip tape", {0.04f, 0.04f, 0.04f}, 0.95f))},
        {"deck", scene.AddMaterial(Textured("Maple deck", "dining_table/TableWood", 0.5f, 0.5f))},
        {"metal", scene.AddMaterial(Plain("Steel", {0.62f, 0.63f, 0.65f}, 0.3f, 1.0f))},
        {"wheel", scene.AddMaterial(Plain("Wheel urethane", {0.95f, 0.9f, 0.75f}, 0.4f))},
    };
    return Object("Skateboard", LoadShape("skateboard"), materials);
}

}  // namespace Objects
