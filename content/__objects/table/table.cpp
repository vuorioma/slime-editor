#include "objects/Objects.h"

namespace Objects {

Object Table(Scene& scene) {
    uint32_t top = scene.AddMaterial(Plain("Table top", {0.8f, 0.12f, 0.08f}, 0.35f));
    uint32_t legs = scene.AddMaterial(Plain("Table legs", {0.1f, 0.1f, 0.11f}, 0.5f, 1.0f));
    return Object("Table", LoadShape("table"), {top, legs});
}

}  // namespace Objects
