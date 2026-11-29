// What the shapes are, asked of the GPU (GpuShapes.h): distances, slots, gradients and bounds.

#include "GpuShapes.h"
#include "core/Primitives.h"
#include "objects/Objects.h"

#include <doctest/doctest.h>

#include <cmath>
#include <string>

namespace {

// An Object of a shape file of an example, with values for its Params.
Object ExampleShape(const std::string& example, const std::string& name, ShapeParams params = {}) {
    return Object(name, Shape::Load(std::string(ENGINE_ROOT_DIR) + "/examples/" + example + "/shapes/" + name + ".slang"), std::move(params), {0});
}

// An Object of a primitive.
Object Primitive(ShapeWithParams shape) { return Object("Primitive", std::move(shape), {0}); }

bool Near(float3 a, float3 b, float tolerance) { return Length(a - b) <= tolerance; }

// n points per axis across box.
std::vector<float3> Grid(const Aabb& box, int n) {
    std::vector<float3> points;
    for (int k = 0; k < n; ++k)
        for (int j = 0; j < n; ++j)
            for (int i = 0; i < n; ++i) {
                float3 t = {(i + 0.5f) / n, (j + 0.5f) / n, (k + 0.5f) / n};
                points.push_back(box.min + (box.max - box.min) * t);
            }
    return points;
}

// The points of a grid a quarter larger than each part's box that are inside the part but outside its box: none,
// when every box holds its surface.
size_t PointsOutsideBounds(GpuShapes& gpu, uint32_t index, Pose pose = {}) {
    size_t outside = 0;
    for (uint32_t part = 0; part < gpu.PartCount(index); ++part) {
        Aabb bounds = gpu.PartBounds(index, part, pose);
        std::vector<float3> points = Grid(bounds.Expand(bounds.HalfSize() * 0.25f + float3{0.05f, 0.05f, 0.05f}), 28);
        std::vector<ShapeValue> values = gpu.EvalPart(index, part, points, pose);
        for (size_t i = 0; i < points.size(); ++i)
            if (values[i].distance < 0 && !bounds.Contains(points[i], 1e-3f)) ++outside;
    }
    return outside;
}

const RigAsset& Armature() {
    static const RigAsset asset = LoadRigGltf(ENGINE_ROOT_DIR "/examples/rig/Armature.glb");
    return asset;
}

// A box 0.4 long that starts at the rest position of bone 1 and runs along +X, following the bone.
const char* kBoneBox = R"(
import sdf;

public struct BoneBox : IShape {
    public struct Params {
        public Bone bone;
    }
    public static Aabb bounds(Params prm) {
        float3 a = prm.bone.apply(prm.bone.rest()), b = prm.bone.apply(prm.bone.rest() + float3(0.4, 0, 0));
        return Aabb.around(a, b, 0.15);
    }
    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        BonePoint b = bonePoint(prm.bone, p);
        return b.apply(sdfBox<R>(b.p - prm.bone.rest() - float3(0.2, 0, 0), float3(0.2, 0.1, 0.1), 0, 0));
    }
}
)";

// The blob of the object library (content/objects/blob), from the file's own math: a rounded box and a ball, melted.
const char* kOwnBlob = R"(
import sdf;

[Differentiable]
float roundedBox(float3 p, float3 halfSize, float rounding) {
    float3 q = abs(p) - (halfSize - rounding);
    return length(max(q, 0.0)) + min(max(q.x, max(q.y, q.z)), 0.0) - rounding;
}

public struct OwnBlob : IShape {
    public struct Params {
        public float radius;
        public float blend;
    }
    public static Aabb bounds(Params prm) { return Aabb(float3(-1, 0, -1), float3(1, 2, 1)); }
    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 q = p - float3(0, 0.5, 0);
        R box = R.leaf(roundedBox(q, 0.5, 0.1), 0);
        R ball = R.leaf(length(q - float3(0, 0.6, 0)) - prm.radius, 1);
        return R.opSmoothUnion(box, ball, prm.blend);
    }
}
)";

}  // namespace

