#include "core/Camera.h"

#include <doctest/doctest.h>

#include <cmath>

namespace {

void CheckNear(float3 a, float3 b) {
    CHECK(a.x == doctest::Approx(b.x));
    CHECK(a.y == doctest::Approx(b.y));
    CHECK(a.z == doctest::Approx(b.z));
}

}  // namespace

TEST_CASE("default camera looks down -Z with +Y up") {
    Camera camera;
    CheckNear(camera.Forward(), {0, 0, -1});
    CheckNear(camera.Right(), {1, 0, 0});
    CheckNear(camera.Up(), {0, 1, 0});
}

TEST_CASE("positive yaw turns left") {
    Camera camera;
    camera.yaw = Radians(90);
    CheckNear(camera.Forward(), {-1, 0, 0});
}

TEST_CASE("positive pitch looks up") {
    Camera camera;
    camera.pitch = Radians(30);
    CHECK(camera.Forward().y > 0.0f);
}

TEST_CASE("view matrix maps the camera to the origin and forward to -Z") {
    Camera camera;
    camera.position = {3, 1, -2};
    camera.yaw = 0.8f;
    camera.pitch = -0.3f;
    float4x4 view = camera.View();
    CheckNear(TransformPoint(view, camera.position), {0, 0, 0});
    CheckNear(TransformPoint(view, camera.position + camera.Forward() * 2.0f), {0, 0, -2});
    CheckNear(TransformPoint(view, camera.position + camera.Up()), {0, 1, 0});
}

// The march shader builds each ray by unprojecting the pixel at depth 1 (the near plane).
TEST_CASE("unprojecting depth 1 gives near-plane points in front of the camera") {
    Camera camera;
    camera.position = {1, 2, 3};
    camera.yaw = 0.6f;
    camera.pitch = 0.2f;
    float aspect = 16.0f / 9.0f;
    float4x4 inverseViewProjection = Inverse(camera.Projection(aspect) * camera.View());

    float3 center = TransformPoint(inverseViewProjection, {0, 0, 1});
    CheckNear(center, camera.position + camera.Forward() * camera.nearZ);

    // The top edge of the screen is half the vertical field of view above the forward axis.
    float3 top = Normalize(TransformPoint(inverseViewProjection, {0, 1, 1}) - camera.position);
    CHECK(std::acos(Dot(top, camera.Forward())) == doctest::Approx(camera.fovY * 0.5f));
    CHECK(Dot(top, camera.Up()) > 0.0f);

    float3 right = TransformPoint(inverseViewProjection, {1, 0, 1}) - camera.position;
    CHECK(Dot(right, camera.Right()) > 0.0f);
}

TEST_CASE("controller moves along the camera axes") {
    Camera camera;
    camera.yaw = Radians(90);
    FreeFlyController controller;
    controller.speed = 2.0f;

    InputState input;
    input.keyDown[ScanCode::W] = true;
    controller.Update(camera, input, 0.5f);
    CheckNear(camera.position, {-1, 0, 0});

    input = {};
    input.keyDown[ScanCode::E] = true;
    input.keyDown[ScanCode::LeftShift] = true;
    controller.Update(camera, input, 0.5f);
    CheckNear(camera.position, {-1, 4, 0});
}

TEST_CASE("diagonal movement is not faster") {
    Camera camera;
    FreeFlyController controller;
    InputState input;
    input.keyDown[ScanCode::W] = true;
    input.keyDown[ScanCode::D] = true;
    controller.Update(camera, input, 1.0f);
    CHECK(Length(camera.position) == doctest::Approx(controller.speed));
}

TEST_CASE("mouse look only applies while looking and clamps pitch") {
    Camera camera;
    FreeFlyController controller;
    InputState input;
    input.mouseDelta = {100, 0};
    controller.Update(camera, input, 0.016f);
    CHECK(camera.yaw == 0.0f);

    input.looking = true;
    input.mouseDelta = {0, -1e6f};
    controller.Update(camera, input, 0.016f);
    CHECK(camera.pitch == doctest::Approx(Radians(89)));
}

TEST_CASE("jitter follows Halton(2, 3), centered on the pixel") {
    float2 first = JitterOffset(0, 8);
    CHECK(first.x == doctest::Approx(0.0f));         // Halton(1, 2) = 1/2
    CHECK(first.y == doctest::Approx(1.0f / 3.0f - 0.5f));
    float2 second = JitterOffset(1, 8);
    CHECK(second.x == doctest::Approx(-0.25f));      // Halton(2, 2) = 1/4
    CHECK(second.y == doctest::Approx(2.0f / 3.0f - 0.5f));
    for (uint32_t i = 0; i < 8; ++i) {
        float2 j = JitterOffset(i, 8);
        CHECK(std::fabs(j.x) <= 0.5f);
        CHECK(std::fabs(j.y) <= 0.5f);
    }
    CHECK(JitterOffset(8, 8).x == first.x);  // repeats after phaseCount frames
}

TEST_CASE("a jittered projection moves the image by the jitter in pixels") {
    Camera camera;
    camera.position = {1, 2, 3};
    camera.yaw = 0.4f;
    float2 size = {1600, 900};
    float4x4 projection = camera.Projection(size.x / size.y);
    float4x4 jittered = JitterProjection(projection, {0.25f, -0.4f}, size);
    float3 world = camera.position + camera.Forward() * 5.0f + camera.Right() * 1.3f + camera.Up() * 0.7f;
    float2 a = ProjectToPixel(projection * camera.View(), world, size);
    float2 b = ProjectToPixel(jittered * camera.View(), world, size);
    CHECK(b.x - a.x == doctest::Approx(0.25f).epsilon(1e-3));
    CHECK(b.y - a.y == doctest::Approx(-0.4f).epsilon(1e-3));
    // Depth does not change.
    float4 clipA = projection * camera.View() * float4{world.x, world.y, world.z, 1};
    float4 clipB = jittered * camera.View() * float4{world.x, world.y, world.z, 1};
    CHECK(clipA.z / clipA.w == doctest::Approx(clipB.z / clipB.w));
}

TEST_CASE("motion vectors point from the current pixel to last frame's") {
    Camera camera;
    camera.position = {0, 1.5f, 0};
    float2 size = {1000, 1000};
    float4x4 projection = camera.Projection(1.0f);
    float3 world = {0, 1.5f, -10};  // straight ahead

    // Nothing moved: no motion.
    float4x4 viewProjection = projection * camera.View();
    float2 still = MotionVector(viewProjection, viewProjection, world, world, size);
    CHECK(still.x == doctest::Approx(0.0f).epsilon(1e-4));
    CHECK(still.y == doctest::Approx(0.0f).epsilon(1e-4));

    // The camera stepped right: the point is now left of center, so last frame it was to the right of where it is.
    float4x4 previous = viewProjection;
    camera.position.x += 0.5f;
    float2 moved = MotionVector(previous, projection * camera.View(), world, world, size);
    CHECK(moved.x > 0.0f);
    CHECK(moved.y == doctest::Approx(0.0f).epsilon(1e-3));
    CHECK(ProjectToPixel(previous, world, size).x == doctest::Approx(500.0f));

    // The point itself moved up since last frame: last frame it was lower on screen (larger y).
    float2 lifted = MotionVector(viewProjection, viewProjection, world - float3{0, 0.2f, 0}, world, size);
    CHECK(lifted.y > 0.0f);
}
