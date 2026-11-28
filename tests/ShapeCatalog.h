#pragma once

// Shapes covering every SdfNode kind, and the shape library, for the SDF and codegen tests.

#include "shapes/Shapes.h"
#include "core/Sdf.h"

#include <optional>
#include <random>
#include <string>
#include <vector>

struct CatalogShape {
    std::string name;
    Shape shape;
    // Where the distance's gradient is at most 1. Twist and bend scale their distance by a factor
    // derived from the child's bounding radius, so the bound holds within that radius; farther out
    // the distance can change faster, though it still never overestimates. Empty: everywhere.
    std::optional<Aabb> lipschitzRegion = {};
};

inline std::vector<CatalogShape> ShapeCatalog() {
    Shape box = Sdf::Box(1, 0.6f, 0.8f, 0.05f);
    return {
        {"sphere", Sdf::Sphere(0.7f)},
        {"box", box},
        {"capsule", Sdf::Capsule(0.3f, 1.4f)},
        {"cylinder", Sdf::Cylinder(0.4f, 1.0f, 0.05f)},
        {"torus", Sdf::Torus(0.6f, 0.15f)},
        {"cone", Sdf::Cone(1.0f, 0.5f, 0.1f)},
        {"ellipsoid", Sdf::Ellipsoid(0.42f, 0.62f, 0.42f)},
        {"plane", Sdf::Plane({0, 1, 0}, 0.2f)},
        {"translate", box.Move(0.3f, -0.2f, 0.5f)},
        {"transform", box.Rotate({1, 2, 3}, 37).Scale(1.7f).Move(0.2f, 0, 0)},
        {"repeat", Sdf::Sphere(0.2f).Repeat({0.6f, 0, 0.5f}, {2, 0, 1})},
        {"repeat polar", Sdf::Cylinder(0.1f, 1.0f).Move(0.5f, 0, 0).RepeatPolar(8)},
        {"mirror", Sdf::Sphere(0.2f).Move(0.4f, 0.1f, 0.3f).Mirror(true, false, true)},
        {"twist", Sdf::Box(0.6f, 2.0f, 0.3f).Twist(60), Aabb::FromCenter({}, {0.3f, 1.0f, 0.15f})},
        {"bend", Sdf::Box(2.0f, 0.2f, 0.3f).Bend(30), Aabb::FromCenter({}, {1.0f, 0.1f, 0.15f})},
        {"displace", Sdf::Sphere(0.8f).Displace(0.05f, 12)},
        {"noise", Sdf::Box(1, 0.6f, 0.8f).Noise(0.05f, 2, 3)},
        {"round", box.Round(0.1f)},
        {"onion", Sdf::Sphere(0.6f).Onion(0.05f)},
        {"slot", Sdf::Sphere(0.3f).Slot(2)},
        {"bone transform", Sdf::BoneTransform(0, box.Move(0.2f, 0, 0)).SmoothUnion(Sdf::BoneTransform(1, Sdf::Sphere(0.4f)), 0.1f)},
        {"union", Sdf::Union({box, Sdf::Sphere(0.3f).Move(0.8f, 0, 0).Slot(1)})},
        {"union many", Sdf::Union({Sdf::Sphere(0.2f).Move(-1, 0, 0), Sdf::Sphere(0.2f).Move(-0.5f, 0, 0), Sdf::Sphere(0.2f),
                                   Sdf::Sphere(0.2f).Move(0.5f, 0, 0).Slot(1), Sdf::Sphere(0.2f).Move(1, 0, 0).Slot(2),
                                   Sdf::Sphere(0.2f).Move(1.5f, 0.2f, 0)})},
        {"smooth union", box.SmoothUnion(Sdf::Sphere(0.4f).Move(0.5f, 0.2f, 0).Slot(1), 0.2f)},
        {"subtract", box.Subtract(Sdf::Sphere(0.4f).Move(0.5f, 0, 0))},
        {"smooth subtract", box.Subtract(Sdf::Sphere(0.4f).Move(0.5f, 0, 0), 0.1f)},
        {"intersect", box.Intersect(Sdf::Sphere(0.55f).Slot(1))},
        {"smooth intersect", box.Intersect(Sdf::Sphere(0.55f).Slot(1), 0.1f)},
        {"extrude", Sdf::Extrude(Sdf2D::Rectangle({0.8f, 0.6f}, 0.1f).Union(Sdf2D::Circle(0.3f).Move(0.3f, 0.2f)), 0.5f)},
        {"extrude arc", Sdf::Extrude(Sdf2D::Arc(0.5f, 120, 0.1f), 0.2f)},
        {"extrude profile transforms",
         Sdf::Extrude(Sdf2D::Rectangle({0.6f, 0.2f}, 0.05f).Rotate(30).Move(0.2f, 0.1f).Round(0.03f).Subtract(Sdf2D::Circle(0.1f)), 0.4f)},
        {"revolve", Sdf::Revolve(Sdf2D::Segment({0, -0.4f}, {0, 0.4f}).Round(0.1f), 0.3f)},
        {"revolve triangle", Sdf::Revolve(Sdf2D::Triangle({0, -0.3f}, {0.5f, -0.3f}, {0.2f, 0.3f}), 0.1f)},
        {"table", Shapes::Table()},
        {"chair", Shapes::Chair()},
        {"bookshelf", Shapes::Bookshelf(1)},
        {"fluted column", Shapes::FlutedColumn(0.3f, 3)},
        {"wall with doorway", Shapes::WallWithDoorway(6, 3, 0.3f, 1.2f, 2.2f)},
        {"arched doorway", Shapes::WallWithDoorway(6, 3, 0.3f, 1.2f, 2.2f, true)},
        {"crate", Shapes::Crate()},
        {"barrel", Shapes::Barrel()},
        {"hanging lamp", Shapes::HangingLamp(0.75f)},
        {"lamp post", Shapes::LampPost()},
        {"wall light", Shapes::WallLight()},
        {"prism", Shapes::Prism(2, 1, 3)},
        {"pointed arch", Shapes::PointedArch(1.2f, 1.5f, 0.4f)},
        {"urn", Shapes::Urn()},
    };
}

// Uniform random points in a box.
struct PointSampler {
    std::mt19937 random{1234};

    float3 In(const Aabb& box) {
        std::uniform_real_distribution<float> u(0.0f, 1.0f);
        float3 t = {u(random), u(random), u(random)};
        return box.min + (box.max - box.min) * t;
    }

    // A random point within distance radius of center.
    float3 InBall(float3 center, float radius) {
        std::uniform_real_distribution<float> u(-1.0f, 1.0f);
        for (;;) {
            float3 q = {u(random), u(random), u(random)};
            if (Dot(q, q) <= 1.0f) return center + q * radius;
        }
    }
};

// Where to sample a shape: its bounds with a margin, or a fixed box for infinite shapes.
inline Aabb SampleRegion(const Shape& shape) {
    const Aabb& bounds = shape.Bounds();
    if (!bounds.IsFinite()) return Aabb::FromCenter({}, {3, 3, 3});
    return bounds.Expand(0.5f);
}
