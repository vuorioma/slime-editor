#include "ShaderCompiler.h"
#include "ShapeCatalog.h"
#include "Hall.h"
#include "core/SdfCodegen.h"

#include <doctest/doctest.h>

namespace {

SdfSlang Generate(const Shape& shape) { return GenerateSdfSlang(shape); }

// A compute shader that calls both functions of the scene module, so every shape is specialized for
// both value types and compiled down to DXIL.
const char* kSceneTestShader = R"(
import scene;
import sdf.core;

RWStructuredBuffer<float4> g_output : register(u0);

[shader("compute")]
[numthreads(64, 1, 1)]
void csMain(uint3 id : SV_DispatchThreadID) {
    float3 p = float3(id) * 0.01;
    MaterialSet m;
    SurfaceUv uv;
    float3 motion;
    // Posed, so the bone parts read their matrices.
    Pose pose = Pose.rest();
    pose.buffer = id.z;
    float d = mapMaterial(id.y, p, pose, m, uv, motion);
    g_output[id.x] = float4(mapDist(id.y, p, pose) + mapGradient(id.y, p, pose).g.x, d + motion.x, float(m.ids.x), m.weights.x);
}
)";

void CheckCompiles(const std::vector<Shape>& shapes, const std::vector<LiveLayout>& live = {}) {
    ShaderCompiler compiler;
    compiler.Init(ENGINE_SHADER_DIR);
    compiler.AddSourceModule("scene", GenerateSceneModule(shapes, live));
    compiler.AddSourceModule("scene_test", kSceneTestShader);
    std::vector<uint8_t> dxil;
    CHECK_NOTHROW(dxil = compiler.Compile("scene_test", "csMain"));
    CHECK(dxil.size() > 0);
}

}  // namespace

TEST_CASE("live numbers read the Object's parameters, and the rest stay written in") {
    ShapeFile file = ShapeFile::Parse("(smooth-union $blend (box $w 1 1 0.1) (move 0 $lift 0 (sphere 0.4)))");
    ShapeParams values = {{"blend", 0.2f}, {"w", 2.0f}, {"lift", 0.6f}};
    Shape shape = file.Build(values);
    LiveLayout live = AnalyzeParams(file, values);
    SdfSlang slang = GenerateSdfSlang(shape, {}, &live);
    CHECK(slang.value.find("(0.0 + 0.5 * sdfParam(1))") != std::string::npos);  // the box's half width
    CHECK(slang.value.find("(0.0 + 1.0 * sdfParam(2))") != std::string::npos);  // the lift
    CHECK(slang.value.find("{ 0.4, 0 }") != std::string::npos);                 // the sphere, written in

    std::string module = GenerateSceneModule({shape}, {live});
    CHECK(module.find("Shape0 makeShape0()") != std::string::npos);
    CHECK(module.find("case 0: bindPose(pose); return makeShape0().eval<float>(p);") != std::string::npos);
    CheckCompiles({shape, Sdf::Sphere(1)}, {live});
}

TEST_CASE("a moved sphere becomes a Translate of a Sphere") {
    SdfSlang slang = Generate(Sdf::Sphere(1).Move(0, 1.5f, 0));
    CHECK(slang.type == "Translate<Sphere>");
    CHECK(slang.value == "{ float3(0.0, 1.5, 0.0), { 1.0, 0 } }");
}

TEST_CASE("rotations and scales become a Transform with the inverse rotation's rows") {
    SdfSlang slang = Generate(Sdf::Box(2, 2, 2).RotateY(90).Scale(2));
    CHECK(slang.type == "Transform<Box>");
    CHECK(slang.value.find("float3x3(") != std::string::npos);
    CHECK(slang.value.find(", 2.0, { float3(1.0, 1.0, 1.0), 0.0, 0 } }") != std::string::npos);
}

TEST_CASE("slots are set on the primitives below them") {
    SdfSlang slang = Generate(Sdf::Box(2, 2, 2).Union(Sdf::Sphere(0.5f).Slot(3)));
    CHECK(slang.type == "Union<Box, Sphere>");
    CHECK(slang.value == "{ { float3(1.0, 1.0, 1.0), 0.0, 0 }, { 0.5, 3 } }");
}

TEST_CASE("smooth and hard operations are different node types") {
    Shape a = Sdf::Sphere(1), b = Sdf::Sphere(1).Move(1, 0, 0);
    CHECK(Generate(a.SmoothUnion(b, 0.25f)).type == "SmoothUnion<Sphere, Translate<Sphere>>");
    CHECK(Generate(a.SmoothUnion(b, 0.25f)).value.starts_with("{ 0.25, "));
    CHECK(Generate(a.Subtract(b)).type == "Subtract<Sphere, Translate<Sphere>>");
    CHECK(Generate(a.Intersect(b, 0.1f)).type == "SmoothIntersect<Sphere, Translate<Sphere>>");
}

