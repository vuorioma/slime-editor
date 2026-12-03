#include "objects/Objects.h"

namespace Objects {

Object TennisRacket(Scene& scene) {
    MaterialNames materials = {
        {"frame", scene.AddMaterial(Plain("Racket frame", {0.08f, 0.09f, 0.1f}, 0.3f, 0.3f))},
        {"string", scene.AddMaterial(Plain("String", {0.9f, 0.88f, 0.7f}, 0.5f))},
        {"grip", scene.AddMaterial(Plain("Grip wrap", {0.85f, 0.85f, 0.82f}, 0.8f))},
    };
    return Object("TennisRacket", LoadShape("tennis_racket"), materials);
}

}  // namespace Objects
