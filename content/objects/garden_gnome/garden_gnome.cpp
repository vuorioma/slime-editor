#include "objects/Objects.h"

namespace Objects {

Object GardenGnome(Scene& scene) {
    MaterialNames materials = {
        {"boot", scene.AddMaterial(Plain("Black", {0.03f, 0.03f, 0.03f}, 0.5f))},
        {"coat", scene.AddMaterial(Plain("Coat blue", {0.12f, 0.3f, 0.65f}, 0.4f))},
        {"belt", scene.AddMaterial(Plain("Belt brown", {0.3f, 0.18f, 0.08f}, 0.5f))},
        {"skin", scene.AddMaterial(Plain("Gnome skin", {0.92f, 0.7f, 0.55f}, 0.5f))},
        {"beard", scene.AddMaterial(Plain("Beard white", {0.95f, 0.95f, 0.93f}, 0.8f))},
        {"hat", scene.AddMaterial(Plain("Hat red", {0.8f, 0.07f, 0.05f}, 0.4f))},
    };
    return Object("GardenGnome", LoadShape("garden_gnome"), materials);
}

}  // namespace Objects
