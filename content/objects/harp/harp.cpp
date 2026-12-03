#include "objects/Objects.h"

namespace Objects {

Object Harp(Scene& scene) {
    MaterialNames materials = {
        {"wood", scene.AddMaterial(Textured("Harp wood", "dining_table/TableWood", 1.0f, 0.4f))},
        {"gold", scene.AddMaterial(Plain("Gold string", {1.0f, 0.8f, 0.4f}, 0.2f, 1.0f))},
    };
    return Object("Harp", LoadShape("harp"), materials);
}

}  // namespace Objects
