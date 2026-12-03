#include "objects/Objects.h"

namespace Objects {

Object PicketFence(Scene& scene) {
    MaterialNames materials = {
        {"paint", scene.AddMaterial(Plain("White paint", {0.9f, 0.9f, 0.87f}, 0.5f))},
    };
    return Object("PicketFence", LoadShape("picket_fence"), materials);
}

}  // namespace Objects