TEST_CASE("profiles become 2D leaves under Extrude and Revolve") {
    SdfSlang extruded = Generate(Sdf::Extrude(Sdf2D::Circle(0.5f), 2));
    CHECK(extruded.type == "Extrude<Circle>");
    CHECK(extruded.value == "{ 1.0, { 0.5, 0 } }");

    SdfSlang revolved = Generate(Sdf::Revolve(Sdf2D::Rectangle({1, 2}, 0.1f).Move(0.5f, 0)));
    CHECK(revolved.type == "Revolve<Translate<Rectangle>>");
    CHECK(revolved.value == "{ 0.0, { float3(0.5, 0.0, 0.0), { float2(0.5, 1.0), 0.1, 0 } } }");
}

TEST_CASE("unions of many parts get a bounding hierarchy") {
    std::vector<Shape> parts;
    for (int i = 0; i < 8; ++i) parts.push_back(Sdf::Sphere(0.1f).Move((float)i, 0, 0));
    SdfSlang slang = Generate(Sdf::Union(parts));
    CHECK(slang.type.starts_with("CulledUnion<CulledUnion<"));
    // Few parts stay a plain union.
    CHECK(Generate(Sdf::Union({parts[0], parts[1], parts[2]})).type.starts_with("Union<"));
}

TEST_CASE("a bone part becomes a BoneTransform with its bone index") {
    SdfSlang slang = Generate(Sdf::BoneTransform(7, Sdf::Sphere(1)));
    CHECK(slang.type == "BoneTransform<Sphere>");
    CHECK(slang.value == "{ 7u, { 1.0, 0 } }");
}

TEST_CASE("unions of bone parts get no bounding hierarchy: its boxes would not follow the pose") {
    std::vector<Shape> parts;
    for (int i = 0; i < 8; ++i) parts.push_back(Sdf::BoneTransform(i, Sdf::Sphere(0.1f).Move((float)i, 0, 0)));
    CHECK(Generate(Sdf::Union(parts)).type.starts_with("Union<Union<"));
}

TEST_CASE("the scene module switches over its shapes") {
    std::vector<Shape> shapes = {Sdf::Sphere(1), Sdf::Box(1, 1, 1), Sdf::BoneTransform(2, Sdf::Sphere(1))};
    std::string source = GenerateSceneModule(shapes);
    CHECK(source.find("typealias Shape1 = Box;") != std::string::npos);
    CHECK(source.find("case 1: return kShape1.eval<float>(p);") != std::string::npos);
    CHECK(source.find("case 0: s = kShape0.eval<SdfSample>(p); break;") != std::string::npos);
    // The operations' types are declared one by one, so none is written out inside the next.
    std::string chain = GenerateSceneModule({Sdf::SmoothUnion(0.1f, {Sdf::Sphere(1), Sdf::Box(1, 1, 1), Sdf::Sphere(2)})});
    CHECK(chain.find("typealias Shape0_0 = SmoothUnion<Sphere, Box>;\n"
                     "typealias Shape0_1 = SmoothUnion<Shape0_0, Sphere>;\n"
                     "typealias Shape0 = Shape0_1;") != std::string::npos);
    // Only a shape with bone parts binds the Object's pose.
    CHECK(source.find("case 2: bindPose(pose); return kShape2.eval<float>(p);") != std::string::npos);
    CHECK(source.find("case 2: bindPose(pose); s = kShape2.eval<SdfSample>(p); break;") != std::string::npos);
    CHECK(source.find("case 2: bindPose(pose); return kShape2.eval<SdfGrad>(p);") != std::string::npos);
}

TEST_CASE("every node kind compiles through Slang to DXIL") {
    std::vector<Shape> shapes;
    for (const CatalogShape& entry : ShapeCatalog()) shapes.push_back(entry.shape);
    CheckCompiles(shapes);
}

TEST_CASE("the hall's scene module compiles through Slang to DXIL") { CheckCompiles(BuildHall().shapes); }

TEST_CASE("the acceleration, bake and march passes compile through Slang to DXIL") {
    ShaderCompiler compiler;
    compiler.Init(ENGINE_SHADER_DIR);
    compiler.AddSourceModule("scene", GenerateSceneModule(BuildHall().shapes));
    for (std::string entry : {"csMortonCodes", "csSortStep", "csHierarchy", "csRefit"}) {
        CAPTURE(entry);
        CHECK(compiler.Compile("accel/bvh", entry.c_str()).size() > 0);
    }
    CHECK(compiler.Compile("accel/tiles", "csMain").size() > 0);
    CHECK(compiler.Compile("march/march", "csMain").size() > 0);
    CHECK(compiler.Compile("march/march", "csTileDepth").size() > 0);
    CHECK(compiler.Compile("march/march", "csBakeSunVisibility").size() > 0);
}
