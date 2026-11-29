#include "ShaderCompiler.h"
#include "core/Rig.h"
#include "core/Scene.h"
#include "core/SceneModule.h"
#include "core/Primitives.h"
#include "objects/Objects.h"

#include <doctest/doctest.h>

#include <cstring>
#include <filesystem>
#include <fstream>
#include <string>

namespace {

Shape ContentShape(const std::string& name) { return Objects::LoadShape(name); }

// A shape with a field of every kind.
const char* kEveryField = R"(
import sdf;

public struct Thing : IShape {
    public struct Params {
        public float radius;
        public float3 size;
        public uint count;
        public int2 steps;
        public Bone hips;
    }
    public static Aabb bounds(Params prm) { return Aabb.centered(prm.hips.rest(), prm.size); }
    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        BonePoint b = bonePoint(prm.hips, p);
        return b.apply(sdfSphere<R>(b.p, prm.radius + float(prm.count) + float(prm.steps.y), 0));
    }
}
)";

// A shape in parts: two balls, the second painted with slot 1.
const char* kInParts = R"(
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

// A compiler holding files and the modules they import, as the renderer adds them.
void AddFiles(ShaderCompiler& compiler, const std::vector<Shape>& files) {
    compiler.Init(ENGINE_SHADER_DIR);
    for (const ShapeModule& module : CollectShapeModules(files, ObjectLibraryFolders())) compiler.AddSourceModule(module.name, module.source, module.path);
}

// Calls every function of the scene module, so each shape is specialized for its bounds and every evaluation and
// compiled to DXIL.
const char* kSceneTestShader = R"(
import scene;
import sdf;

RWStructuredBuffer<float4> g_output : register(u0);

[shader("compute")]
[numthreads(64, 1, 1)]
void csMain(uint3 id : SV_DispatchThreadID) {
    float3 p = float3(id) * 0.01;
    MaterialSet m;
    SurfaceUv uv;
    float3 motion;
    Pose pose = Pose.rest();
    pose.buffer = id.z;
    pose.params = id.z + 1;
    float d = mapMaterial(id.y, id.z, p, pose, m, uv, motion);
    g_output[id.x] = float4(mapDist(id.y, id.z, p, pose) + mapGradient(id.y, id.z, p, pose).x, d + motion.x, float(m.ids.x),
                            m.weights.x + mapBounds(id.y, id.z, pose).hi.x);
}
)";

}  // namespace

TEST_CASE("reflection finds a shape file's struct and the fields of its Params") {
    ShaderCompiler compiler;
    AddFiles(compiler, {ContentShape("blob"), ContentShape("table"), Shape::FromSource("thing.slang", kEveryField)});

    ShapeLayout blob = compiler.ReflectShape("blob");
    CHECK(blob.type == "Blob");
    CHECK(blob.parts == 0);
    CHECK(blob.PartCount() == 1);
    REQUIRE(blob.fields.size() == 2);
    CHECK(blob.fields[0].name == "radius");
    CHECK(blob.fields[1].name == "blend");
    CHECK(blob.fields[1].offset == 1);
    CHECK(blob.Size() == 2);
    CHECK_FALSE(blob.Rigged());

    ShapeLayout table = compiler.ReflectShape("table");
    CHECK(table.type == "Table");
    CHECK(table.Size() == 0);

    ShapeLayout thing = compiler.ReflectShape("thing");
    REQUIRE(thing.fields.size() == 5);
    CHECK(thing.fields[1].type == ParamField::Type::Float);
    CHECK(thing.fields[1].components == 3);
    CHECK(thing.fields[2].type == ParamField::Type::Uint);
    CHECK(thing.fields[2].offset == 4);
    CHECK(thing.fields[3].type == ParamField::Type::Int);
    CHECK(thing.fields[3].components == 2);
    CHECK(thing.fields[4].type == ParamField::Type::Bone);
    CHECK(thing.fields[4].offset == 7);
    CHECK(thing.Size() == 8);
    CHECK(thing.Rigged());
}

TEST_CASE("reflection finds how many parts a shape in parts has") {
    ShaderCompiler compiler;
    AddFiles(compiler, {Shape::FromSource("pair.slang", kInParts),
                        Shape::FromSource("none.slang", std::string(kInParts).replace(std::string(kInParts).find("kParts = 2"), 10, "kParts = 0"))});
    ShapeLayout pair = compiler.ReflectShape("pair");
    CHECK(pair.type == "Pair");
    CHECK(pair.parts == 2);
    CHECK(pair.PartCount() == 2);
    CHECK_THROWS_WITH_AS(compiler.ReflectShape("none"), doctest::Contains("Pair.kParts is 0"), ShaderError);
}

