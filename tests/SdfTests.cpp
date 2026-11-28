#include "ShapeCatalog.h"

#include <doctest/doctest.h>

#include <format>

namespace {

float DistanceOf(const Shape& shape, float3 p) { return shape.Distance(p); }

}  // namespace

TEST_CASE("primitive distances") {
    CHECK(DistanceOf(Sdf::Sphere(1), {2, 0, 0}) == doctest::Approx(1));
    CHECK(DistanceOf(Sdf::Sphere(1), {}) == doctest::Approx(-1));
    CHECK(DistanceOf(Sdf::Box(2, 2, 2), {2, 0, 0}) == doctest::Approx(1));
    CHECK(DistanceOf(Sdf::Box(2, 2, 2), {2, 2, 0}) == doctest::Approx(std::sqrt(2.0f)));
    CHECK(DistanceOf(Sdf::Box(2, 4, 6), {}) == doctest::Approx(-1));
    CHECK(DistanceOf(Sdf::Box(2, 2, 2, 0.25f), {1, 1, 0}) == doctest::Approx(std::sqrt(2.0f) * 0.25f - 0.25f));
    CHECK(DistanceOf(Sdf::Capsule(0.5f, 3), {0, 2.5f, 0}) == doctest::Approx(1.0f));
    CHECK(DistanceOf(Sdf::Capsule(0.5f, 3), {1, 0.3f, 0}) == doctest::Approx(0.5f));
    CHECK(DistanceOf(Sdf::Cylinder(1, 2), {3, 0, 0}) == doctest::Approx(2));
    CHECK(DistanceOf(Sdf::Cylinder(1, 2), {0, 3, 0}) == doctest::Approx(2));
    CHECK(DistanceOf(Sdf::Torus(1, 0.25f), {1, 0, 0}) == doctest::Approx(-0.25f));
    CHECK(DistanceOf(Sdf::Torus(1, 0.25f), {0, 0, 0}) == doctest::Approx(0.75f));
    CHECK(DistanceOf(Sdf::Cone(2, 1, 0), {0, -2, 0}) == doctest::Approx(1));
    CHECK(DistanceOf(Sdf::Plane({0, 1, 0}, 1), {5, 3, -2}) == doctest::Approx(2));
    CHECK(DistanceOf(Sdf::Ellipsoid(1, 2, 3), {0, 0, 3}) == doctest::Approx(0).epsilon(1e-6));
}

TEST_CASE("2D primitive distances, in the XY plane") {
    auto profile = [](const Profile& p, float x, float y) { return p.AsShape().Distance({x, y, 0}); };
    CHECK(profile(Sdf2D::Circle(1), 2, 0) == doctest::Approx(1));
    CHECK(profile(Sdf2D::Circle(1), 0, 0) == doctest::Approx(-1));
    CHECK(Sdf2D::Circle(1).AsShape().Distance({0, 0, 5}) == doctest::Approx(-1));  // Z does not matter
    CHECK(profile(Sdf2D::Rectangle({2, 1}), 0, 2) == doctest::Approx(1.5f));
    CHECK(profile(Sdf2D::Rectangle({2, 1}, 0.25f), 1, 1) == doctest::Approx(std::sqrt(0.625f) - 0.25f));
    CHECK(profile(Sdf2D::Segment({0, 0}, {2, 0}), 1, 1) == doctest::Approx(1));
    CHECK(profile(Sdf2D::Segment({0, 0}, {2, 0}), 3, 0) == doctest::Approx(1));  // past the end: to the endpoint
    CHECK(profile(Sdf2D::Triangle({0, 0}, {1, 0}, {0, 1}), -1, 0) == doctest::Approx(1));
    CHECK(profile(Sdf2D::Triangle({0, 0}, {1, 0}, {0, 1}), 0.25f, 0.25f) == doctest::Approx(-0.25f));
    CHECK(profile(Sdf2D::Triangle({0, 0}, {1, 0}, {0, 1}), 1, 1) == doctest::Approx(std::sqrt(0.5f)));
    // A 90 degree stroke centered on +Y: inside the aperture, the circle; beyond it, the nearer end.
    CHECK(profile(Sdf2D::Arc(1, 90, 0.2f), 0, 1.5f) == doctest::Approx(0.4f));
    CHECK(profile(Sdf2D::Arc(1, 90, 0.2f), 0, -1.5f) == doctest::Approx(std::sqrt(0.5f + 2.2071f * 2.2071f) - 0.1f));
    CHECK(profile(Sdf2D::Arc(1, 90, 0.2f), 1.5f, 0) == doctest::Approx(std::sqrt(1.12867f) - 0.1f));
}

