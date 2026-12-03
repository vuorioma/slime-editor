#include "objects/Objects.h"

namespace Objects {

Object BenchVise(Scene& scene) {
    MaterialNames materials = {
        {"paint", scene.AddMaterial(Plain("Vise blue", {0.1f, 0.25f, 0.55f}, 0.35f, 0.3f))},
        {"steel", scene.AddMaterial(Plain("Steel", {0.62f, 0.63f, 0.65f}, 0.3f, 1.0f))},
    };
    return Object("BenchVise", LoadShape("bench_vise"), materials);
}

}  // namespace Objects
