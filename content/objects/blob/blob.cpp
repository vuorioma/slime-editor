#include "objects/Objects.h"

namespace Objects {

Object Blob(Scene& scene, float radius, float blend) {
    uint32_t red = scene.AddMaterial(Plain("Blob red", {0.8f, 0.12f, 0.08f}, 0.35f));
    uint32_t stone = scene.AddMaterial(Plain("Blob stone", {0.55f, 0.53f, 0.5f}, 0.8f));
    return Object("Blob", {LoadShape("blob"), {{"radius", radius}, {"blend", blend}}}, {red, stone});
}

}  // namespace Objects
