#include "objects/Objects.h"

namespace Objects {

Object BikeRack(Scene& scene) {
    MaterialNames materials = {
        {"steel", scene.AddMaterial(Plain("Galvanized steel", {0.6f, 0.62f, 0.63f}, 0.4f, 1.0f))},
    };
    return Object("BikeRack", LoadShape("bike_rack"), materials);
}

}  // namespace Objects
