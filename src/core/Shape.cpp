#include "core/Shape.h"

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

// The texture a material of the .slime file at slimePath names by its path, relative to that file: as the renderer
// finds it, <object>/<stem>, for an image in an object's textures folder (content/objects/<object>/textures/), which
// the build compresses; and its file.
ShapeMaterialValue Texture(const std::string& slimePath, const std::string& material, const std::string& given) {
    std::filesystem::path path = std::filesystem::path(slimePath).parent_path() / given;
    std::error_code error;
    if (!std::filesystem::is_regular_file(path, error))
        throw ShapeError(std::format("material {}: no texture {} (looked for {})", material, given, path.lexically_normal().generic_string()));
    path = std::filesystem::weakly_canonical(path, error);
    if (path.parent_path().filename() != "textures")
        throw ShapeError(std::format("material {}: {} is not in an object's textures folder, which the build compresses "
                                     "(content/objects/<object>/textures/)",
                                     material, given));
    ShapeMaterialValue value;
    value.text = path.parent_path().parent_path().filename().string() + "/" + path.stem().string();
    value.file = path.string();
    return value;
}

// The materials a .slime file at slimePath defines, by slot name: their values, a texture as its name.
std::map<std::string, ShapeMaterial, std::less<>> DefinitionsOf(const slime::SlangShape& generated, const std::string& slimePath) {
    std::map<std::string, ShapeMaterial, std::less<>> definitions;
    for (const slime::MaterialDefinition& d : generated.definitions) {
        ShapeMaterial& material = definitions[d.name];
        material.procedural = d.procedural;
        for (const std::string& path : d.textures) material.textures.push_back(Texture(slimePath, d.name, path));
        material.cavityRadius = (float)d.cavity;
        material.edgeRadius = (float)d.edge;
        material.code = d.code + d.height + d.helpers;
        for (const auto& [key, form] : d.values) {
            ShapeMaterialValue& value = material.values[key];
            if (form.kind == slime::FormKind::String) value = Texture(slimePath, d.name, form.text);
            else if (form.IsVector())
                for (const slime::Form& c : form.items) value.numbers.push_back((float)c.number);
            else value.numbers.push_back((float)form.number);
        }
    }
    return definitions;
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

Shape Shape::FromSlimeText(const std::string& path, const std::string& text, std::vector<std::string>* warnings) {
    std::vector<std::string> found;
    slime::SlangShape generated = GenerateSlime(path, [&](const std::string&) { return text; }, found);
    if (warnings) *warnings = std::move(found);
    auto definitions = DefinitionsOf(generated, path);
    Shape shape;
    shape.m_file = std::make_shared<const File>(File{Canonical(path), std::move(generated.source), {}, std::move(generated.materials),
                                                     generated.fallback, DefaultsOf(generated), generated.types, std::move(definitions),
                                                     std::move(generated.partSources)});
    return shape;
}

Shape Shape::Load(const std::string& path) {
    std::string slimePath = SlimeFile(path);
    if (slimePath.empty()) return FromSource(path, ReadText(path));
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
    auto definitions = DefinitionsOf(generated, slimePath);
    Shape shape;
    shape.m_file = std::make_shared<const File>(File{Canonical(slimePath), std::move(generated.source), {}, std::move(generated.materials),
                                                     generated.fallback, DefaultsOf(generated), generated.types, std::move(definitions),
                                                     std::move(generated.partSources)});
    return shape;
}

const ShapeMaterial* Shape::DefinedMaterial(std::string_view slot) const {
    auto it = m_file->definitions.find(slot);
    return it != m_file->definitions.end() ? &it->second : nullptr;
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

const std::vector<std::string>& ObjectLibraryFolders() {
    static const std::vector<std::string> folders = [] {
        std::vector<std::string> found;
        std::error_code error;
        for (const auto& entry : std::filesystem::directory_iterator(ContentPath("content/objects"), error))
            if (std::filesystem::is_directory(entry.path() / "shapes", error)) found.push_back((entry.path() / "shapes").generic_string());
        std::sort(found.begin(), found.end());
        return found;
    }();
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

bool ShapeLayout::Rigged() const {
    return std::any_of(fields.begin(), fields.end(), [](const ParamField& field) { return field.type == ParamField::Type::Bone; });
}

const ParamField* ShapeLayout::Find(std::string_view name) const {
    for (const ParamField& field : fields)
        if (field.name == name) return &field;
    return nullptr;
}

std::vector<uint32_t> PackParams(const ShapeLayout& layout, const ShapeParams& params, const BoneBindings& bones, const Skeleton* skeleton) {
    for (const auto& [name, value] : params) {
        const ParamField* field = layout.Find(name);
        if (!field) throw ShapeError(std::format("{}.Params has no field '{}'", layout.type, name));
        if (field->type == ParamField::Type::Bone)
            throw ShapeError(std::format("'{}' of {}.Params is a Bone: bind it to a joint instead of giving it a value", name, layout.type));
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
