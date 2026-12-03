#include "objects/Objects.h"

namespace Objects {

Object MoonLamp(Scene& scene) {
    MaterialNames materials = {
        {"wood", scene.AddMaterial(Textured("Dark wood", "chair/DarkWood", 1.0f, 0.6f))},
        {"brass", scene.AddMaterial(Plain("Brass", {0.85f, 0.65f, 0.3f}, 0.3f, 1.0f))},
        {"glow", scene.AddMaterial(Glowing("Moon glow", {3.0f, 2.7f, 1.6f}))},
    };
    return Object("MoonLamp", LoadShape("moon_lamp"), materials);
}

}  // namespace Objects
