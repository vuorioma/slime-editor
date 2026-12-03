#include "objects/Objects.h"

namespace Objects {

Object SpiceRack(Scene& scene) {
    MaterialNames materials = {
        {"wood", scene.AddMaterial(Textured("Rack wood", "dining_table/TableWood", 0.4f, 0.55f))},
        {"glass", scene.AddMaterial(Glass("Glass", {0.95f, 0.97f, 0.97f}, 0.3f))},
        {"paprika", scene.AddMaterial(Plain("Paprika", {0.7f, 0.15f, 0.06f}, 0.9f))},
        {"cap", scene.AddMaterial(Plain("Black", {0.03f, 0.03f, 0.035f}, 0.4f))},
        {"turmeric", scene.AddMaterial(Plain("Turmeric", {0.9f, 0.6f, 0.1f}, 0.9f))},
        {"pepper", scene.AddMaterial(Plain("Pepper", {0.12f, 0.1f, 0.08f}, 0.9f))},
        {"herbs", scene.AddMaterial(Plain("Dried herbs", {0.3f, 0.38f, 0.15f}, 0.9f))},
        {"salt", scene.AddMaterial(Plain("Salt", {0.92f, 0.92f, 0.92f}, 0.7f))},
    };
    return Object("SpiceRack", LoadShape("spice_rack"), materials);
}

}  // namespace Objects
