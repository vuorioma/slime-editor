#include "objects/Objects.h"

namespace Objects {

Object ParkingMeter(Scene& scene) {
    MaterialNames materials = {
        {"post", scene.AddMaterial(Plain("Post grey", {0.4f, 0.42f, 0.44f}, 0.4f, 0.8f))},
        {"head", scene.AddMaterial(Plain("Head grey", {0.55f, 0.57f, 0.58f}, 0.3f, 0.8f))},
        {"window", scene.AddMaterial(Plain("Dial window", {0.85f, 0.85f, 0.75f}, 0.05f))},
        {"chrome", scene.AddMaterial(Plain("Chrome", {0.85f, 0.85f, 0.87f}, 0.12f, 1.0f))},
    };
    return Object("ParkingMeter", LoadShape("parking_meter"), materials);
}

}  // namespace Objects
