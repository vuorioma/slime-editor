#include "objects/Objects.h"

namespace Objects {

Object PingPongPaddle(Scene& scene) {
    MaterialNames materials = {
        {"rubber", scene.AddMaterial(Plain("Red", {0.75f, 0.05f, 0.05f}, 0.4f))},
        {"wood", scene.AddMaterial(Pbr("Paddle wood", {.colorTexture = "dining_table/TableWood_Albedo", .roughness = 0.5f, .scale = 1.0f}))},
        {"ball", scene.AddMaterial(Plain("Ball orange", {0.95f, 0.5f, 0.1f}, 0.3f))},
    };
    return Object("PingPongPaddle", LoadShape("ping_pong_paddle"), materials);
}

}  // namespace Objects
