#include "objects/Objects.h"

namespace Objects {

Object BeachBall(Scene& scene) {
    MaterialNames materials = {
        {"white", scene.AddMaterial(Plain("Beach white", {0.94f, 0.94f, 0.92f}, 0.4f))},
        {"yellow", scene.AddMaterial(Plain("Ball yellow", {0.95f, 0.8f, 0.1f}, 0.25f))},
        {"blue", scene.AddMaterial(Plain("Ball blue", {0.1f, 0.3f, 0.8f}, 0.25f))},
        {"red", scene.AddMaterial(Plain("Beach red", {0.8f, 0.08f, 0.06f}, 0.4f))},
    };
    return Object("BeachBall", LoadShape("beach_ball"), materials);
}

}  // namespace Objects
