#include "ShapeCatalog.h"

#include <doctest/doctest.h>

#include <algorithm>
#include <cmath>
#include <string>

namespace {

// The gradient of a shape's distance by central differences, at p.
float3 NumericGradient(const Shape& shape, float3 p, float step) {
    auto along = [&](float3 axis) {
        return (shape.Distance(p + axis * step) - shape.Distance(p - axis * step)) / (2 * step);
    };
    return {along({1, 0, 0}), along({0, 1, 0}), along({0, 0, 1})};
}

// Random points where the gradient is compared, from the catalog's region of validity.
std::vector<float3> SamplePoints(const CatalogShape& entry, int count) {
    PointSampler sampler;
    Aabb region = entry.lipschitzRegion.value_or(Aabb::FromCenter({}, {1.5f, 1.5f, 1.5f}));
    std::vector<float3> points;
    for (int i = 0; i < count; ++i) points.push_back(sampler.In(region));
    return points;
}

}  // namespace

// Creases, where two surfaces meet, are where the distance is not smooth: central differences straddle them and
// disagree with the gradient on one side, so a small fraction of points may fail.
TEST_CASE("analytic gradients match central differences") {
    constexpr float kStep = 1e-3f;
    constexpr int kSamples = 400;
    for (const CatalogShape& entry : ShapeCatalog()) {
        int disagreements = 0;
        for (float3 p : SamplePoints(entry, kSamples)) {
            SdfGradient value = entry.shape.Gradient(p);
            CHECK(value.distance == doctest::Approx(entry.shape.Distance(p)).epsilon(1e-5));
            float3 numeric = NumericGradient(entry.shape, p, kStep);
            float tolerance = 0.02f * std::max(1.0f, Length(numeric));
            if (Length(value.gradient - numeric) > tolerance) ++disagreements;
        }
        INFO(entry.name);
        CHECK(disagreements <= kSamples / 50);
    }
}

// Where the distance is exact, its gradient has length 1 everywhere it is smooth.
TEST_CASE("exact distances have unit gradients") {
    const std::vector<std::string> exact = {"sphere", "box",   "capsule", "cylinder", "torus",         "cone",
                                            "plane",  "translate", "transform", "repeat", "repeat polar", "mirror",
                                            "round",  "onion", "union"};
    for (const CatalogShape& entry : ShapeCatalog()) {
        if (std::find(exact.begin(), exact.end(), entry.name) == exact.end()) continue;
        int disagreements = 0;
        for (float3 p : SamplePoints(entry, 400)) {
            if (std::fabs(Length(entry.shape.Gradient(p).gradient) - 1.0f) > 0.02f) ++disagreements;
        }
        INFO(entry.name);
        CHECK(disagreements <= 400 / 50);
    }
}
