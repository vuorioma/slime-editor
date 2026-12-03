#include "objects/Objects.h"

namespace Objects {

Object FilingCabinet(Scene& scene) {
    MaterialNames materials = {
        {"steel", scene.AddMaterial(Plain("Cabinet grey", {0.5f, 0.52f, 0.53f}, 0.4f, 0.6f))},
        {"chrome", scene.AddMaterial(Plain("Chrome", {0.85f, 0.85f, 0.87f}, 0.1f, 1.0f))},
    };
    return Object("FilingCabinet", LoadShape("filing_cabinet"), materials);
}

}  // namespace Objects
