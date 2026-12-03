#include "objects/Objects.h"

namespace Objects {

Object PedestalSink(Scene& scene) {
    MaterialNames materials = {
        {"porcelain", scene.AddMaterial(Plain("Porcelain", {0.94f, 0.94f, 0.92f}, 0.15f))},
        {"chrome", scene.AddMaterial(Plain("Chrome", {0.85f, 0.85f, 0.87f}, 0.1f, 1.0f))},
    };
    return Object("PedestalSink", LoadShape("pedestal_sink"), materials);
}

}  // namespace Objects