TEST_CASE("library shapes stand where their comments say") {
    Scene library;
    GpuShapes gpu({Objects::DiningTable(library), Objects::Chair(library), Objects::LampPost(library), Objects::HangingLamp(library, 0.75f), Objects::WallWithDoorway(library, 24, 3.25f, 0.3f, 3, 2.5f),
                   Primitive(Primitives::Box({2, 1, 4}, 0.1f)), Objects::Table(library)});
    CHECK(gpu.Eval(0, {0, 0.78f, 0}).distance == doctest::Approx(0).epsilon(1e-5));
    CHECK(gpu.Eval(1, {0, 0.49f, 0}).distance == doctest::Approx(0).epsilon(1e-5));
    ShapeValue bulb = gpu.Eval(2, {0, Objects::kLampPostBulbHeight, 0});
    CHECK(bulb.slot == 1);
    CHECK(bulb.slotWeight == doctest::Approx(1));
    CHECK(gpu.Eval(3, float3{}).distance == doctest::Approx(-Objects::kHangingLampBulbRadius));
    // The doorway is open: the middle of it is outside the wall (a subtraction's distance is a lower bound there).
    CHECK(gpu.Eval(4, {0, 1, 0}).distance > 0.0f);
    CHECK(gpu.Eval(4, {0, 1, 5}).distance < 0.0f);
    // A box's sizes are full sizes, and its distance and gradient are exact outside a face.
    ShapeValue beside = gpu.Eval(5, {1.5f, 0, 0});
    CHECK(beside.distance == doctest::Approx(0.5f));
    CHECK(Near(beside.gradient, {1, 0, 0}, 1e-5f));
    CHECK(beside.hasUv);
    // Just outside a face, nearer than the core module's length keeps its derivative exact for, the gradient is
    // still the face's normal, and inside too.
    CHECK(Near(gpu.Eval(5, {1.00002f, 0.1f, 0.2f}).gradient, {1, 0, 0}, 1e-4f));
    CHECK(Near(gpu.Eval(5, {0.99998f, 0.1f, 0.2f}).gradient, {1, 0, 0}, 1e-4f));
    // The small table's legs are its second slot.
    CHECK(gpu.Eval(6, {0.52f, 0.2f, 0.27f}).slot == 1);
    CHECK(gpu.Eval(6, {0, 0.73f, 0}).slot == 0);
}

TEST_CASE("a shape follows the values of its Params, and Objects of one file keep their own") {
    Scene library;
    GpuShapes gpu({Objects::Blob(library, 0.6f, 0.2f), Objects::Blob(library, 0.3f, 0.2f)});
    // Above the ball, whose center is 1.1 m up.
    CHECK(gpu.Eval(0, {0, 2.1f, 0}).distance == doctest::Approx(0.4f));
    CHECK(gpu.Eval(1, {0, 2.1f, 0}).distance == doctest::Approx(0.7f));
    CHECK(gpu.Bounds(0).max.y > gpu.Bounds(1).max.y);
    gpu.SetParams(1, {{"radius", 0.5f}, {"blend", 0.2f}});
    CHECK(gpu.Eval(1, {0, 2.1f, 0}).distance == doctest::Approx(0.5f));
    CHECK(gpu.Eval(0, {0, 2.1f, 0}).distance == doctest::Approx(0.4f));
}

