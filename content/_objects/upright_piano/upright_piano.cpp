#include "objects/Objects.h"

namespace Objects {

Object UprightPiano(Scene& scene) {
    MaterialNames materials = {
        {"case", scene.AddMaterial(Plain("Piano black", {0.02f, 0.02f, 0.025f}, 0.1f))},
        {"ivory", scene.AddMaterial(Plain("Ivory keys", {0.95f, 0.93f, 0.88f}, 0.3f))},
        {"ebony", scene.AddMaterial(Plain("Ebony", {0.02f, 0.02f, 0.02f}, 0.3f))},
        {"brass", scene.AddMaterial(Plain("Brass", {0.88f, 0.68f, 0.3f}, 0.2f, 1.0f))},
    };
    return Object("UprightPiano", LoadShape("upright_piano"), materials);
}

}  // namespace Objects
