#include "core/Math.h"

#include <doctest/doctest.h>

namespace {

void CheckNear(float3 a, float3 b, float epsilon = 1e-5f) {
    CHECK(a.x == doctest::Approx(b.x).epsilon(epsilon));
    CHECK(a.y == doctest::Approx(b.y).epsilon(epsilon));
    CHECK(a.z == doctest::Approx(b.z).epsilon(epsilon));
}

void CheckIdentity(const float4x4& m) {
    for (int i = 0; i < 4; ++i)
        for (int j = 0; j < 4; ++j) CHECK(m.m[i][j] == doctest::Approx(i == j ? 1.0f : 0.0f).epsilon(1e-5));
}

}  // namespace

TEST_CASE("cross product follows the right-hand rule") {
    CheckNear(Cross({1, 0, 0}, {0, 1, 0}), {0, 0, 1});
}

TEST_CASE("quaternion rotation matches its matrix") {
    quat q = AxisAngle({1, 2, 3}, 0.7f);
    float3 v = {0.3f, -1.2f, 2.5f};
    CheckNear(Rotate(q, v), TransformPoint(RotationMatrix(q), v));
}

TEST_CASE("rotating +X by 90 degrees around +Y gives -Z") {
    CheckNear(Rotate(AxisAngle({0, 1, 0}, Radians(90)), {1, 0, 0}), {0, 0, -1});
}

TEST_CASE("composed quaternions apply right to left") {
    quat a = AxisAngle({0, 1, 0}, 0.4f), b = AxisAngle({1, 0, 0}, 1.1f);
    float3 v = {0.5f, 0.25f, -1};
    CheckNear(Rotate(a * b, v), Rotate(a, Rotate(b, v)));
}

TEST_CASE("inverse of a transform undoes it") {
    float4x4 m = Translation({1, -2, 3}) * RotationMatrix(AxisAngle({1, 1, 0}, 0.9f));
    CheckIdentity(Inverse(m) * m);
    CheckIdentity(m * Inverse(m));
}

TEST_CASE("inverse of a singular matrix is zero") {
    float4x4 zero;
    float4x4 inverse = Inverse(zero);
    for (int i = 0; i < 4; ++i)
        for (int j = 0; j < 4; ++j) CHECK(inverse.m[i][j] == 0.0f);
}

TEST_CASE("reverse-Z projection maps near to 1 and far towards 0") {
    float4x4 p = PerspectiveReverseZ(Radians(60), 16.0f / 9.0f, 0.1f);
    CHECK(TransformPoint(p, {0, 0, -0.1f}).z == doctest::Approx(1.0f));
    CHECK(TransformPoint(p, {0, 0, -1000.0f}).z == doctest::Approx(0.0001f).epsilon(1e-3));
    CHECK(TransformPoint(p, {0, 0, -10.0f}).z > TransformPoint(p, {0, 0, -20.0f}).z);
}

TEST_CASE("projection puts the edge of the vertical field of view at y = 1") {
    float fov = Radians(60);
    float4x4 p = PerspectiveReverseZ(fov, 2.0f, 0.1f);
    float z = -5.0f;
    float edge = std::tan(fov * 0.5f) * -z;
    CHECK(TransformPoint(p, {0, edge, z}).y == doctest::Approx(1.0f));
    CHECK(TransformPoint(p, {edge * 2.0f, 0, z}).x == doctest::Approx(1.0f));
}
