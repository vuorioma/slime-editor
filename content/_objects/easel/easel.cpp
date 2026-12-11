#include "objects/Objects.h"

namespace Objects {

Object Easel(Scene& scene) {
    MaterialNames materials = {
        {"wood", scene.AddMaterial(Pbr("Wood", {.colorTexture = "dining_table/TableWood_Albedo", .roughness = 0.55f, .scale = 1.0f}))},
        {"linen", scene.AddMaterial(Plain("Canvas", {0.9f, 0.87f, 0.8f}, 0.85f))},
        {"sky", scene.AddMaterial(Plain("Painted sky", {0.35f, 0.55f, 0.85f}, 0.7f))},
        {"sun", scene.AddMaterial(Plain("Painted sun", {0.98f, 0.8f, 0.2f}, 0.7f))},
        {"hills", scene.AddMaterial(Plain("Painted hills", {0.25f, 0.55f, 0.2f}, 0.7f))},
    };
    return Object("Easel", LoadShape("easel"), materials);
}

}  // namespace Objects
