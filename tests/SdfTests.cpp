#include "ShapeCatalog.h"

#include <doctest/doctest.h>

#include <format>

namespace {

float DistanceOf(const SdfShape& shape, float3 p) { return SdfTree::FromShape(shape).Distance(p); }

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
    SdfShape a = Sdf::Sphere(1), b = Sdf::Sphere(1).Move(1.5f, 0, 0);
    CHECK(DistanceOf(a.Union(b), {3, 0, 0}) == doctest::Approx(0.5f));
    CHECK(DistanceOf(a.Subtract(b), {0.75f, 0, 0}) == doctest::Approx(0.25f));
    CHECK(DistanceOf(a.Intersect(b), {0.75f, 0, 0}) == doctest::Approx(-0.25f));
    // A smooth union fills in between: below the hard union where the children are close.
    CHECK(DistanceOf(a.SmoothUnion(b, 0.5f), {0.75f, 1.0f, 0}) < DistanceOf(a.Union(b), {0.75f, 1.0f, 0}));
    CHECK(DistanceOf(a.SmoothUnion(b, 0.5f), {-3, 0, 0}) == doctest::Approx(2));
}

TEST_CASE("consecutive transforms merge into one node") {
    SdfTree tree = SdfTree::FromShape(Sdf::Box(1, 1, 1).Move(1, 0, 0).RotateY(90).Move(0, 2, 0));
    CHECK(tree.Nodes().size() == 2);
    // +X turned 90 degrees about Y points along -Z.
    CHECK(tree.Distance({0, 2, -1}) == doctest::Approx(-0.5f));
}

TEST_CASE("a shared part is one node") {
    SdfShape leg = Sdf::Cylinder(0.1f, 1);
    SdfTree tree = SdfTree::FromShape(Sdf::Union({leg.Mirror(), leg.Round(0.1f)}));
    CHECK(tree.Nodes().size() == 4);
    CHECK(tree.Root() == 3);
}

TEST_CASE("the distance never changes faster than the point moves") {
    PointSampler sampler;
    for (const CatalogShape& entry : ShapeCatalog()) {
        CAPTURE(entry.name);
        SdfTree tree = SdfTree::FromShape(entry.shape);
        Aabb region = entry.lipschitzRegion.value_or(SampleRegion(tree));
        int failures = 0;
        for (int i = 0; i < 2000; ++i) {
            float3 p = sampler.In(region);
            float3 q = sampler.InBall(p, 0.05f);
            if (entry.lipschitzRegion && !region.Contains(q)) continue;
            float change = std::fabs(tree.Distance(p) - tree.Distance(q));
            if (change > Length(p - q) * 1.001f + 1e-5f) ++failures;
        }
        CHECK(failures == 0);
    }
}

TEST_CASE("the distance never overestimates: no surface inside the empty ball it promises") {
    PointSampler sampler;
    for (const CatalogShape& entry : ShapeCatalog()) {
        CAPTURE(entry.name);
        SdfTree tree = SdfTree::FromShape(entry.shape);
        Aabb region = SampleRegion(tree);
        int failures = 0;
        for (int i = 0; i < 300; ++i) {
            float3 p = sampler.In(region);
            float d = tree.Distance(p);
            if (d <= 0.0f) continue;
            for (int j = 0; j < 20; ++j)
                if (tree.Distance(sampler.InBall(p, d * 0.999f)) < -1e-4f) ++failures;
        }
        CHECK(failures == 0);
    }
}

TEST_CASE("bounds contain every point inside the shape") {
    PointSampler sampler;
    for (const CatalogShape& entry : ShapeCatalog()) {
        CAPTURE(entry.name);
        SdfTree tree = SdfTree::FromShape(entry.shape);
        if (!tree.Bounds().IsFinite()) continue;
        Aabb region = SampleRegion(tree);
        int inside = 0, outsideBounds = 0;
        for (int i = 0; i < 20000; ++i) {
            float3 p = sampler.In(region);
            if (tree.Distance(p) > 0.0f) continue;
            ++inside;
            if (!tree.Bounds().Contains(p, 1e-4f)) ++outsideBounds;
        }
        CHECK(inside > 0);
        CHECK(outsideBounds == 0);
    }
}

TEST_CASE("primitives report the slot set closest above them") {
    SdfTree tree = SdfTree::FromShape(Sdf::Union({Sdf::Box(1, 1, 1), Sdf::Sphere(0.3f).Move(2, 0, 0).Slot(2).Slot(5)}));
    CHECK(tree.Sample({0.5f, 0, 0}).materials.WeightOf(0) == doctest::Approx(1));
    CHECK(tree.Sample({2.3f, 0, 0}).materials.WeightOf(2) == doctest::Approx(1));
    CHECK(tree.Slots() == std::vector<uint32_t>{0, 2});
}

TEST_CASE("smooth operations blend materials, hard ones pick one") {
    SdfShape a = Sdf::Sphere(1), b = Sdf::Sphere(1).Move(2, 0, 0).Slot(1);
    SdfTree smooth = SdfTree::FromShape(a.SmoothUnion(b, 0.5f));
    MaterialSet middle = smooth.Sample({1, 0.5f, 0}).materials;
    CHECK(middle.WeightOf(0) == doctest::Approx(0.5f));
    CHECK(middle.WeightOf(1) == doctest::Approx(0.5f));
    CHECK(smooth.Sample({-1, 0, 0}).materials.WeightOf(0) == doctest::Approx(1));

    SdfTree hard = SdfTree::FromShape(a.Union(b));
    CHECK(hard.Sample({0.9f, 0, 0}).materials.WeightOf(0) == doctest::Approx(1));
    CHECK(hard.Sample({1.1f, 0, 0}).materials.WeightOf(1) == doctest::Approx(1));

    // A subtraction's carved faces keep the first child's materials.
    SdfTree carved = SdfTree::FromShape(a.Subtract(Sdf::Sphere(0.5f).Move(1, 0, 0).Slot(1)));
    CHECK(carved.Sample({0.5f, 0, 0}).materials.WeightOf(0) == doctest::Approx(1));

    // A hard intersection takes the child whose surface it is.
    SdfTree intersect = SdfTree::FromShape(Sdf::Box(2, 2, 2).Intersect(Sdf::Sphere(1.2f).Slot(1)));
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
