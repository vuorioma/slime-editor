#include "core/Shape.h"

#include "core/Paths.h"
#include "core/Rig.h"

#include "seal/Error.h"
#include "seal/Evaluator.h"
#include "seal/SlangShape.h"

#include <algorithm>
#include <cmath>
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

bool IsSeal(const std::string& path) { return std::filesystem::path(path).extension() == ".seal"; }

}  // namespace

Shape Shape::Load(const std::string& path) {
    if (!IsSeal(path)) return FromSource(path, ReadText(path));
    seal::SlangShape generated;
    try {
        generated = seal::GenerateSlang(seal::Evaluate(path), std::filesystem::path(path).filename().string());
    } catch (const seal::Error& error) {
        throw ShapeError(error.what());
    }
    Shape shape;
    shape.m_file = std::make_shared<const File>(
        File{Canonical(path), std::move(generated.source), {}, std::move(generated.materials), generated.fallback});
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
    return IsSeal(m_file->path) ? Stem(m_file->path) + "_seal" : Stem(m_file->path);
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
