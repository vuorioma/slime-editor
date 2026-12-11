// Named material slots (core/Materials.h): material files, found by a slot's name, guessed colors for the rest, and
// the values of their Params per slot.

#include <doctest/doctest.h>

#include "Library.h"
#include "ShaderCompiler.h"
#include "ShapeCalls.h"
#include "common/Shared.h"
#include "core/Materials.h"

#include <cstring>
#include <filesystem>
#include <fstream>
#include <set>

namespace {

// A folder of its own for a test's files.
std::filesystem::path Folder(const char* name) {
    std::filesystem::path folder = std::filesystem::temp_directory_path() / "slime_material_tests" / name;
    std::filesystem::remove_all(folder);
    std::filesystem::create_directories(folder);
    return folder;
}

void Write(const std::filesystem::path& path, const std::string& text) {
    std::filesystem::create_directories(path.parent_path());
    std::ofstream(path) << text;
}

// The material of an Object's slot.
const Material& SlotMaterial(const Scene& scene, uint32_t object, const std::string& slot) {
    const Object& o = scene.objects[object];
    const std::vector<std::string>& slots = o.shape->MaterialSlots();
    size_t k = std::find(slots.begin(), slots.end(), slot) - slots.begin();
    REQUIRE(k < o.materials.size());
    return scene.materials[o.materials[k]];
}

// Values as PackParams packs them, floats as their bits.
uint32_t Bits(float v) {
    uint32_t bits;
    memcpy(&bits, &v, sizeof(bits));
    return bits;
}

}  // namespace

TEST_CASE("a slot finds its material in the shape's folder, then the scene's, then the library") {
    std::filesystem::path folder = Folder("lookup");
    Write(folder / "shapes" / "pot.slime", "(defn pot [] (paint @clay (sphere)) (paint @glaze (box)) (paint @oak (box)))");
    Write(folder / "shapes" / "materials" / "clay.slime", "(defn clay [] {:color [1 0 0]})");
    Write(folder / "materials" / "clay.slime", "(defn clay [] {:color [0 1 0]})");
    Write(folder / "materials" / "glaze.slime", "(defn glaze [] {:color [0 0 1] :roughness 0.1})");
    Scene scene;
    scene.folder = folder.string();
    uint32_t pot = scene.Add(Object("Pot", Shape::Load((folder / "shapes" / "pot.slime").string()), MaterialNames{}));
    CHECK(SlotMaterial(scene, pot, "clay").baseColor.x == 1.0f);  // the shape's own first
    CHECK(SlotMaterial(scene, pot, "glaze").roughness == doctest::Approx(0.1f));  // then the scene's
    CHECK(SlotMaterial(scene, pot, "oak").baseColorTexture == "materials/CrateWood_Albedo");  // then the library's
    CHECK(!SlotMaterial(scene, pot, "oak").guessed);
    // '-' and '_' alike.
    CHECK(FindMaterialFile("dark-wood", "", "").ends_with("dark_wood.slime"));
    CHECK(FindMaterialFile("nothing-called-this", "", "").empty());
}

TEST_CASE("a material file is loaded once, whatever uses it; variants of a material find it") {
    std::filesystem::path folder = Folder("once");
    Write(folder / "barrel.slime", "(defn barrel [] (paint @rusty-iron/hoops (torus)) (paint @rusty-iron/lid (box)) (paint @rusty-iron (sphere)))");
    Write(folder / "materials" / "rusty_iron.slime", "(defn rusty-iron [(rust 0.2)] {:color (mix :factor rust [0.3 0.3 0.3] [0.4 0.2 0.1])})");
    Shape barrel = Shape::Load((folder / "barrel.slime").string());
    Scene scene;
    uint32_t a = scene.Add(Object("A", barrel, MaterialNames{}));
    uint32_t b = scene.Add(Object("B", barrel, MaterialNames{}));
    uint32_t id = scene.objects[a].materials[1];
    CHECK(scene.objects[a].materials == std::vector<uint32_t>{id, id, id, id});
    CHECK(scene.objects[b].materials == scene.objects[a].materials);
    CHECK(scene.materials.size() == 1);
    const Material& rusty = scene.materials[id];
    CHECK(rusty.name == "rusty_iron");
    CHECK(!rusty.code.empty());
    CHECK(rusty.paramTypes == std::vector<std::pair<std::string, std::string>>{{"rust", "float"}});
    CHECK(rusty.paramDefaults.at("rust") == ParamValue(0.2f));
}