TEST_CASE("every shape's bounds hold its surface") {
    Scene library;
    std::vector<std::pair<std::string, Object>> shapes = {
        {"box", Primitive(Primitives::Box({1, 2, 3}, 0.1f))},
        {"sphere", Primitive(Primitives::Sphere(0.4f))},
        {"capsule", Primitive(Primitives::Capsule(0.25f, 0.9f))},
        {"cylinder", Primitive(Primitives::Cylinder(0.35f, 0.8f, 0.02f))},
        {"torus", Primitive(Primitives::Torus(0.35f, 0.12f))},
        {"cone", Primitive(Primitives::Cone(0.8f, 0.4f, 0.1f))},
        {"ellipsoid", Primitive(Primitives::Ellipsoid({0.45f, 0.3f, 0.35f}))},
        {"blob", Objects::Blob(library, 0.75f, 0.3f)},
        {"table", Objects::Table(library)},
        {"dining table", Objects::DiningTable(library)},
        {"chair", Objects::Chair(library)},
        {"bookshelf", Objects::Bookshelf(library, 1)},
        {"fluted column", Objects::FlutedColumn(library, 0.3f, 3)},
        {"wall with doorway", Objects::WallWithDoorway(library, 24, 3.25f, 0.3f, 3, 2.5f, true)},
        {"crate", Objects::Crate(library)},
        {"barrel", Objects::Barrel(library)},
        {"hanging lamp", Objects::HangingLamp(library, 0.75f)},
        {"lamp post", Objects::LampPost(library)},
        {"wall light", Objects::WallLight(library)},
        {"urn", Objects::Urn(library)},
        {"knight", Objects::Knight(library)},
        {"yellow sports car", Objects::YellowSportsCar(library)},
        {"lawn", ExampleShape("courtyard", "lawn", {{"origin", float3{9.75f, 0, 9.75f}}, {"side", 1.0f}})},
        {"small tree", ExampleShape("courtyard", "tree", {{"kind", 0}})},
        {"big tree", ExampleShape("courtyard", "tree", {{"kind", 1}})},
        {"fountain", ExampleShape("courtyard", "fountain")},
        {"water", ExampleShape("courtyard", "water", {{"radius", 2.9f}, {"thickness", 0.04f}, {"height", 0.55f}, {"ripple", 0.012f}, {"frequency", 9.0f}})},
        {"wing", ExampleShape("courtyard", "wing", {{"gallery", 0}})},
        {"wing with gallery", ExampleShape("courtyard", "wing", {{"gallery", 1}})},
        {"gatehouse", ExampleShape("courtyard", "gatehouse")},
        {"tower", ExampleShape("courtyard", "tower")},
        {"building", ExampleShape("city", "building", {{"side", 16.0f}, {"height", 40.0f}, {"curtainWall", 0}})},
        {"curtain wall", ExampleShape("city", "building", {{"side", 16.0f}, {"height", 90.0f}, {"curtainWall", 1}})},
    };
    for (uint32_t part = 0; part < 6; ++part)
        shapes.emplace_back("hedge " + std::to_string(part), ExampleShape("courtyard", "hedge", {{"origin", float3{}}, {"side", -1.0f}, {"part", part}}));
    for (uint32_t station = 0; station < 34; ++station)
        shapes.emplace_back("station " + std::to_string(station), ExampleShape("gallery", "stations", {{"station", station}}));

    std::vector<Object> objects;
    for (const auto& [name, object] : shapes) objects.push_back(object);
    GpuShapes gpu(objects);
    for (uint32_t i = 0; i < shapes.size(); ++i) {
        CAPTURE(shapes[i].first);
        CHECK(PointsOutsideBounds(gpu, i) == 0);
    }
}

TEST_CASE("a shape in parts is the nearest of its parts, each in its own box") {
    const char* pair = R"(
import sdf;

public struct Pair : IShapeParts {
    public struct Params {
        public float radius;
    }
    public static const uint kParts = 2;
    public static Aabb partBounds(uint part, Params prm) { return Aabb.centered(float3(part == 0 ? -1.0 : 1.0, 0, 0), float3(prm.radius)); }
    [Differentiable]
    public static R evalPart<R : ISdfValue>(uint part, float3 p, Params prm) {
        return sdfSphere<R>(p - float3(part == 0 ? -1.0 : 1.0, 0, 0), prm.radius, part);
    }
}
)";
    GpuShapes gpu({Object("Pair", Shape::FromSource("pair.slang", pair), {{"radius", 0.5f}}, {0, 1})});
    REQUIRE(gpu.PartCount(0) == 2);
    // Each part alone, then the shape, whose value is its nearer part's: its distance, slot and gradient.
    CHECK(gpu.EvalPart(0, 1, {float3{-1, 0, 0}})[0].distance == doctest::Approx(1.5f));
    ShapeValue right = gpu.Eval(0, float3{1, 0.8f, 0});
    CHECK(right.distance == doctest::Approx(0.3f));
    CHECK(right.slot == 1);
    CHECK(Near(right.gradient, {0, 1, 0}, 1e-4f));
    CHECK(gpu.Eval(0, float3{-1.6f, 0, 0}).slot == 0);
    CHECK(Near(gpu.PartBounds(0, 1).min, {0.5f, -0.5f, -0.5f}, 1e-5f));
    CHECK(Near(gpu.Bounds(0).min, {-1.5f, -0.5f, -0.5f}, 1e-5f));
    CHECK(Near(gpu.Bounds(0).max, {1.5f, 0.5f, 0.5f}, 1e-5f));
}