TEST_CASE("a file that holds no shape, or a field that cannot be set, is refused") {
    ShaderCompiler compiler;
    AddFiles(compiler, {Shape::FromSource("empty.slang", "import sdf;\nfloat helper(float x) { return x; }\n"),
                        Shape::FromSource("matrix.slang", "import sdf;\npublic struct M {\n    public struct Params { public float3x3 turn; };\n}\n")});
    CHECK_THROWS_WITH_AS(compiler.ReflectShape("empty"), doctest::Contains("no shape in the file"), ShaderError);
    CHECK_THROWS_WITH_AS(compiler.ReflectShape("matrix"), doctest::Contains("'turn' of M.Params"), ShaderError);
}

TEST_CASE("a shape file that does not compile says where") {
    ShaderCompiler compiler;
    compiler.Init(ENGINE_SHADER_DIR);
    CHECK_THROWS_WITH_AS(compiler.AddSourceModule("broken", "import sdf;\npublic struct Broken : IShape {\n    float oops(\n}\n", "shapes/broken.slang"),
                         doctest::Contains("shapes/broken.slang:4:1"), ShaderError);
}

TEST_CASE("an Object's values are packed in the order of the Params, floats as their bits") {
    ShaderCompiler compiler;
    AddFiles(compiler, {Shape::FromSource("thing.slang", kEveryField)});
    ShapeLayout layout = compiler.ReflectShape("thing");

    Skeleton skeleton;
    skeleton.joints.resize(3);
    skeleton.joints[2].name = "Hips";
    ShapeParams params = {{"radius", 0.5f}, {"size", float3{1, 2, 3}}, {"count", 7}, {"steps", float2{-2, 4}}};
    BoneBindings bones = {{"hips", "Hips"}};
    std::vector<uint32_t> packed = PackParams(layout, params, bones, &skeleton);
    CHECK(packed == std::vector<uint32_t>{0x3F000000u, 0x3F800000u, 0x40000000u, 0x40400000u, 7u, (uint32_t)-2, 4u, 2u});

    auto without = [&](const char* name) {
        ShapeParams fewer = params;
        fewer.erase(name);
        return fewer;
    };
    CHECK_THROWS_WITH_AS(PackParams(layout, without("radius"), bones, &skeleton), "no value for 'radius' of Thing.Params", ShapeError);
    ShapeParams extra = params;
    extra["height"] = 1.0f;
    CHECK_THROWS_WITH_AS(PackParams(layout, extra, bones, &skeleton), "Thing.Params has no field 'height'", ShapeError);
    ShapeParams wrong = params;
    wrong["size"] = 1.0f;
    CHECK_THROWS_WITH_AS(PackParams(layout, wrong, bones, &skeleton), "'size' of Thing.Params is a float3, but its value has 1 number", ShapeError);
    CHECK_THROWS_WITH_AS(PackParams(layout, params, {}, &skeleton), "the Bone 'hips' of Thing.Params is not bound to a joint", ShapeError);
    CHECK_THROWS_WITH_AS(PackParams(layout, params, {{"hips", "Head"}}, &skeleton), doctest::Contains("the rig has no joint 'Head'"), ShapeError);
    CHECK_THROWS_WITH_AS(PackParams(layout, params, bones, nullptr), "Thing has bones, but the Object has no rig", ShapeError);
}

TEST_CASE("a shape file's modules include the files it imports from its folder, each before what imports it") {
    std::filesystem::path folder = std::filesystem::temp_directory_path() / "engine_shape_modules_test";
    std::filesystem::create_directories(folder);
    std::ofstream(folder / "peg.slang") << "import sdf;\n[Differentiable]\npublic R peg<R : ISdfValue>(float3 p) { return sdfSphere<R>(p, 0.1, 0); }\n";
    std::ofstream(folder / "board.slang") << "import sdf;\nimport peg;\n"
                                             "public struct Board : IShape {\n"
                                             "    public struct Params {}\n"
                                             "    public static Aabb bounds(Params prm) { return Aabb(float3(-1), float3(1)); }\n"
                                             "    [Differentiable]\n    public static R eval<R : ISdfValue>(float3 p, Params prm) { return peg<R>(p); }\n"
                                             "}\n";
    Shape board = Shape::Load((folder / "board.slang").string());
    std::vector<ShapeModule> modules = CollectShapeModules({board});
    REQUIRE(modules.size() == 2);
    CHECK(modules[0].name == "peg");
    CHECK(modules[1].name == "board");

    // The import finds the module the program gave, and the scene module compiles with it.
    ShaderCompiler compiler;
    AddFiles(compiler, {board});
    compiler.AddSourceModule("scene", GenerateSceneModule({compiler.ReflectShape("board")}));
    compiler.AddSourceModule("scene_test", kSceneTestShader);
    CHECK(compiler.Compile("scene_test", "csMain").size() > 0);

    // Two files of one name cannot both be modules.
    std::filesystem::create_directories(folder / "other");
    std::ofstream(folder / "other" / "peg.slang") << "import sdf;\n";
    CHECK_THROWS_AS(CollectShapeModules({board, Shape::Load((folder / "other" / "peg.slang").string())}), ShapeError);
    std::filesystem::remove_all(folder);
}