TEST_CASE("extrusions and revolutions turn profiles into solids") {
    // A circle extruded over height 2, along Z: the side, the cap's rim and the cap's centre.
    Shape cylinder = Sdf::Extrude(Sdf2D::Circle(1), 2);
    CHECK(DistanceOf(cylinder, {2, 0, 0}) == doctest::Approx(1));
    CHECK(DistanceOf(cylinder, {0, 0, 2}) == doctest::Approx(1));
    CHECK(DistanceOf(cylinder, {2, 0, 2}) == doctest::Approx(std::sqrt(2.0f)));  // the rim edge
    CHECK(DistanceOf(cylinder, {0, 0, 0}) == doctest::Approx(-1));
    CHECK(Length(cylinder.Gradient({2, 0.3f, 0.3f}).gradient) == doctest::Approx(1));
    CHECK(cylinder.Gradient({0.2f, 0.1f, 2}).gradient.z == doctest::Approx(1));

    // A rectangle extruded is a box.
    Shape box = Sdf::Box(2, 2, 2);
    Shape slab = Sdf::Extrude(Sdf2D::Rectangle({2, 2}), 2);
    for (float3 p : {float3{1.5f, 0.3f, 1.2f}, float3{0.2f, 0.1f, 0.3f}, float3{-3, 2, -0.5f}})
        CHECK(DistanceOf(slab, p) == doctest::Approx(DistanceOf(box, p)));

    // A circle revolved about an axis one unit away is a torus, and about the axis itself a sphere.
    Shape torus = Sdf::Revolve(Sdf2D::Circle(0.25f), 1);
    for (float3 p : {float3{1, 0, 0}, float3{0, 0, 0}, float3{2, 1, 0.5f}, float3{0.3f, -0.2f, 0.7f}})
        CHECK(DistanceOf(torus, p) == doctest::Approx(DistanceOf(Sdf::Torus(1, 0.25f), p)));
    CHECK(DistanceOf(Sdf::Revolve(Sdf2D::Circle(1)), {0, 0.5f, 0.5f}) == doctest::Approx(std::sqrt(0.5f) - 1));
    CHECK(Sdf::Revolve(Sdf2D::Circle(1)).Gradient({0, 0, 2}).gradient.z == doctest::Approx(1));
}

TEST_CASE("modifiers move and reshape their child") {
    CHECK(DistanceOf(Sdf::Sphere(1).Move(5, 0, 0), {5, 0, 0}) == doctest::Approx(-1));
    CHECK(DistanceOf(Sdf::Sphere(1).Scale(2), {3, 0, 0}) == doctest::Approx(1));
    CHECK(DistanceOf(Sdf::Box(4, 0.2f, 0.2f).RotateY(90), {0, 0, 2}) == doctest::Approx(0).epsilon(1e-5));
    CHECK(DistanceOf(Sdf::Sphere(0.1f).Repeat({1, 0, 0}, {2, 0, 0}), {2, 0, 0}) == doctest::Approx(-0.1f));
    CHECK(DistanceOf(Sdf::Sphere(0.1f).Repeat({1, 0, 0}, {2, 0, 0}), {3, 0, 0}) == doctest::Approx(0.9f));
    CHECK(DistanceOf(Sdf::Sphere(0.1f).Move(1, 0, 0).Mirror(), {-1, 0, 0}) == doctest::Approx(-0.1f));
    CHECK(DistanceOf(Sdf::Sphere(0.1f).Move(1, 0, 0).RepeatPolar(4), {0, 0, 1}) == doctest::Approx(-0.1f));
    CHECK(DistanceOf(Sdf::Sphere(1).Round(0.5f), {2, 0, 0}) == doctest::Approx(0.5f));
    CHECK(DistanceOf(Sdf::Sphere(1).Onion(0.1f), {}) == doctest::Approx(0.9f));
}

