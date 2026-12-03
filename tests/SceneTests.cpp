#include "Hall.h"
#include "core/Primitives.h"
#include "objects/Objects.h"
#include "core/MaterialBuilders.h"
#include "core/Scene.h"

#include <doctest/doctest.h>

#include <map>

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

TEST_CASE("the hall builds and is consistent") {
    Scene hall = BuildHall();
    CHECK(hall.Validate().empty());

    std::map<uint32_t, int> uses;
    int shapes = 0, pointLights = 0, suns = 0, cameras = 0;
    for (const Object& object : hall.objects) {
        if (object.shape) {
            ++shapes;
            ++uses[object.shapeIndex];
        }
    }
    for (const Light& light : hall.lights) (light.type == Light::Type::Point ? pointLights : suns)++;
    cameras = (int)hall.cameras.size();
    CHECK(shapes == 45);
    CHECK(pointLights == 6);
    CHECK(suns == 0);  // the sun comes from the sky image
    CHECK(!hall.environment.sky.empty());
    CHECK(cameras == 1);
    // A shape is its file, whatever values the Objects give it: the hall's boxes are all one shape. Its defconsts are
    // another matter: the second bookshelf's seed makes a variant of its own.
    CHECK(hall.shapes.size() == 13);
    CHECK(std::any_of(uses.begin(), uses.end(), [](auto& use) { return use.second == 8; }));
}

TEST_CASE("a PBR material names its base color, ORM and normal maps") {
    Material m = Pbr("Brick", "Brick", 1.4f);
    CHECK(m.baseColorTexture == "Brick_Albedo");
    CHECK(m.ormTexture == "Brick_ORM");
    CHECK(m.normalTexture == "Brick_Normal");
    CHECK(m.metallic == doctest::Approx(1.0f));
    CHECK(m.roughness == doctest::Approx(1.0f));
}
