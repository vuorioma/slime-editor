#include "Hall.h"
#include "shapes/Shapes.h"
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

TEST_CASE("placing the same shape again reuses its entry") {
    Scene scene;
    Shape box = Sdf::Box(1, 1, 1);
    Shape copy = box;
    Object a("A", box, {0});
    Object b("B", copy, {0});
    Object c("C", Sdf::Box(1, 1, 1), {0});  // equal, but built separately: an entry of its own
    scene.Add(a);
    scene.Add(b);
    scene.Add(c);
    CHECK(scene.shapes.size() == 2);
    CHECK(scene.objects[0].shape->index == scene.objects[1].shape->index);
    CHECK(scene.objects[2].shape->index == 1);
}

TEST_CASE("an object's world bounds follow its transform") {
    Scene scene;
    Object box("Box", Sdf::Box(2, 1, 1), {0});
    scene.Add(box.At({0, 5, 0}, 90));
    Aabb bounds = scene.WorldBounds(scene.objects[0], scene.WorldTransforms()[0]);
    CheckNear(bounds.min, {-0.5f, 4.5f, -1});
    CheckNear(bounds.max, {0.5f, 5.5f, 1});
}

TEST_CASE("validation finds missing materials and bad parents") {
    Scene scene;
    scene.AddMaterial({});
    Shape shape = Sdf::Union({Sdf::Box(1, 1, 1), Sdf::Sphere(1).Slot(1)});
    Object tooFewMaterials("Short", shape, {0});
    Object missingMaterial("Missing", shape, {0, 5});
    scene.Add(tooFewMaterials);
    scene.Add(missingMaterial);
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
            ++uses[object.shape->index];
        }
        if (object.light) (object.light->type == LightComponent::Type::Point ? pointLights : suns)++;
        if (object.camera) ++cameras;
    }
    CHECK(shapes == 45);
    CHECK(pointLights == 6);
    CHECK(suns == 0);  // the sun comes from the sky image
    CHECK(!hall.environment.sky.empty());
    CHECK(cameras == 1);
    // Placement is in the Object, so repeated furniture shares one shape: eight chairs, one chair.
    CHECK(hall.shapes.size() < 30);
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

TEST_CASE("library shapes stand where their comments say") {
    CHECK(Shapes::Table().Distance({0, 0.78f, 0}) == doctest::Approx(0).epsilon(1e-5));
    CHECK(Shapes::Chair().Distance({0, 0.49f, 0}) == doctest::Approx(0).epsilon(1e-5));
    Shape post = Shapes::LampPost();
    CHECK(post.Sample({0, Shapes::kLampPostBulbHeight, 0}).materials.WeightOf(1) == doctest::Approx(1));
    Shape lamp = Shapes::HangingLamp(0.75f);
    CHECK(lamp.Distance({}) == doctest::Approx(-Shapes::kHangingLampBulbRadius));
    // The doorway is open: the middle of it is outside the wall (a subtraction's distance is a lower bound there).
    Shape wall = Shapes::WallWithDoorway(24, 3.25f, 0.3f, 3, 2.5f);
    CHECK(wall.Distance({0, 1, 0}) > 0.0f);
    CHECK(wall.Distance({0, 1, 5}) < 0.0f);
}
