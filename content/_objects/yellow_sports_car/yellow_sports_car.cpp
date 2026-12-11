#include "objects/Objects.h"

namespace Objects {

Object YellowSportsCar(Scene& scene) {
    uint32_t paint = scene.AddMaterial(Plain("Car paint", {0.95f, 0.68f, 0.02f}, 0.25f));
    uint32_t trim = scene.AddMaterial(Plain("Car trim", {0.03f, 0.03f, 0.035f}, 0.4f));
    uint32_t glass = scene.AddMaterial(Plain("Car glass", {0.02f, 0.025f, 0.03f}, 0.05f));
    uint32_t tire = scene.AddMaterial(Plain("Tire", {0.04f, 0.04f, 0.04f}, 0.85f));
    uint32_t metal = scene.AddMaterial(Plain("Wheel metal", {0.35f, 0.35f, 0.37f}, 0.3f, 1.0f));
    uint32_t headlight = scene.AddMaterial(Pbr("Headlight", {.color = {}, .emission = {4.0f, 4.0f, 4.2f}}));
    uint32_t taillight = scene.AddMaterial(Pbr("Taillight", {.color = {}, .emission = {4.0f, 0.15f, 0.1f}}));
    uint32_t interior = scene.AddMaterial(Plain("Car interior", {0.06f, 0.06f, 0.065f}, 0.7f));
    uint32_t mesh = scene.AddMaterial(Plain("Vent mesh", {0.16f, 0.16f, 0.17f}, 0.5f, 1.0f));
    uint32_t chrome = scene.AddMaterial(Plain("Chrome", {0.9f, 0.9f, 0.9f}, 0.05f, 1.0f));
    return Object("YellowSportsCar", LoadShape("yellow_sports_car"),
                  {paint, trim, glass, tire, metal, headlight, taillight, interior, mesh, chrome});
}

}  // namespace Objects