TEST_CASE("operations combine their children") {
    Shape a = Sdf::Sphere(1), b = Sdf::Sphere(1).Move(1.5f, 0, 0);
    CHECK(DistanceOf(a.Union(b), {3, 0, 0}) == doctest::Approx(0.5f));
    CHECK(DistanceOf(a.Subtract(b), {0.75f, 0, 0}) == doctest::Approx(0.25f));
    CHECK(DistanceOf(a.Intersect(b), {0.75f, 0, 0}) == doctest::Approx(-0.25f));
    // A smooth union fills in between: below the hard union where the children are close.
    CHECK(DistanceOf(a.SmoothUnion(b, 0.5f), {0.75f, 1.0f, 0}) < DistanceOf(a.Union(b), {0.75f, 1.0f, 0}));
    CHECK(DistanceOf(a.SmoothUnion(b, 0.5f), {-3, 0, 0}) == doctest::Approx(2));
}

TEST_CASE("consecutive transforms merge into one node") {
    Shape shape = Sdf::Box(1, 1, 1).Move(1, 0, 0).RotateY(90).Move(0, 2, 0);
    CHECK(shape.Nodes().size() == 2);
    // +X turned 90 degrees about Y points along -Z.
    CHECK(shape.Distance({0, 2, -1}) == doctest::Approx(-0.5f));
}

TEST_CASE("a shared part is one node") {
    Shape leg = Sdf::Cylinder(0.1f, 1);
    Shape shape = Sdf::Union({leg.Mirror(), leg.Round(0.1f)});
    CHECK(shape.Nodes().size() == 4);
    CHECK(shape.Root() == 3);
}

TEST_CASE("the distance never changes faster than the point moves") {
    PointSampler sampler;
    for (const CatalogShape& entry : ShapeCatalog()) {
        CAPTURE(entry.name);
        Shape shape = entry.shape;
        Aabb region = entry.lipschitzRegion.value_or(SampleRegion(shape));
        int failures = 0;
        for (int i = 0; i < 2000; ++i) {
            float3 p = sampler.In(region);
            float3 q = sampler.InBall(p, 0.05f);
            if (entry.lipschitzRegion && !region.Contains(q)) continue;
            float change = std::fabs(shape.Distance(p) - shape.Distance(q));
            if (change > Length(p - q) * 1.001f + 1e-5f) ++failures;
        }
        CHECK(failures == 0);
    }
}

TEST_CASE("the distance never overestimates: no surface inside the empty ball it promises") {
    PointSampler sampler;
    for (const CatalogShape& entry : ShapeCatalog()) {
        CAPTURE(entry.name);
        Shape shape = entry.shape;
        Aabb region = SampleRegion(shape);
        int failures = 0;
        for (int i = 0; i < 300; ++i) {
            float3 p = sampler.In(region);
            float d = shape.Distance(p);
            if (d <= 0.0f) continue;
            for (int j = 0; j < 20; ++j)
                if (shape.Distance(sampler.InBall(p, d * 0.999f)) < -1e-4f) ++failures;
        }
        CHECK(failures == 0);
    }
}

TEST_CASE("bounds contain every point inside the shape") {
    PointSampler sampler;
    for (const CatalogShape& entry : ShapeCatalog()) {
        CAPTURE(entry.name);
        Shape shape = entry.shape;
        if (!shape.Bounds().IsFinite()) continue;
        Aabb region = SampleRegion(shape);
        int inside = 0, outsideBounds = 0;
        for (int i = 0; i < 20000; ++i) {
            float3 p = sampler.In(region);
            if (shape.Distance(p) > 0.0f) continue;
            ++inside;
            if (!shape.Bounds().Contains(p, 1e-4f)) ++outsideBounds;
        }
        CHECK(inside > 0);
        CHECK(outsideBounds == 0);
    }
}