TEST_CASE("the scene module reads each file's Params and calls its shape") {
    ShaderCompiler compiler;
    AddFiles(compiler, {ContentShape("blob"), ContentShape("table"), Shape::FromSource("thing.slang", kEveryField),
                        Shape::FromSource("pair.slang", kInParts)});
    std::vector<ShapeLayout> layouts = {compiler.ReflectShape("blob"), compiler.ReflectShape("table"), compiler.ReflectShape("thing"),
                                        compiler.ReflectShape("pair")};
    std::string source = GenerateSceneModule(layouts);
    // A shape in parts is called with the part.
    CHECK(source.find("case 3: bindPose(pose); return Pair.evalPart<float>(part, p, loadParams3());") != std::string::npos);
    CHECK(source.find("case 3: bindPose(pose); d = fwd_diff(Pair.evalPart<float>)(part, dp, loadParams3()).d; break;") != std::string::npos);
    CHECK(source.find("case 3: bindPose(pose); return Pair.partBounds(part, loadParams3());") != std::string::npos);
    CHECK(source.find("import blob;") != std::string::npos);
    CHECK(source.find("    prm.blend = asfloat(values[at + 1]);") != std::string::npos);
    CHECK(source.find("case 0: bindPose(pose); return Blob.eval<float>(p, loadParams0());") != std::string::npos);
    CHECK(source.find("case 1: bindPose(pose); s = Table.eval<SdfSample>(p, loadParams1()); break;") != std::string::npos);
    CHECK(source.find("case 2: bindPose(pose); d = fwd_diff(Thing.eval<float>)(dp, loadParams2()).d; break;") != std::string::npos);
    CHECK(source.find("case 0: bindPose(pose); return Blob.bounds(loadParams0());") != std::string::npos);
    CHECK(source.find("    prm.size = float3(asfloat(values[at + 1]), asfloat(values[at + 2]), asfloat(values[at + 3]));") != std::string::npos);
    CHECK(source.find("    prm.steps = int2(asint(values[at + 5]), asint(values[at + 6]));") != std::string::npos);
    CHECK(source.find("    prm.hips.index = values[at + 7];") != std::string::npos);

    compiler.AddSourceModule("scene", source);
    compiler.AddSourceModule("scene_test", kSceneTestShader);
    CHECK(compiler.Compile("scene_test", "csMain").size() > 0);
}

// A shape from its own math, through a helper of its own.
const char* kOwnMath = R"(
import sdf;

[Differentiable]
float roundedBox(float3 p, float3 halfSize, float rounding) {
    float3 q = abs(p) - (halfSize - rounding);
    return length(max(q, 0.0)) + min(max(q.x, max(q.y, q.z)), 0.0) - rounding;
}

public struct Own : IShape {
    public struct Params {
        public float radius;
    }
    public static Aabb bounds(Params prm) { return Aabb.centered(float3(0.0), float3(1.0)); }
    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        return R.opSmoothUnion(R.leaf(roundedBox(p, 0.5, 0.1), 0), R.leaf(length(p - float3(0, 0.6, 0)) - prm.radius, 1), 0.2);
    }
}
)";

TEST_CASE("a shape written with its own math compiles, and a helper that is not differentiable is an error that says where") {
    ShaderCompiler compiler;
    AddFiles(compiler, {Shape::FromSource("own.slang", kOwnMath)});
    compiler.AddSourceModule("scene", GenerateSceneModule({compiler.ReflectShape("own")}));
    compiler.AddSourceModule("scene_test", kSceneTestShader);
    CHECK(compiler.Compile("scene_test", "csMain").size() > 0);

    std::string missing = kOwnMath;
    missing.erase(missing.find("[Differentiable]\nfloat roundedBox"), strlen("[Differentiable]\n"));
    ShaderCompiler other;
    other.Init(ENGINE_SHADER_DIR);
    CHECK_THROWS_WITH_AS(other.AddSourceModule("own", missing, "shapes/own.slang"), doctest::Contains("shapes/own.slang:16"), ShaderError);
}

TEST_CASE("a shape file can import the shape of an object of the library") {
    std::string courtyard = std::string(ENGINE_ROOT_DIR) + "/examples/courtyard/shapes/";
    std::vector<ShapeModule> modules = CollectShapeModules({Shape::Load(courtyard + "fountain.slang")}, ObjectLibraryFolders());
    REQUIRE(modules.size() == 2);
    CHECK(modules[0].name == "fluted_column");
    CHECK(modules[1].name == "fountain");
    // Without the library, the import is taken for one of the engine's.
    CHECK(CollectShapeModules({Shape::Load(courtyard + "fountain.slang")}).size() == 1);
}

