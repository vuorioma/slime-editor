#include "objects/Objects.h"

namespace Objects {

Object SoccerBall(Scene& scene) {
    MaterialNames materials = {
        {"black", scene.AddMaterial(Plain("Patch black", {0.03f, 0.03f, 0.03f}, 0.4f))},
        {"white", scene.AddMaterial(Plain("White leather", {0.92f, 0.92f, 0.9f}, 0.45f))},
    };
    return Object("SoccerBall", LoadShape("soccer_ball"), materials);
}

}  // namespace Objects
