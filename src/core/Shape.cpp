#include "core/Shape.h"

#include "core/Materials.h"
#include "core/Paths.h"
#include "core/Rig.h"

#include "slime/Error.h"
#include "slime/Evaluator.h"
#include "slime/SlangShape.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <format>
#include <fstream>
#include <iterator>
#include <optional>
#include <regex>
#include <unordered_map>

namespace {

std::string ReadText(const std::string& path) {
    std::ifstream in(path, std::ios::binary);
    if (!in) throw ShapeError(std::format("{}: cannot read the shape file", path));
    return {std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>()};
}

// One spelling per file, so the same file named two ways is one module.
std::string Canonical(const std::string& path) {
    std::error_code error;
    std::filesystem::path canonical = std::filesystem::weakly_canonical(path, error);
    return error ? path : canonical.generic_string();
}

std::string Stem(const std::string& path) { return std::filesystem::path(path).stem().string(); }

// The modules a file imports by a plain name, such as `import pointed_arch;`.
std::vector<std::string> Imports(const std::string& source) {
    static const std::regex pattern(R"((?:^|\n)[ \t]*(?:__exported[ \t]+)?import[ \t]+([A-Za-z_][A-Za-z0-9_]*)[ \t]*;)");
    std::vector<std::string> names;
    for (std::sregex_iterator it(source.begin(), source.end(), pattern), end; it != end; ++it) names.push_back((*it)[1]);
    return names;
}

const char* TypeName(ParamField::Type type) {
    switch (type) {
        case ParamField::Type::Float: return "float";
        case ParamField::Type::Int: return "int";
        case ParamField::Type::Uint: return "uint";
        case ParamField::Type::Bone: return "Bone";
        case ParamField::Type::Volume: return "Volume";
    }
    return "";
}

uint32_t Bits(float v) {
    uint32_t bits;
    memcpy(&bits, &v, sizeof(bits));
    return bits;
}

}  // namespace

namespace {

// The .slime file a shape file is: itself, or the one beside a .slang file that it is generated from. Empty for a
// .slang file without one.
std::string SlimeFile(const std::string& path) {
    std::filesystem::path file(path);
    if (file.extension() == ".slime") return path;
    std::error_code error;
    std::filesystem::path slime = std::filesystem::path(file).replace_extension(".slime");
    return std::filesystem::is_regular_file(slime, error) ? slime.string() : std::string();
}

}  // namespace

namespace {

// Each Param's default as the generator gives it, by field name.
ShapeParams DefaultsOf(const slime::SlangShape& generated) {
    ShapeParams defaults;
    for (const auto& [field, numbers] : generated.defaults) {
        ParamValue value;
        value.count = (uint32_t)numbers.size();
        for (size_t i = 0; i < numbers.size() && i < 4; ++i) value.v[i] = (float)numbers[i];
        defaults[field] = value;
    }
    return defaults;
}

// The Slang shape of a .slime file, read by read; what compiles but may not do what it seems to goes to warnings.
slime::SlangShape GenerateSlime(const std::string& slimePath, const slime::FileReader& read, std::vector<std::string>& warnings) {
    try {
        std::vector<slime::Warning> found;
        slime::Form output = slime::Evaluate(slimePath, read, &found);
        for (const slime::Warning& w : found) warnings.push_back(w.Text());
        return slime::GenerateSlang(output, std::filesystem::path(slimePath).filename().string());
    } catch (const slime::Error& error) {
        throw ShapeError(error.what(), error.At().line, error.At().column);
    }
}

}  // namespace

namespace {

// A .slime file in a materials/ folder is a material, which a slot finds by name: not a shape to place.
void NotMaterial(const std::string& path) {
    if (IsMaterialFile(path))
        throw ShapeError(std::format("{}: a material file (it is in a materials/ folder), not a shape: a shape's slot finds it by its name", path));
}

}  // namespace

Shape Shape::FromSlimeText(const std::string& path, const std::string& text, std::vector<std::string>* warnings) {
    NotMaterial(path);
    std::vector<std::string> found;
    slime::SlangShape generated = GenerateSlime(path, [&](const std::string&) { return text; }, found);
    if (warnings) *warnings = std::move(found);
    Shape shape;
    shape.m_file = std::make_shared<const File>(File{Canonical(path), std::move(generated.source), {}, std::move(generated.materials),
                                                     generated.fallback, DefaultsOf(generated), generated.types,
                                                     std::move(generated.partSources), std::move(generated.volumes)});
    return shape;
}

