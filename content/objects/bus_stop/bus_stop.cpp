#include "objects/Objects.h"

namespace Objects {

Object BusStop(Scene& scene) {
    MaterialNames materials = {
        {"steel", scene.AddMaterial(Plain("Galvanized steel", {0.6f, 0.62f, 0.63f}, 0.4f, 1.0f))},
        {"glass", scene.AddMaterial(Glass("Shelter glass", {0.85f, 0.95f, 0.95f}, 0.5f))},
        {"wood", scene.AddMaterial(Textured("Bench wood", "dining_table/TableWood", 1.0f, 0.55f))},
        {"sign", scene.AddMaterial(Plain("Bus sign blue", {0.05f, 0.25f, 0.65f}, 0.35f))},
    };
    return Object("BusStop", LoadShape("bus_stop"), materials);
}

}  // namespace Objects
