#include "objects/Objects.h"

namespace Objects {

Object Tambourine(Scene& scene) {
    MaterialNames materials = {
        {"wood", scene.AddMaterial(Textured("Hoop wood", "dining_table/TableWood", 0.3f, 0.5f))},
        {"skin", scene.AddMaterial(Plain("Drum skin", {0.92f, 0.88f, 0.78f}, 0.7f))},
        {"brass", scene.AddMaterial(Plain("Brass", {0.88f, 0.68f, 0.3f}, 0.2f, 1.0f))},
    };
    return Object("Tambourine", LoadShape("tambourine"), materials);
}

}  // namespace Objects