Shape Shape::Load(const std::string& path) {
    std::string slimePath = SlimeFile(path);
    if (slimePath.empty()) return FromSource(path, ReadText(path));
    NotMaterial(slimePath);
    // What compiles but may not do what it seems to is told, and the shape loads all the same.
    std::vector<std::string> warnings;
    slime::SlangShape generated = GenerateSlime(slimePath, slime::ReadFile, warnings);
    for (const std::string& w : warnings) std::fprintf(stderr, "%s\n", w.c_str());
    // The Slang file beside it is written again whenever it differs, so that it is always what the .slime file makes:
    // to read, and for a package, which ships no .slime files.
    std::string slangPath = std::filesystem::path(slimePath).replace_extension(".slang").string();
    std::error_code error;
    std::string current = std::filesystem::is_regular_file(slangPath, error) ? ReadText(slangPath) : std::string();
    if (current != generated.source) {
        std::ofstream out(slangPath, std::ios::binary);
        out << generated.source;
        if (!out) throw ShapeError(std::format("{}: cannot write the Slang made from {}", slangPath, slimePath));
    }
    Shape shape;
    shape.m_file = std::make_shared<const File>(File{Canonical(slimePath), std::move(generated.source), {}, std::move(generated.materials),
                                                     generated.fallback, DefaultsOf(generated), generated.types,
                                                     std::move(generated.partSources), std::move(generated.volumes)});
    return shape;
}

Shape Shape::FromSource(std::string path, std::string source) {
    Shape shape;
    shape.m_file = std::make_shared<const File>(File{Canonical(path), std::move(source)});
    return shape;
}

Shape Shape::Builtin(const std::string& type) {
    Shape shape;
    shape.m_file = std::make_shared<const File>(File{"builtin:" + type, {}, type});
    return shape;
}

std::string Shape::Module() const {
    if (IsBuiltin()) return "sdf.primitives";
    return Stem(m_file->path);
}

const std::vector<std::string>& ShapeLibraryFolders() {
    static const std::vector<std::string> folders = {std::filesystem::path(ContentPath("content/shapes")).lexically_normal().generic_string()};
    return folders;
}

std::vector<ShapeModule> CollectShapeModules(const std::vector<Shape>& files, const std::vector<std::string>& libraryFolders) {
    enum class State { Visiting, Done };
    std::vector<ShapeModule> modules;
    std::unordered_map<std::string, std::pair<std::string, State>> seen;  // module name to its file and state

    auto visit = [&](auto& self, const std::string& name, const std::string& path, const std::string& source) -> void {
        auto [it, inserted] = seen.try_emplace(name, path, State::Visiting);
        if (!inserted) {
            if (it->second.first != path)
                throw ShapeError(std::format("{} and {} are both the module {}: shape files need names of their own", it->second.first, path, name));
            if (it->second.second == State::Visiting) throw ShapeError(std::format("{}: the file imports itself", path));
            return;
        }
        std::vector<std::filesystem::path> folders = {std::filesystem::path(path).parent_path()};
        folders.insert(folders.end(), libraryFolders.begin(), libraryFolders.end());
        for (const std::string& import : Imports(source)) {
            // Beside the file first, then in the libraries; found in neither, it is one of the engine's.
            for (const std::filesystem::path& folder : folders) {
                std::filesystem::path imported = folder / (import + ".slang");
                std::error_code error;
                if (!std::filesystem::is_regular_file(imported, error)) continue;
                std::string importedPath = Canonical(imported.string());
                self(self, Stem(importedPath), importedPath, ReadText(importedPath));
                break;
            }
        }
        seen[name].second = State::Done;
        modules.push_back({name, path, source});
    };
    for (const Shape& file : files)
        if (!file.IsBuiltin()) visit(visit, file.Module(), file.Path(), file.Source());
    return modules;
}

ShapeLayout LayoutOf(const std::vector<std::pair<std::string, std::string>>& types, const std::string& module, const std::string& type) {
    ShapeLayout layout;
    layout.module = module;
    layout.type = type;
    for (const auto& [name, slangType] : types) {
        ParamField field;
        field.name = name;
        field.type = slangType == "int"      ? ParamField::Type::Int
                     : slangType == "uint"   ? ParamField::Type::Uint
                     : slangType == "Volume" ? ParamField::Type::Volume
                                             : ParamField::Type::Float;
        field.components = slangType.size() == 6 && slangType.starts_with("float") ? (uint32_t)(slangType[5] - '0')
                           : field.type == ParamField::Type::Volume                ? 2
                                                                                   : 1;
        field.offset = layout.Size();
        layout.fields.push_back(std::move(field));
    }
    return layout;
}

bool ShapeLayout::Rigged() const {
    return std::any_of(fields.begin(), fields.end(), [](const ParamField& field) { return field.type == ParamField::Type::Bone; });
}

