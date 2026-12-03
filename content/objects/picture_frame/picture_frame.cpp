#include "objects/Objects.h"

namespace Objects {

Object PictureFrame(Scene& scene) {
    MaterialNames materials = {
        {"gilt", scene.AddMaterial(Plain("Gilt", {0.95f, 0.72f, 0.3f}, 0.3f, 1.0f))},
        {"sun", scene.AddMaterial(Plain("Painted sun", {0.98f, 0.75f, 0.25f}, 0.7f))},
        {"sea", scene.AddMaterial(Plain("Painted sea", {0.1f, 0.25f, 0.45f}, 0.7f))},
        {"boat", scene.AddMaterial(Plain("Painted sail", {0.95f, 0.93f, 0.88f}, 0.7f))},
        {"sky", scene.AddMaterial(Plain("Painted sky", {0.9f, 0.55f, 0.4f}, 0.7f))},
    };
    return Object("PictureFrame", LoadShape("picture_frame"), materials);
}

}  // namespace Objects