TEST_CASE("box, cylinder and sphere report UVs in their own frame, in meters") {
    // Box: the face the point is furthest out on, planar on the two axes it spans.
    SdfSample box = Sdf::Box(2, 2, 2).Sample({1, 0.2f, 0.3f});
    CHECK(box.uv.mapped);
    CHECK(box.uv.wrap.x == 0);
    CHECK(box.uv.uv.x == doctest::Approx(0.3f));
    CHECK(box.uv.uv.y == doctest::Approx(0.2f));
    CHECK(Sdf::Box(2, 2, 2).Sample({0.2f, 0.3f, 1}).uv.uv.x == doctest::Approx(0.2f));

    // Cylinder: the side wraps with u as arc length; the caps are planar on X and Z.
    SdfSample side = Sdf::Cylinder(1, 2).Sample({0, 0.5f, 1});
    CHECK(side.uv.wrap.x == doctest::Approx(2 * 3.14159265f));
    CHECK(side.uv.uv.x == doctest::Approx(3.14159265f / 2));
    CHECK(side.uv.uv.y == doctest::Approx(0.5f));
    SdfSample cap = Sdf::Cylinder(1, 2).Sample({0.3f, 1, 0.2f});
    CHECK(cap.uv.mapped);
    CHECK(cap.uv.wrap.x == 0);
    CHECK(cap.uv.uv.x == doctest::Approx(0.3f));
    CHECK(cap.uv.uv.y == doctest::Approx(0.2f));

    // Sphere: longitude along the equator, latitude from pole to pole, both as arc length.
    SdfSample sphere = Sdf::Sphere(1).Sample({0, 0, 1});
    CHECK(sphere.uv.wrap.x == doctest::Approx(2 * 3.14159265f));
    CHECK(sphere.uv.uv.x == doctest::Approx(3.14159265f / 2));
    CHECK(sphere.uv.uv.y == doctest::Approx(0));
}

TEST_CASE("torus, capsule, cone, ellipsoid and plane report UVs too") {
    // Torus: u around the ring, v around the tube, both wrapping.
    SdfSample torus = Sdf::Torus(1, 0.25f).Sample({1.25f, 0, 0});
    CHECK(torus.uv.mapped);
    CHECK(torus.uv.wrap.y == doctest::Approx(2 * 3.14159265f * 0.25f));

    // Capsule: the body's v is the height; the caps continue it as latitude.
    SdfSample body = Sdf::Capsule(0.5f, 3).Sample({0.2f, 0.5f, 0});
    CHECK(body.uv.wrap.x == doctest::Approx(3.14159265f));
    CHECK(body.uv.uv.y == doctest::Approx(0.5f));

    // Cone: the side unrolls into a sector around the apex, which sits at the top here.
    SdfSample side = Sdf::Cone(2, 1, 0).Sample({0.5f, 0, 0});
    CHECK(side.uv.mapped);
    CHECK(side.uv.uv.x == doctest::Approx(std::sqrt(1.25f)));
    CHECK(side.uv.uv.y == doctest::Approx(0));

    CHECK(Sdf::Ellipsoid(1, 1, 1).Sample({0, 0.5f, 0.5f}).uv.mapped);

    // Plane: its own two axes, so the panel maps flat.
    SdfSample plane = Sdf::Plane({0, 0, 1}, 0).Sample({0.3f, 0.2f, 0});
    CHECK(plane.uv.mapped);
    CHECK(plane.uv.uv.x == doctest::Approx(0.3f));
    CHECK(plane.uv.uv.y == doctest::Approx(0.2f));
}

TEST_CASE("UVs follow the surface through operations") {

    // A union takes the UV of the nearer child.
    Shape both = Sdf::Box(2, 2, 2).Union(Sdf::Sphere(0.5f).Move(5, 0, 0));
    CHECK(both.Sample({1, 0.2f, 0.3f}).uv.uv.x == doctest::Approx(0.3f));

    // A cylinder hole's walls take the cylinder's UV, not the box's.
    SdfSample hole = Sdf::Box(4, 4, 4).Subtract(Sdf::Cylinder(0.5f, 4)).Sample({0.5f, 0, 0});
    CHECK(hole.uv.wrap.x == doctest::Approx(3.14159265f));
}

