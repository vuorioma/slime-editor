#include "objects/Objects.h"

namespace Objects {

Object Face(Scene& scene) {
    uint32_t skin = scene.AddMaterial(Plain("Face skin", {0.78f, 0.58f, 0.47f}, 0.55f));
    MaterialNames materials = {
        {"default", skin},  // the ears and the nose
        {"skin", skin},
        {"sclera", scene.AddMaterial(Plain("Face sclera", {0.93f, 0.92f, 0.88f}, 0.3f))},
        {"iris", scene.AddMaterial(Plain("Face iris", {0.24f, 0.38f, 0.5f}, 0.3f))},
        {"pupil", scene.AddMaterial(Plain("Face pupil", {0.02f, 0.02f, 0.02f}, 0.2f))},
        {"lip", scene.AddMaterial(Plain("Face lip", {0.68f, 0.36f, 0.35f}, 0.45f))},
        {"hair", scene.AddMaterial(Plain("Face hair", {0.22f, 0.14f, 0.09f}, 0.75f))},
    };
    return Object("Face", LoadShape("face"), materials);
}

}  // namespace Objects
