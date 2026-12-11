#include "objects/Objects.h"

namespace Objects {

Object CelestialSanctuary(Scene& scene) {
    auto plain = [&](const char* name, float3 color, float roughness, float metallic = 0.0f) {
        return scene.AddMaterial(Plain(name, color, roughness, metallic));
    };
    MaterialNames materials = {
        {"dark-basalt", plain("Dark basalt", {0.09f, 0.09f, 0.1f}, 0.85f)},
        {"aged-bronze", plain("Aged bronze", {0.42f, 0.3f, 0.17f}, 0.45f, 1.0f)},
        {"burnished-brass", plain("Burnished brass", {0.78f, 0.62f, 0.3f}, 0.3f, 1.0f)},
        {"alabaster-stone", plain("Alabaster", {0.86f, 0.84f, 0.8f}, 0.6f)},
        {"verdigris-copper", plain("Verdigris copper", {0.27f, 0.55f, 0.47f}, 0.55f, 0.6f)},
        {"starlight-gold", plain("Starlight gold", {1.0f, 0.78f, 0.34f}, 0.2f, 1.0f)},
        {"solstice-ruby", plain("Solstice ruby", {0.6f, 0.05f, 0.08f}, 0.25f)},
        {"equinox-sapphire", plain("Equinox sapphire", {0.08f, 0.18f, 0.6f}, 0.25f)},
        {"lamp-glow", scene.AddMaterial(Pbr("Lamp glow", {.color = {}, .emission = {6.0f, 3.6f, 1.2f}}))},
        {"rune-glow", scene.AddMaterial(Pbr("Rune glow", {.color = {}, .emission = {2.4f, 1.4f, 0.45f}}))},
        {"sun-fire", scene.AddMaterial(Pbr("Sun fire", {.color = {}, .emission = {14.0f, 7.0f, 1.8f}}))},
    };
    // It turns all the time, so nothing of it is baked: its shadows and glow are traced live, and follow it.
    Object sanctuary("CelestialSanctuary", LoadShape("celestial_sanctuary"), materials);
    sanctuary.dynamic = true;
    return sanctuary;
}

}  // namespace Objects
