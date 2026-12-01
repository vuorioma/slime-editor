// A gallery of the engine's shapes on a concrete floor: every primitive, modifier, operation and profile, each on its
// own station. The rows run from the near end to the far end: primitives, then modifiers, then operations, then
// profiles (2D shapes made solid by Extrude and Revolve). F1 to F3 choose how to move.

#include "Engine.h"
#include "core/MaterialBuilders.h"

#include <algorithm>
#include <cmath>
#include <iterator>
#include <string>
#include <vector>

int main(int argc, char** argv) {
    Scene scene;

    // The checker: one repeat every 0.25 m. Brass and red are there for the shapes that have a second material.
    uint32_t checker = scene.AddMaterial(Textured("Checker", "Checker", 0.25f, 1.0f));
    uint32_t concrete = scene.AddMaterial(Textured("Concrete", "Concrete", 2.0f, 0.9f));
    uint32_t brass = scene.AddMaterial(Plain("Brass", {0.9f, 0.7f, 0.3f}, 0.3f, 0.5f));
    uint32_t red = scene.AddMaterial(Plain("Red", {0.8f, 0.12f, 0.08f}, 0.35f));

    Object floor("Floor", Primitives::Box({20, 1, 20}), {concrete});
    floor.colliders = {Collider::Box({20, 1, 20})};
    scene.Add(floor.At({0, -0.5f, 0}));

    // The stations are the cases of one shape, shapes/stations.slang, in this order: each is modeled around its own
    // origin, and lift is how far that is above its lowest point, so it stands on the floor.
    struct Station {
        const char* name;
        float lift;
    };
    const std::vector<std::vector<Station>> sections = {
        // Primitives: sphere, box, capsule, cylinder, torus, cone, ellipsoid and plane.
        {{"Sphere", 0.4f}, {"Box", 0.35f}, {"Capsule", 0.45f}, {"Cylinder", 0.4f}, {"Torus", 0.12f}, {"Cone", 0.4f}, {"Ellipsoid", 0.3f}, {"Plane", 0.495f}},
        // Modifiers: each takes one shape and changes it.
        {{"Transform", 0.4673f}, {"Repeat", 0.3f}, {"RepeatPolar", 0.2f}, {"Mirror", 0.0f}, {"Twist", 0.6f}, {"Bend", 0.5196f}, {"Displace", 0.45f}, {"Noise", 0.28f}, {"Round", 0.3f}, {"Onion", 0.45f}, {"Slot", 0.1f}},
        // Operations: each combines two or more shapes.
        {{"Union", 0.0f}, {"SmoothUnion", 0.05f}, {"Subtract", 0.35f}, {"SmoothSubtract", 0.35f}, {"Intersect", 0.35f}, {"SmoothIntersect", 0.4f}, {"UnionList", 0.0f}, {"SmoothUnionList", 0.0575f}},
        // Profiles: 2D shapes in the XY plane, made solid by extruding (along Z) or revolving (about Y).
        {{"Extrude", 0.2f}, {"ExtrudeArc", 0.2521f}, {"ExtrudeTriangle", 0.27f}, {"Revolve", 0.2f}},
        // A goblet, a bulb with soft joins and a bar from a rounded segment.
        {{"RevolveGoblet", 0.4f}, {"RevolveSmooth", 0.225f}, {"ExtrudeSegment", 0.26f}},
    };
    Shape stations = Shape::Load(ContentPath("examples/gallery/shapes/stations.slang"));

    // Stations are four to a row, and each section starts on a new row. The floor's top is at y = 0.
    const float columns[] = {-2.7f, -0.9f, 0.9f, 2.7f};
    const int perRow = (int)std::size(columns);
    const float spacing = 1.8f;
    float row = 5.4f;  // z of the current row, nearest the camera first
    uint32_t number = 0;
    for (const std::vector<Station>& section : sections) {
        int column = 0;
        for (const Station& station : section) {
            // The second material is for the stations that paint a part with slot 1: brass for Slot, red for SmoothUnion.
            uint32_t second = std::string(station.name) == "SmoothUnion" ? red : brass;
            scene.Add(Object(station.name, {stations, {{"station", number++}}}, {checker, second}).At({columns[column], station.lift, row}));
            if (++column == perRow) {
                column = 0;
                row -= spacing;
            }
        }
        if (column != 0) row -= spacing;
    }

    scene.AddPointLight({0, 4.0f, 3.5f}, {2.0f, 1.9f, 1.7f}, 16, 0.1f);
    scene.AddCamera({0, 4.5f, 8}, {0, 0.4f, 0});

    // The gallery at four times its size. The player is not in the scene, so it keeps its own size.
    for (Object& object : scene.objects) {
        object.local.position = object.local.position * 4.0f;
        object.local.scale *= 4.0f;
    }
    for (Light& light : scene.lights) {
        light.position = light.position * 4.0f;
        light.range *= 4.0f;
        light.bulbRadius *= 4.0f;
    }
    for (Camera& camera : scene.cameras) camera.position = camera.position * 4.0f;

    PlayerController player(scene.Add(PlayerAvatar(scene)), Collider::Capsule(0.3f, 1.8f));
    return RunApp(argc, argv, scene, {.title = "Gallery"}, [&](Frame& frame) { player.Update(frame); });
}
