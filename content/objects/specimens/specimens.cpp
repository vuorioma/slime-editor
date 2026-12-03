#include "objects/Objects.h"

namespace Objects {

Object Specimens(Scene& scene) {
    auto plain = [&](const char* name, float3 color, float roughness, float metallic = 0.0f) {
        return scene.AddMaterial(Plain(name, color, roughness, metallic));
    };
    MaterialNames materials = {
        {"stone", plain("Plinth stone", {0.55f, 0.53f, 0.5f}, 0.8f)},
        {"gold", plain("Gold", {1.0f, 0.77f, 0.34f}, 0.25f, 1.0f)},
        {"steel", plain("Steel", {0.62f, 0.63f, 0.66f}, 0.3f, 1.0f)},
        {"copper", plain("Copper", {0.95f, 0.64f, 0.54f}, 0.35f, 1.0f)},
        {"clay", plain("Glazed clay", {0.62f, 0.3f, 0.2f}, 0.4f)},
        {"leaf", plain("Leaf", {0.18f, 0.42f, 0.12f}, 0.6f)},
        {"shell", plain("Eggshell", {0.9f, 0.82f, 0.68f}, 0.5f)},
        {"cheese", plain("Cheese", {0.96f, 0.78f, 0.3f}, 0.6f)},
    };
    return Object("Specimens", LoadShape("specimens"), materials);
}

}  // namespace Objects
