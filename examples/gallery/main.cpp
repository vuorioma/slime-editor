// A gallery of the engine's shapes on a concrete floor: every primitive, modifier, operation and profile, each on its
// own station. The rows run from the near end to the far end: primitives, then modifiers, then operations, then
// profiles (2D shapes made solid by Extrude and Revolve). F1 to F3 choose how to move.

#include "Engine.h"
#include "core/MaterialBuilders.h"

#include <algorithm>
#include <cmath>
#include <iterator>
#include <vector>

int main(int argc, char** argv) {
    Scene scene;

    // The checker: one repeat every 0.25 m. Brass and red are there for the shapes that have a second material.
    uint32_t checker = scene.AddMaterial(Textured("Checker", "Checker", 0.25f, 1.0f));
    uint32_t concrete = scene.AddMaterial(Textured("Concrete", "Concrete", 2.0f, 0.9f));
    uint32_t brass = scene.AddMaterial(Plain("Brass", {0.9f, 0.7f, 0.3f}, 0.3f, 0.5f));
    uint32_t red = scene.AddMaterial(Plain("Red", {0.8f, 0.12f, 0.08f}, 0.35f));

    Object floor("Floor", Sdf::Box(20, 1, 20), {concrete});
    floor.colliders = {Collider::Box({20, 1, 20})};
    scene.Add(floor.At({0, -0.5f, 0}));

    // Stations are four to a row, and each section starts on a new row. The floor's top is at y = 0, and a shape
    // stands on it by its lowest bound, so a shape moved or stretched by its modifiers still sits on the floor.
    const float columns[] = {-2.7f, -0.9f, 0.9f, 2.7f};
    const int perRow = (int)std::size(columns);
    const float spacing = 1.8f;
    float row = 5.4f;  // z of the current row, nearest the camera first
    int column = 0;
    auto place = [&](const char* name, Shape shape, std::vector<uint32_t> materials) {
        float lift = -shape.Bounds().min.y;
        scene.Add(Object(name, shape, materials).At({columns[column], lift, row}));
        if (++column == perRow) {
            column = 0;
            row -= spacing;
        }
    };
    auto nextSection = [&] {
        if (column != 0) {
            column = 0;
            row -= spacing;
        }
    };

    // Primitives: sphere, box, capsule, cylinder, torus, cone, ellipsoid and plane. Each is centered on its origin.
    place("Sphere", Sdf::Sphere(0.4f), {checker});
    place("Box", Sdf::Box(0.7f, 0.7f, 0.7f, 0.05f), {checker});
    place("Capsule", Sdf::Capsule(0.25f, 0.9f), {checker});
    place("Cylinder", Sdf::Cylinder(0.35f, 0.8f, 0.02f), {checker});
    place("Torus", Sdf::Torus(0.35f, 0.12f), {checker});
    place("Cone", Sdf::Cone(0.8f, 0.4f), {checker});
    place("Ellipsoid", Sdf::Ellipsoid(0.45f, 0.3f, 0.35f), {checker});
    // A plane is a half-space, so it is bounded by a 0.99 m by 2 cm box, which leaves a plate standing on its bottom edge.
    place("Plane", Sdf::Plane({0, 0, 1}).Intersect(Sdf::Box(0.99f, 0.99f, 0.02f)), {checker});
    nextSection();

    // Modifiers: each takes one shape and changes it.
    // Transform: turned and scaled, then placed.
    place("Transform", Sdf::Box(0.6f, 0.6f, 0.6f, 0.05f).RotateY(35).RotateZ(20).Scale(1.1f), {checker});
    // Repeat: a 3 by 3 grid of copies.
    place("Repeat", Sdf::Cylinder(0.08f, 0.6f).Repeat({0.4f, 0, 0.4f}, {1, 0, 1}), {checker});
    // RepeatPolar: eight copies around the Y axis.
    place("RepeatPolar", Sdf::Box(0.1f, 0.4f, 0.1f).Move(0.5f, 0, 0).RepeatPolar(8), {checker});
    // Mirror: one cylinder mirrored across the X and Z planes gives four.
    place("Mirror", Sdf::Cylinder(0.12f, 0.5f).Move(0.3f, 0.25f, 0.3f).Mirror(true, false, true), {checker});
    // Twist: a pillar turned about Y, 150 degrees per meter.
    place("Twist", Sdf::Box(0.3f, 1.2f, 0.3f).Twist(150), {checker});
    // Bend: a bar bent in the XY plane, 90 degrees per meter.
    place("Bend", Sdf::Box(1.0f, 0.2f, 0.2f).Bend(90), {checker});
    // Displace: a sphere with sine ripples.
    place("Displace", Sdf::Sphere(0.4f).Displace(0.05f, 18), {checker});
    // Noise: a box whose top is terrain.
    place("Noise", Sdf::Box(1.2f, 0.4f, 1.2f).Noise(0.08f, 3), {checker});
    // Round: a cube inflated by its rounding radius.
    place("Round", Sdf::Box(0.3f, 0.3f, 0.3f).Round(0.15f), {checker});
    // Onion: a hollow shell.
    place("Onion", Sdf::Sphere(0.4f).Onion(0.05f), {checker});
    // Slot: a base in the checker and a ball in brass, picked by slot.
    place("Slot", Sdf::Union({Sdf::Box(0.7f, 0.2f, 0.7f).Slot(0), Sdf::Sphere(0.2f).Move(0, 0.3f, 0).Slot(1)}), {checker, brass});
    nextSection();

    // Operations: each combines two or more shapes. Smoothness 0 is the hard version.
    // Union: a box and a sphere, overlapping.
    place("Union", Sdf::Box(0.5f, 0.5f, 0.5f).Move(-0.2f, 0.25f, 0).Union(Sdf::Sphere(0.35f).Move(0.2f, 0.35f, 0)), {checker});
    // SmoothUnion: the same two, melted together.
    place("SmoothUnion", Sdf::Box(0.5f, 0.5f, 0.5f).Move(-0.2f, 0.25f, 0).SmoothUnion(Sdf::Sphere(0.35f).Move(0.2f, 0.35f, 0).Slot(1), 0.2f), {checker, red});
    // Subtract: a sphere carved out of the middle of a box.
    place("Subtract", Sdf::Box(0.7f, 0.7f, 0.7f).Subtract(Sdf::Sphere(0.45f)), {checker});
    // Subtract, smoothed: a vertical hole through a box, with soft edges.
    place("SmoothSubtract", Sdf::Box(0.7f, 0.7f, 0.7f, 0.05f).Subtract(Sdf::Cylinder(0.25f, 1.0f), 0.1f), {checker});
    // Intersect: only where a box and a sphere overlap.
    place("Intersect", Sdf::Box(0.7f, 0.7f, 0.7f).Intersect(Sdf::Sphere(0.45f)), {checker});
    // Intersect, smoothed: a cylinder cut by a box.
    place("SmoothIntersect", Sdf::Cylinder(0.35f, 0.8f).Intersect(Sdf::Box(0.5f, 1.0f, 0.5f), 0.05f), {checker});
    // Sdf::Union of a list of shapes.
    place("UnionList", Sdf::Union({Sdf::Sphere(0.2f).Move(-0.35f, 0.2f, 0), Sdf::Sphere(0.2f).Move(0.35f, 0.2f, 0), Sdf::Sphere(0.2f).Move(0, 0.2f, 0.3f)}), {checker});
    // Sdf::SmoothUnion of a list of shapes, the way the bush in content/shapes is built.
    place("SmoothUnionList", Sdf::SmoothUnion(0.15f, {Sdf::Sphere(0.3f).Move(0, 0.3f, 0), Sdf::Sphere(0.22f).Move(0.3f, 0.2f, 0.1f), Sdf::Sphere(0.2f).Move(-0.25f, 0.2f, -0.15f)}), {checker});
    nextSection();

    // Profiles: 2D shapes in the XY plane, made solid by Extrude (along Z) or Revolve (about Y).
    // Extrude of a rectangle with a hole through it.
    place("Extrude", Sdf::Extrude(Sdf2D::Rectangle({0.6f, 0.4f}, 0.08f).Subtract(Sdf2D::Circle(0.12f)), 0.25f), {checker});
    // Extrude of a 270 degree arc, a C-shaped stroke.
    place("ExtrudeArc", Sdf::Extrude(Sdf2D::Arc(0.3f, 270, 0.08f), 0.25f), {checker});
    // Extrude of a triangle, a prism.
    place("ExtrudeTriangle", Sdf::Extrude(Sdf2D::Triangle({-0.3f, -0.25f}, {0.3f, -0.25f}, {0, 0.3f}).Round(0.02f), 0.3f), {checker});
    // Revolve of a rounded rectangle set off the axis by 0.3 m: a ring with a square section.
    place("Revolve", Sdf::Revolve(Sdf2D::Rectangle({0.1f, 0.4f}, 0.03f), 0.3f), {checker});
    nextSection();

    // A goblet: a base, a stem and a hollow bowl, each a profile, unioned and then turned about Y.
    Profile base = Sdf2D::Rectangle({0.6f, 0.06f}).Move(0.3f, -0.37f);
    Profile stem = Sdf2D::Rectangle({0.08f, 0.5f}).Move(0.04f, -0.15f);
    Profile bowl = Sdf2D::Circle(0.22f).Move(0, 0.2f).Subtract(Sdf2D::Circle(0.18f).Move(0, 0.27f));
    place("RevolveGoblet", Sdf::Revolve(base.Union(stem).Union(bowl)), {checker});
    // A bulb with soft joins: two circles smoothly unioned in the profile.
    place("RevolveSmooth", Sdf::Revolve(Sdf2D::Circle(0.2f).Move(0.2f, 0).SmoothUnion(Sdf2D::Circle(0.12f).Move(0.15f, 0.3f), 0.1f)), {checker});
    // A rounded segment extruded into a capsule-like bar, then turned a quarter about Y.
    place("ExtrudeSegment", Sdf::Extrude(Sdf2D::Segment({-0.25f, -0.2f}, {0.25f, 0.2f}).Round(0.06f), 0.3f).RotateY(90), {checker});
    nextSection();

    scene.AddPointLight({0, 4.0f, 3.5f}, {2.0f, 1.9f, 1.7f}, 16, 0.1f);
    scene.AddCamera({0, 4.5f, 8}, {0, 0.4f, 0});

    // The gallery at four times its size. The player is not in the scene, so it keeps its own size.
    for (Object& object : scene.objects) {
        object.local.position = object.local.position * 4.0f;
        object.local.scale *= 4.0f;
        if (object.light) {
            object.light->range *= 4.0f;
            object.light->bulbRadius *= 4.0f;
        }
    }

    return RunApp(argc, argv, scene, {.title = "Gallery"});
}