TEST_CASE("the library's gradients are the slopes of its distances") {
    // The gallery's stations use every leaf, modifier and operation. At points around each, the gradient it gives
    // is compared with central differences of its distance. Edges and seams, where the distance has a kink, are
    // where the two may differ: nearly all points must agree.
    std::vector<Object> stations;
    for (uint32_t station = 0; station < 34; ++station) stations.push_back(ExampleShape("gallery", "stations", {{"station", station}}));
    GpuShapes gpu(stations);
    const float h = 1e-3f;
    for (uint32_t station = 0; station < 34; ++station) {
        CAPTURE(station);
        Aabb bounds = gpu.Bounds(station);
        std::vector<float3> points;
        // Off center, so the points miss the planes a symmetric shape has its kinks on.
        Aabb around = {bounds.min - float3{0.07f, 0.11f, 0.05f}, bounds.max + float3{0.13f, 0.06f, 0.09f}};
        for (float3 p : Grid(around, 9))
            for (float3 offset : {float3{}, float3{h, 0, 0}, float3{-h, 0, 0}, float3{0, h, 0}, float3{0, -h, 0}, float3{0, 0, h}, float3{0, 0, -h}}) points.push_back(p + offset);
        std::vector<ShapeValue> values = gpu.Eval(station, points);
        size_t agree = 0, total = 0;
        for (size_t i = 0; i < values.size(); i += 7) {
            float3 slope = float3{values[i + 1].distance - values[i + 2].distance, values[i + 3].distance - values[i + 4].distance,
                                  values[i + 5].distance - values[i + 6].distance} / (2 * h);
            ++total;
            if (Near(values[i].gradient, slope, 0.05f)) ++agree;
        }
        CHECK(agree >= total * 9 / 10);
    }
}

TEST_CASE("a distance from a file's own math has the gradient of the library's same shape") {
    Scene library;
    GpuShapes gpu({Objects::Blob(library, 0.6f, 0.2f), Object("Own blob", Shape::FromSource("own_blob.slang", kOwnBlob), {{"radius", 0.6f}, {"blend", 0.2f}}, {0})});
    for (float3 p : {float3{0.9f, 0.4f, 0.2f}, float3{0.3f, 1.9f, -0.2f}, float3{0.55f, 1.05f, 0.1f}}) {
        ShapeValue blob = gpu.Eval(0, p), own = gpu.Eval(1, p);
        CHECK(own.distance == doctest::Approx(blob.distance).epsilon(1e-4));
        CHECK(Near(own.gradient, blob.gradient, 1e-4f));
        CHECK(own.slot == blob.slot);
    }
}