TEST_CASE("a slot that finds no file gets a color guessed from its name, the same every run") {
    Material red = GuessMaterial("red-paint");
    CHECK(red.guessed);
    CHECK(red.baseColor.x > 0.5f);
    CHECK(red.baseColor.y < 0.2f);
    CHECK(GuessMaterial("dark-green").baseColor.y < GuessMaterial("green").baseColor.y);
    CHECK(GuessMaterial("pale-blue").baseColor.x > GuessMaterial("blue").baseColor.x);
    CHECK(GuessMaterial("gold").metallic == 1.0f);
    // Any other name: a muted color of its own, the same each time, and its variants'.
    Material mystery = GuessMaterial("mystery");
    CHECK(mystery.baseColor == GuessMaterial("mystery").baseColor);
    CHECK(mystery.baseColor == GuessMaterial("mystery/lid").baseColor);
    CHECK(!(mystery.baseColor == GuessMaterial("enigma").baseColor));
    // In a scene, one per name.
    std::filesystem::path folder = Folder("guess");
    Write(folder / "thing.slime", "(defn thing [] (paint @mystery/a (sphere)) (paint @mystery/b (box)) (paint @red-paint (box)))");
    Scene scene;
    uint32_t thing = scene.Add(Object("Thing", Shape::Load((folder / "thing.slime").string()), MaterialNames{}));
    CHECK(SlotMaterial(scene, thing, "mystery/a").guessed);
    CHECK(scene.objects[thing].materials[1] == scene.objects[thing].materials[2]);
    CHECK(scene.materials.size() == 2);
}

TEST_CASE("a material's Param resolves to the slot's value, else the Object's Param of its name, else its default") {
    std::filesystem::path folder = Folder("values");
    Write(folder / "barrel.slime", "(defn barrel [(rust 0.4)] (paint @rusty/hoops (torus)) (paint @rusty/lid (box)))");
    Write(folder / "materials" / "rusty.slime",
          "(defn rusty [(rust 0.2) (tint [1 1 1])] {:color (* tint (mix :factor rust [0.3 0.3 0.3] [0.4 0.2 0.1]))})");
    Shape barrel = Shape::Load((folder / "barrel.slime").string());
    Scene scene;
    Object object("Barrel", barrel, MaterialNames{});
    object.slotParams["rusty/hoops"] = {{"rust", 0.8f}};
    uint32_t added = scene.Add(object);
    std::vector<uint32_t> offsets;
    std::vector<uint32_t> values = PackSlotParams(scene.materials, scene.objects[added], offsets);
    // A block of four values (rust, tint) per slot bound to it: the fallback, which takes the first slot's material,
    // the hoops and the lid.
    REQUIRE(offsets.size() == 3);
    REQUIRE(values.size() == 12);
    CHECK(values[offsets[1]] == Bits(0.8f));      // the slot's own
    CHECK(values[offsets[2]] == Bits(0.4f));      // the Object's, its shape's Param of the name
    CHECK(values[offsets[2] + 1] == Bits(1.0f));  // the material's default
    // A value for a Param the slot's own material lacks is an error.
    Object wrong("Barrel", barrel, MaterialNames{});
    wrong.slotParams["rusty/lid"] = {{"shine", 1.0f}};
    CHECK_THROWS_AS(scene.Add(wrong), ShapeError);
    // Bound to another material, it is left alone and listed.
    wrong.materialNames.byName.emplace("rusty/lid", MaterialRef("steel"));
    uint32_t swapped = scene.Add(wrong);
    CHECK(scene.UnusedSlotParams(scene.objects[swapped]) == std::vector<std::string>{"rusty/lid.shine"});
    // A slot the shape does not paint is an error.
    Object nowhere("Barrel", barrel, MaterialNames{});
    nowhere.slotParams["rusty/handle"] = {{"rust", 1.0f}};
    CHECK_THROWS_AS(scene.Add(nowhere), ShapeError);
}

TEST_CASE("a material file that changes on disk is read again with the shapes, and a new one takes a guessed slot") {
    std::filesystem::path folder = Folder("reload");
    Write(folder / "ball.slime", "(defn ball [] (paint @clay-red (sphere)) (paint @felt (box)))");
    Write(folder / "materials" / "clay_red.slime", "(defn clay-red [] {:roughness 0.3})");
    Scene scene;
    uint32_t ball = scene.Add(Object("Ball", Shape::Load((folder / "ball.slime").string()), MaterialNames{}));
    CHECK(SlotMaterial(scene, ball, "felt").guessed);
    Write(folder / "materials" / "clay_red.slime", "(defn clay-red [] {:roughness 0.7})");
    Write(folder / "materials" / "felt.slime", "(defn felt [] {:roughness 1})");
    scene.ReloadFiles();
    CHECK(SlotMaterial(scene, ball, "clay-red").roughness == doctest::Approx(0.7f));
    CHECK(!SlotMaterial(scene, ball, "felt").guessed);
    CHECK(SlotMaterial(scene, ball, "felt").roughness == 1.0f);
    std::vector<std::string> watched = scene.MaterialPaths();
    CHECK(std::any_of(watched.begin(), watched.end(), [](const std::string& p) { return p.ends_with("felt.slime"); }));
    CHECK(std::any_of(watched.begin(), watched.end(), [](const std::string& p) { return p.ends_with("/materials"); }));
}

