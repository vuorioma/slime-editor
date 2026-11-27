#include "content/Hall.h"
#include "content/Shapes.h"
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
    scene.AddObject(parent);
    Object child;
    child.parent = 0;
    child.local = {{1, 0, 0}, {}, 0.5f};
    scene.AddObject(child);
    Object grandchild;
    grandchild.parent = 1;
    grandchild.local.position = {0, 0, 1};
    scene.AddObject(grandchild);

    std::vector<Transform> world = scene.WorldTransforms();
    CheckNear(world[1].position, {1, 0, -2});
    CHECK(world[1].scale == doctest::Approx(1));
    // The grandchild's +Z offset is turned by the parent's 90 degrees about Y into +X.
    CheckNear(world[2].position, {2, 0, -2});
    CheckNear(world[2].Apply({0, 0, 0}), world[2].position);
}

TEST_CASE("an object's world bounds follow its transform") {
    Scene scene;
    uint32_t tree = scene.AddTree(Sdf::Box(2, 1, 1));
    scene.AddShape("Box", tree, {{0, 5, 0}, AxisAngle({0, 1, 0}, Radians(90)), 1.0f}, {0});
    Aabb bounds = scene.WorldBounds(scene.objects[0], scene.WorldTransforms()[0]);
    CheckNear(bounds.min, {-0.5f, 4.5f, -1});
    CheckNear(bounds.max, {0.5f, 5.5f, 1});
}

TEST_CASE("validation finds missing materials and bad parents") {
    Scene scene;
    scene.AddMaterial({});
    uint32_t tree = scene.AddTree(Sdf::Union({Sdf::Box(1, 1, 1), Sdf::Sphere(1).Slot(1)}));
    scene.AddShape("Short", tree, {}, {0});
    scene.AddShape("Missing", tree, {}, {0, 5});
    Object orphan;
    orphan.parent = 7;
    scene.AddObject(orphan);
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
            ++uses[object.shape->tree];
        }
        if (object.light) (object.light->type == LightComponent::Type::Point ? pointLights : suns)++;
        if (object.camera) ++cameras;
    }
    CHECK(shapes == 45);
    CHECK(pointLights == 6);
    CHECK(suns == 0);  // the sun comes from the sky image
    CHECK(!hall.environment.sky.empty());
    CHECK(cameras == 1);
    // Placement is in the Object, so repeated furniture shares one tree: eight chairs, one chair tree.
    CHECK(hall.trees.size() < 30);
    CHECK(std::any_of(uses.begin(), uses.end(), [](auto& use) { return use.second == 8; }));
}

TEST_CASE("library shapes stand where their comments say") {
    CHECK(SdfTree::FromShape(Shapes::Table()).Distance({0, 0.78f, 0}) == doctest::Approx(0).epsilon(1e-5));
    CHECK(SdfTree::FromShape(Shapes::Chair()).Distance({0, 0.49f, 0}) == doctest::Approx(0).epsilon(1e-5));
    SdfTree post = SdfTree::FromShape(Shapes::LampPost());
    CHECK(post.Sample({0, Shapes::kLampPostBulbHeight, 0}).materials.WeightOf(1) == doctest::Approx(1));
    SdfTree lamp = SdfTree::FromShape(Shapes::HangingLamp(0.75f));
    CHECK(lamp.Distance({}) == doctest::Approx(-Shapes::kHangingLampBulbRadius));
    // The doorway is open: the middle of it is outside the wall (a subtraction's distance is a lower bound there).
    SdfTree wall = SdfTree::FromShape(Shapes::WallWithDoorway(24, 3.25f, 0.3f, 3, 2.5f));
    CHECK(wall.Distance({0, 1, 0}) > 0.0f);
    CHECK(wall.Distance({0, 1, 5}) < 0.0f);
}
