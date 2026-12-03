#include "objects/Objects.h"

namespace Objects {

Object PingPongPaddle(Scene& scene) {
    MaterialNames materials = {
        {"rubber", scene.AddMaterial(Plain("Red", {0.75f, 0.05f, 0.05f}, 0.4f))},
        {"wood", scene.AddMaterial(Textured("Paddle wood", "dining_table/TableWood", 1.0f, 0.5f))},
        {"ball", scene.AddMaterial(Plain("Ball orange", {0.95f, 0.5f, 0.1f}, 0.3f))},
    };
    return Object("PingPongPaddle", LoadShape("ping_pong_paddle"), materials);
}

}  // namespace Objects