TEST_CASE("a bone part's distance, gradient, motion and bounds follow its bone") {
    Skeleton skeleton;
    skeleton.joints.resize(2);
    skeleton.joints[1].name = "Arm";
    skeleton.joints[1].parent = 0;
    skeleton.joints[1].rest.position = {0, 0.5f, 0};  // where the part is authored
    Object part("Bone box", Shape::FromSource("bone_box.slang", kBoneBox), {0});
    part.Bind("bone", "Arm");
    GpuShapes gpu({part}, &skeleton);

    // At rest the box runs from (0, 0.5, 0) to (0.4, 0.5, 0), 0.1 thick around that line.
    std::vector<Transform> rest(2);
    CHECK(gpu.Eval(0, {0.9f, 0.5f, 0}, rest).distance == doctest::Approx(0.5f));

    // The bone turns 90 degrees about Z, which takes +X to +Y, and moves up 1: a rest point (x, y) goes to
    // (-y, x + 1), so the box now runs from (-0.5, 1, 0) to (-0.5, 1.4, 0).
    std::vector<Transform> pose(2);
    pose[1] = {{0, 1, 0}, AxisAngle({0, 0, 1}, Radians(90)), 1.0f};
    ShapeValue above = gpu.Eval(0, {-0.5f, 1.9f, 0}, pose, rest);
    CHECK(above.distance == doctest::Approx(0.5f));
    CHECK(Near(above.gradient, {0, 1, 0}, 1e-5f));
    CHECK(gpu.Eval(0, {0.1f, 1.2f, 0}, pose, rest).distance == doctest::Approx(0.5f));
    CHECK(gpu.Eval(0, {-0.5f, 1.2f, 0}, pose, rest).distance == doctest::Approx(-0.1f));
    CHECK(gpu.Eval(0, {0.9f, 0.5f, 0}, pose, rest).distance > 0.9f);  // no longer where it was at rest
    // Last frame the bone was at rest: the surface at (-0.5, 1.4) was at the rest point (0.4, 0.5).
    CHECK(Near(gpu.Eval(0, {-0.5f, 1.4f, 0}, pose, rest).motion, float3{0.4f, 0.5f, 0} - float3{-0.5f, 1.4f, 0}, 1e-5f));

    Aabb bounds = gpu.Bounds(0, pose);
    CHECK(Near(bounds.min, {-0.65f, 0.85f, -0.15f}, 1e-4f));
    CHECK(Near(bounds.max, {-0.35f, 1.55f, 0.15f}, 1e-4f));
    CHECK(PointsOutsideBounds(gpu, 0, pose) == 0);
}

TEST_CASE("the walking knight's part boxes hold their pieces in every pose of its clip") {
    const RigAsset& asset = Armature();
    Object knight = ExampleShape("courtyard", "walking_knight");
    knight.Bind("hips", "mixamorig:Hips");
    knight.Bind("spine2", "mixamorig:Spine2");
    knight.Bind("head", "mixamorig:Head");
    for (const char* side : {"Left", "Right"})
        for (const char* joint : {"Arm", "ForeArm", "Hand", "UpLeg", "Leg", "Foot"})
            knight.Bind(std::string(side[0] == 'L' ? "left" : "right") + joint, std::string("mixamorig:") + side + joint);
    GpuShapes gpu({knight}, &asset.skeleton);
    REQUIRE(gpu.PartCount(0) == 13);
    for (float time : {0.0f, 0.3f, 0.7f}) {
        CAPTURE(time);
        CHECK(PointsOutsideBounds(gpu, 0, SamplePose(asset, 0, time)) == 0);
    }
}

TEST_CASE("the mannequin's bounds hold it in every pose of its clip") {
    const RigAsset& asset = Armature();
    Object mannequin = ExampleShape("rig", "mannequin");
    const std::pair<const char*, const char*> bones[] = {
        {"hips", "Hips"}, {"spine", "Spine"}, {"spine1", "Spine1"}, {"spine2", "Spine2"}, {"neck", "Neck"}, {"head", "Head"}, {"headTop", "HeadTop_End"}};
    for (auto [field, joint] : bones) mannequin.Bind(field, std::string("mixamorig:") + joint);
    const std::pair<const char*, const char*> sideBones[] = {
        {"Shoulder", "Shoulder"}, {"Arm", "Arm"}, {"ForeArm", "ForeArm"}, {"Hand", "Hand"}, {"HandMiddle", "HandMiddle1"},
        {"UpLeg", "UpLeg"},       {"Leg", "Leg"}, {"Foot", "Foot"},       {"ToeBase", "ToeBase"}, {"ToeEnd", "Toe_End"}};
    for (auto [field, joint] : sideBones) {
        mannequin.Bind(std::string("left") + field, std::string("mixamorig:Left") + joint);
        mannequin.Bind(std::string("right") + field, std::string("mixamorig:Right") + joint);
    }
    GpuShapes gpu({mannequin}, &asset.skeleton);
    for (float time : {0.0f, 0.3f, 0.7f}) {
        CAPTURE(time);
        std::vector<Transform> pose = SamplePose(asset, 0, time);
        CHECK(PointsOutsideBounds(gpu, 0, pose) == 0);
        // It stands about 1.8 m tall on the ground.
        Aabb bounds = gpu.Bounds(0, pose);
        CHECK(bounds.max.y > 1.5f);
        CHECK(bounds.max.y < 2.1f);
    }
}
