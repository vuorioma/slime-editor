#include "core/Primitives.h"
#include "objects/Objects.h"
#include "core/MaterialBuilders.h"
#include "core/Scene.h"

#include <doctest/doctest.h>


namespace {

void CheckNear(float3 a, float3 b) {
    CHECK(a.x == doctest::Approx(b.x));
    CHECK(a.y == doctest::Approx(b.y));
    CHECK(a.z == doctest::Approx(b.z));
}

}  // namespace

TEST_CASE("world transforms apply the parent after the child") {
    Scene scene;
    Object parent;
    parent.local = {{1, 0, 0}, AxisAngle({0, 1, 0}, Radians(90)), 2.0f};
    scene.Add(parent);
    Object child;
    child.parent = 0;
    child.local = {{1, 0, 0}, {}, 0.5f};
    scene.Add(child);
    Object grandchild;
    grandchild.parent = 1;
    grandchild.local.position = {0, 0, 1};
    scene.Add(grandchild);

    std::vector<Transform> world = scene.WorldTransforms();
    CheckNear(world[1].position, {1, 0, -2});
    CHECK(world[1].scale == doctest::Approx(1));
    // The grandchild's +Z offset is turned by the parent's 90 degrees about Y into +X.
    CheckNear(world[2].position, {2, 0, -2});
    CheckNear(world[2].Apply({0, 0, 0}), world[2].position);
}

TEST_CASE("validation finds missing materials and bad parents") {
    Scene scene;
    scene.AddMaterial({});
    scene.Add(Object("None", Primitives::Box(1, 1, 1)));
    scene.Add(Object("Missing", Primitives::Box(1, 1, 1), {0, 5}));
    Object orphan;
    orphan.parent = 7;
    scene.Add(orphan);
    CHECK(scene.Validate().size() == 3);
}

TEST_CASE("Pbr takes a .slime material's values, with its defaults") {
    Material m = Pbr("Brick", {.colorTexture = "Brick_Albedo", .roughness = 0.8f, .scale = 1.4f});
    CHECK(m.baseColorTexture == "Brick_Albedo");
    CHECK(m.baseColor.x == 1.0f);
    CHECK(m.roughness == 0.8f);
    CHECK(m.metallic == 0.0f);
    CHECK(m.textureScale == 1.4f);
    CHECK(m.alpha == 1.0f);
    Material plain = Plain("Steel", {0.6f, 0.6f, 0.62f}, 0.3f, 1.0f);
    CHECK(plain.baseColorTexture.empty());
    CHECK(plain.metallic == 1.0f);
    CHECK(plain.roughness == 0.3f);
}