TEST_CASE("primitives report the slot set closest above them") {
    Shape shape = Sdf::Union({Sdf::Box(1, 1, 1), Sdf::Sphere(0.3f).Move(2, 0, 0).Slot(2).Slot(5)});
    CHECK(shape.Sample({0.5f, 0, 0}).materials.WeightOf(0) == doctest::Approx(1));
    CHECK(shape.Sample({2.3f, 0, 0}).materials.WeightOf(2) == doctest::Approx(1));
    CHECK(shape.Slots() == std::vector<uint32_t>{0, 2});
}

TEST_CASE("smooth operations blend materials, hard ones pick one") {
    Shape a = Sdf::Sphere(1), b = Sdf::Sphere(1).Move(2, 0, 0).Slot(1);
    Shape smooth = a.SmoothUnion(b, 0.5f);
    MaterialSet middle = smooth.Sample({1, 0.5f, 0}).materials;
    CHECK(middle.WeightOf(0) == doctest::Approx(0.5f));
    CHECK(middle.WeightOf(1) == doctest::Approx(0.5f));
    CHECK(smooth.Sample({-1, 0, 0}).materials.WeightOf(0) == doctest::Approx(1));

    Shape hard = a.Union(b);
    CHECK(hard.Sample({0.9f, 0, 0}).materials.WeightOf(0) == doctest::Approx(1));
    CHECK(hard.Sample({1.1f, 0, 0}).materials.WeightOf(1) == doctest::Approx(1));

    // A subtraction's carved faces keep the first child's materials.
    Shape carved = a.Subtract(Sdf::Sphere(0.5f).Move(1, 0, 0).Slot(1));
    CHECK(carved.Sample({0.5f, 0, 0}).materials.WeightOf(0) == doctest::Approx(1));

    // A hard intersection takes the child whose surface it is.
    Shape intersect = Sdf::Box(2, 2, 2).Intersect(Sdf::Sphere(1.2f).Slot(1));
    CHECK(intersect.Sample({1, 0, 0}).materials.WeightOf(0) == doctest::Approx(1));
    CHECK(intersect.Sample({0.8f, 0.8f, 0.8f}).materials.WeightOf(1) == doctest::Approx(1));
}

TEST_CASE("material sets merge equal ids and keep the four largest weights") {
    MaterialSet a = MaterialSet::Single(3);
    MaterialSet b = MaterialSet::Blend(MaterialSet::Single(3), MaterialSet::Single(4), 0.25f);
    MaterialSet merged = MaterialSet::Blend(a, b, 0.5f);
    CHECK(merged.count == 2);
    CHECK(merged.WeightOf(3) == doctest::Approx(0.875f));
    CHECK(merged.WeightOf(4) == doctest::Approx(0.125f));

    MaterialSet four = MaterialSet::Single(0);
    for (uint32_t id = 1; id < 4; ++id) four = MaterialSet::Blend(four, MaterialSet::Single(id), 1.0f / (id + 1));
    CHECK(four.count == 4);
    MaterialSet five = MaterialSet::Blend(four, MaterialSet::Single(9), 0.01f);
    CHECK(five.count == 4);
    CHECK(five.WeightOf(9) == 0.0f);
    float total = 0;
    for (uint32_t i = 0; i < five.count; ++i) total += five.weights[i];
    CHECK(total == doctest::Approx(1));

    MaterialSet big = MaterialSet::Blend(four, MaterialSet::Single(9), 0.6f);
    CHECK(big.WeightOf(9) == doctest::Approx(0.6f / (0.6f + 0.4f * 0.75f)));
}

TEST_CASE("remapping slots to material ids merges slots that share a material") {
    MaterialSet slots = MaterialSet::Blend(MaterialSet::Single(0), MaterialSet::Single(1), 0.4f);
    MaterialSet ids = slots.Remap([](uint32_t) { return 7u; });
    CHECK(ids.count == 1);
    CHECK(ids.WeightOf(7) == doctest::Approx(1));
}