TEST_CASE("every shape file in the repository compiles for its bounds and every evaluation") {
    std::vector<Shape> files;
    std::vector<std::string> folders = ObjectLibraryFolders();
    for (const char* example : {"courtyard", "city", "gallery", "rig"}) folders.push_back(std::string(ENGINE_ROOT_DIR) + "/examples/" + example + "/shapes");
    for (const std::string& folder : folders)
        for (const auto& entry : std::filesystem::directory_iterator(folder))
            if (entry.path().extension() == ".slang") files.push_back(Shape::Load(entry.path().string()));
    // And the primitives built into the engine.
    for (const char* type : {"Box", "Sphere", "Capsule", "Cylinder", "Torus", "Cone", "Ellipsoid", "CappedTorus", "BoxFrame",
                             "HexPrism", "RoundCone", "Octahedron", "Pyramid"})
        files.push_back(Shape::Builtin(type));
    ShaderCompiler compiler;
    AddFiles(compiler, files);
    // The files that are only parts of others hold no shape of their own.
    std::vector<ShapeLayout> layouts;
    for (const Shape& file : files) {
        try {
            layouts.push_back(compiler.ReflectShape(file.Module(), file.Type()));
        } catch (const ShaderError&) {
        }
    }
    CHECK(layouts.size() >= 31);
    compiler.AddSourceModule("scene", GenerateSceneModule(layouts));
    compiler.AddSourceModule("scene_test", kSceneTestShader);
    CHECK(compiler.Compile("scene_test", "csMain").size() > 0);
}

TEST_CASE("Objects of one shape file share its entry, whatever their values") {
    Scene library;
    Scene scene;
    uint32_t material = scene.AddMaterial({});
    // An Object of the library with its materials in this scene.
    auto inScene = [&](Object object) {
        object.materials = {material, material};
        return scene.Add(std::move(object));
    };
    uint32_t a = inScene(Objects::Blob(library, 0.6f, 0.2f));
    uint32_t b = inScene(Objects::Blob(library, 0.3f, 0.1f));
    uint32_t table = inScene(Objects::Table(library));
    CHECK(scene.shapes.size() == 2);
    CHECK(scene.objects[a].shapeIndex == scene.objects[b].shapeIndex);
    CHECK(scene.objects[table].shapeIndex == 1);
    CHECK(scene.objects[b].params.at("radius") == ParamValue(0.3f));
    CHECK(scene.Validate().empty());
    CHECK(scene.ShapeModules().size() == 2);
    // The primitives built into the engine are one entry each, and need no module of their own.
    uint32_t box = scene.Add(Object("Box", Primitives::Box(1, 1, 1), {material}));
    scene.Add(Object("Other box", Primitives::Box(2, 1, 1), {material}));
    scene.Add(Object("Sphere", Primitives::Sphere(1), {material}));
    CHECK(scene.shapes.size() == 4);
    CHECK(scene.shapes[scene.objects[box].shapeIndex].Module() == "sdf.primitives");
    CHECK(scene.ShapeModules().size() == 2);
}

TEST_CASE("a rebuild compiles other source modules and leaves the compiler as it was, or says why it cannot") {
    ShaderCompiler compiler;
    AddFiles(compiler, {ContentShape("blob")});
    compiler.AddSourceModule("scene", GenerateSceneModule({compiler.ReflectShape("blob")}));

    auto rebuild = [&](const std::string& tableSource) {
        ShaderCompiler::Modules files = {{"table", tableSource, "table.slang"}};
        auto generate = [](slang::ISession* session) {
            return ShaderCompiler::Modules{{"scene", GenerateSceneModule({ShaderCompiler::ReflectShape(session, "table")}), {}}};
        };
        return compiler.StartRebuild(files, generate, {{"march/march", "csTileDepth"}}).get();
    };
    ShaderCompiler::Rebuilt rebuilt = rebuild(ContentShape("table").Source());
    CHECK(rebuilt.error.empty());
    REQUIRE(rebuilt.codes.size() == 1);
    CHECK(rebuilt.codes[0].size() > 0);
    CHECK(compiler.ReflectShape("blob").type == "Blob");  // still the compiler's

    ShaderCompiler::Rebuilt broken = rebuild("import sdf;\npublic struct Table : IShape {\n    oops\n}\n");
    CAPTURE(broken.error);
    CHECK(broken.error.find("table.slang:4:1") != std::string::npos);
    CHECK(broken.codes.empty());

    compiler.Adopt(std::move(rebuilt));
    CHECK(compiler.ReflectShape("table").type == "Table");
}
