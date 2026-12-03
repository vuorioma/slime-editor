#include "objects/Objects.h"

namespace Objects {

Object Urn(Scene& scene) {
    uint32_t stone = scene.AddMaterial(Plain("Urn stone", {0.62f, 0.58f, 0.5f}, 0.8f));
    uint32_t bush = scene.AddMaterial(Plain("Bush", {0.2f, 0.38f, 0.14f}, 0.9f));
    uint32_t flowers = scene.AddMaterial(Plain("Flowers", {0.8f, 0.2f, 0.35f}, 0.7f));
    return Object("Urn", LoadShape("urn"), MaterialNames{{"stone", stone}, {"bush", bush}, {"flowers", flowers}});
}

}  // namespace Objects
