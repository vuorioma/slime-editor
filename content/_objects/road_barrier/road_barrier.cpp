#include "objects/Objects.h"

namespace Objects {

Object RoadBarrier(Scene& scene) {
    MaterialNames materials = {
        {"steel", scene.AddMaterial(Plain("Steel", {0.62f, 0.63f, 0.65f}, 0.3f, 1.0f))},
        {"red", scene.AddMaterial(Plain("Barrier red", {0.8f, 0.06f, 0.05f}, 0.4f))},
        {"white", scene.AddMaterial(Plain("Barrier white", {0.95f, 0.95f, 0.95f}, 0.4f))},
        {"black", scene.AddMaterial(Plain("Black", {0.03f, 0.03f, 0.03f}, 0.5f))},
        {"lamp", scene.AddMaterial(Pbr("Amber lamp", {.color = {}, .emission = {6.0f, 3.0f, 0.3f}}))},
    };
    return Object("RoadBarrier", LoadShape("road_barrier"), materials);
}

}  // namespace Objects
