#include "objects/Objects.h"

namespace Objects {

Object Rabbit(Scene& scene) {
    MaterialNames materials = {
        {"fur", scene.AddMaterial(Plain("Rabbit fur", {0.6f, 0.57f, 0.52f}, 0.85f))},
        {"pink", scene.AddMaterial(Plain("Nose pink", {0.85f, 0.5f, 0.55f}, 0.5f))},
        {"eye", scene.AddMaterial(Plain("Eye black", {0.02f, 0.02f, 0.02f}, 0.1f))},
        {"tail", scene.AddMaterial(Plain("Tail white", {0.95f, 0.95f, 0.93f}, 0.9f))},
    };
    return Object("Rabbit", LoadShape("rabbit"), materials);
}

}  // namespace Objects