TEST_CASE("a material file's texture is in a textures folder, relative to the file") {
    std::filesystem::path folder = Folder("texturing");
    Write(folder / "textures" / "Rock_Albedo.jpg", "");
    Write(folder / "materials" / "rock.slime", R"((defn rock [] {:color "../textures/Rock_Albedo.jpg" :alpha 0.25 :scale 2}))");
    Material rock = LoadMaterial((folder / "materials" / "rock.slime").string());
    CHECK(rock.baseColorTexture == "texturing/Rock_Albedo");
    CHECK(rock.baseColorFile.ends_with("Rock_Albedo.jpg"));
    CHECK(rock.textureScale == 2.0f);
    CHECK(rock.alpha == 0.25f);
    Write(folder / "materials" / "missing.slime", R"((defn missing [] {:color "../textures/Nowhere.jpg"}))");
    CHECK_THROWS_WITH_AS(LoadMaterial((folder / "materials" / "missing.slime").string()), doctest::Contains("no texture ../textures/Nowhere.jpg"),
                         ShapeError);
    Write(folder / "Loose.jpg", "");
    Write(folder / "materials" / "loose.slime", R"((defn loose [] {:color "../Loose.jpg"}))");
    CHECK_THROWS_WITH_AS(LoadMaterial((folder / "materials" / "loose.slime").string()), doctest::Contains("is not in a textures folder"), ShapeError);
    // A material file is not a shape.
    CHECK_THROWS_WITH_AS(Shape::Load((folder / "materials" / "rock.slime").string()), doctest::Contains("a material file"), ShapeError);
}

TEST_CASE("the library's material files compile, and each stem is one material") {
    std::set<std::string> stems;
    for (const auto& entry : std::filesystem::recursive_directory_iterator(ContentPath("content/materials"))) {
        if (entry.path().extension() != ".slime") continue;
        CAPTURE(entry.path().string());
        CHECK(stems.insert(entry.path().stem().string()).second);
        CHECK_NOTHROW(LoadMaterial(entry.path().string()));
    }
    CHECK(stems.size() >= 10);
}

TEST_CASE("a procedural material compiles to a callable of its own, apart from the shapes' parts") {
    // The lookdev scene's materials: each its own unit, the shapes' parts holding no material code.
    std::filesystem::path lookdev = ContentPath("examples/lookdev");
    Scene scene;
    scene.folder = lookdev.string();
    for (const char* name : {"crate", "barrel"})
        scene.Add(Object(name, Shape::Load((lookdev / "shapes" / (std::string(name) + ".slime")).string()), MaterialNames{}));
    scene.Add(Object("shader_ball", Shape::Load(ContentPath("content/shapes/shader_ball.slime")),
                     MaterialNames{{"default", "worn-blue-paint"}}));
    std::vector<ShapeLayout> layouts;
    for (const Shape& shape : scene.shapes) {
        ShapeLayout layout = LayoutOf(shape.ParamTypes(), shape.Module(), "PartShape");
        layout.parts = shape.PartSources().size() > 1 ? (uint32_t)shape.PartSources().size() : 0;
        layouts.push_back(layout);
    }
    ShapeCalls calls;
    ShapeCalls::Plan plan = calls.MakePlan(scene, layouts);
    REQUIRE(plan.materialSlots.size() == scene.materials.size());
    size_t procedural = 0;
    for (size_t i = 0; i < scene.materials.size(); ++i) {
        CHECK((plan.materialSlots[i] != kInvalidIndex) == !scene.materials[i].code.empty());
        if (plan.materialSlots[i] != kInvalidIndex) ++procedural;    }
    CHECK(procedural == 4);  // scratched wood, worn black paint, rusting paint, worn blue paint
    for (const ShapeCalls::Unit& unit : plan.units)
        for (const ShaderCompiler::Module& module : unit.modules) CHECK(module.source.find("kCallSurface") == std::string::npos);
    // Each compiles through DXC, as the renderer compiles it.
    ShaderCompiler compiler;
    compiler.Init(ENGINE_SHADER_DIR);
    compiler.StartLibraryWorkers();
    std::vector<ShaderCompiler::LibraryJob> jobs;
    for (size_t i = 0; i < scene.materials.size(); ++i) {
        if (plan.materialSlots[i] == kInvalidIndex) continue;
        const ShapeCalls::Unit& unit = plan.units[plan.slotUnits[plan.materialSlots[i]]];
        jobs.push_back({unit.modules, unit.modules.back().name, "c_" + unit.hash});
    }
    std::vector<std::vector<uint8_t>> codes = compiler.CompileLibraries(jobs);
    REQUIRE(codes.size() == jobs.size());
    for (const std::vector<uint8_t>& code : codes) CHECK(!code.empty());
}