ShapeLayout SlimeLayout(const Shape& shape) {
    std::vector<std::pair<std::string, std::string>> types = shape.ParamTypes();
    for (const std::string& name : shape.Volumes()) types.emplace_back("volume_" + name, "Volume");
    ShapeLayout layout = LayoutOf(types, shape.Module(), "PartShape");
    size_t parts = shape.PartSources().size();
    layout.parts = parts > 1 ? (uint32_t)parts : 0;
    return layout;
}

std::vector<std::string> ShapeLayout::Volumes() const {
    std::vector<std::string> names;
    for (const ParamField& field : fields)
        if (field.type == ParamField::Type::Volume) names.push_back(VolumeOfField(field.name));
    return names;
}

std::string VolumeOfField(const std::string& field) { return field.starts_with("volume_") ? field.substr(7) : field; }

std::string FindVolume(const std::string& name, const std::string& shapeFolder, const std::string& sceneFolder) {
    auto normalized = [](std::string s) {
        std::replace(s.begin(), s.end(), '-', '_');
        std::transform(s.begin(), s.end(), s.begin(), [](unsigned char c) { return (char)std::tolower(c); });
        return s;
    };
    std::string wanted = normalized(name);
    std::error_code error;
    for (const std::string& base : {shapeFolder, sceneFolder, ContentPath("content")}) {
        if (base.empty()) continue;
        std::filesystem::path folder = std::filesystem::path(base) / "volumes";
        if (!std::filesystem::is_directory(folder, error)) continue;
        for (const auto& entry : std::filesystem::directory_iterator(folder, error))
            if (entry.path().extension() == ".dds" && normalized(entry.path().stem().string()) == wanted) return Canonical(entry.path().string());
    }
    return {};
}

const ParamField* ShapeLayout::Find(std::string_view name) const {
    for (const ParamField& field : fields)
        if (field.name == name) return &field;
    return nullptr;
}

std::vector<uint32_t> PackParams(const ShapeLayout& layout, const ShapeParams& params, const BoneBindings& bones, const Skeleton* skeleton,
                                 const VolumeBindings* volumes) {
    for (const auto& [name, value] : params) {
        const ParamField* field = layout.Find(name);
        if (!field) throw ShapeError(std::format("{}.Params has no field '{}'", layout.type, name));
        if (field->type == ParamField::Type::Bone)
            throw ShapeError(std::format("'{}' of {}.Params is a Bone: bind it to a joint instead of giving it a value", name, layout.type));
        if (field->type == ParamField::Type::Volume)
            throw ShapeError(std::format("'{}' of {}.Params is a Volume, which reads the volume of its name: it takes no value", name, layout.type));
    }
    for (const auto& [name, joint] : bones) {
        const ParamField* field = layout.Find(name);
        if (!field || field->type != ParamField::Type::Bone) throw ShapeError(std::format("{}.Params has no Bone '{}'", layout.type, name));
    }

    std::vector<uint32_t> values(layout.Size(), 0);
    for (const ParamField& field : layout.fields) {
        if (field.type == ParamField::Type::Bone) {
            auto bound = bones.find(field.name);
            if (bound == bones.end()) throw ShapeError(std::format("the Bone '{}' of {}.Params is not bound to a joint", field.name, layout.type));
            if (!skeleton) throw ShapeError(std::format("{} has bones, but the Object has no rig", layout.type));
            std::optional<uint32_t> joint = skeleton->Find(bound->second);
            if (!joint) throw ShapeError(std::format("the rig has no joint '{}', which '{}' of {}.Params is bound to", bound->second, field.name, layout.type));
            values[field.offset] = *joint;
            continue;
        }
        if (field.type == ParamField::Type::Volume) {
            if (!volumes) continue;
            std::string name = VolumeOfField(field.name);
            auto bound = volumes->find(name);
            if (bound == volumes->end()) throw ShapeError(std::format("no volume '{}' for '{}' of {}.Params", name, field.name, layout.type));
            values[field.offset] = bound->second.texture;
            values[field.offset + 1] = bound->second.blocks;
            continue;
        }
        auto given = params.find(field.name);
        if (given == params.end()) throw ShapeError(std::format("no value for '{}' of {}.Params", field.name, layout.type));
        const ParamValue& value = given->second;
        if (value.count != field.components)
            throw ShapeError(std::format("'{}' of {}.Params is a {}{}, but its value has {} number{}", field.name, layout.type, TypeName(field.type),
                                         field.components > 1 ? std::to_string(field.components) : "", value.count, value.count == 1 ? "" : "s"));
        for (uint32_t i = 0; i < field.components; ++i) {
            float v = value.v[i];
            values[field.offset + i] = field.type == ParamField::Type::Float  ? Bits(v)
                                       : field.type == ParamField::Type::Int ? (uint32_t)(int32_t)std::lround(v)
                                                                             : (uint32_t)std::max(std::lround(v), 0l);
        }
    }
    return values;
}
