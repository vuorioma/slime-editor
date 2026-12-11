#include "core/Materials.h"

#include "core/Paths.h"

#include "slime/Error.h"
#include "slime/Evaluator.h"
#include "slime/SlangShape.h"

#include <algorithm>
#include <cmath>
#include <filesystem>
#include <format>
#include <fstream>
#include <iterator>

namespace {

// A stem with '-' as '_', so that rusty-iron and rusty_iron are one name.
std::string Normalized(std::string name) {
    std::replace(name.begin(), name.end(), '-', '_');
    return name;
}

std::string Canonical(const std::filesystem::path& path) {
    std::error_code error;
    std::filesystem::path canonical = std::filesystem::weakly_canonical(path, error);
    return error ? path.generic_string() : canonical.generic_string();
}

const std::string& LibraryFolder() {
    static const std::string folder = Canonical(ContentPath("content/materials"));
    return folder;
}

// The material files of a folder, and of the folders in it when deep, in a stable order.
std::vector<std::filesystem::path> FilesIn(const std::string& folder, bool deep) {
    std::vector<std::filesystem::path> files;
    std::error_code error;
    auto take = [&](const std::filesystem::directory_entry& entry) {
        if (entry.is_regular_file(error) && entry.path().extension() == ".slime") files.push_back(entry.path());
    };
    if (deep)
        for (const auto& entry : std::filesystem::recursive_directory_iterator(folder, error)) take(entry);
    else
        for (const auto& entry : std::filesystem::directory_iterator(folder, error)) take(entry);
    std::sort(files.begin(), files.end());
    return files;
}

// The texture a material file at path names by given, a path relative to the file: as the renderer finds it,
// <folder>/<stem>, for an image in a textures/ folder, which the build compresses (CMakeLists.txt); its file in file.
std::string Texture(const std::string& path, const std::string& given, std::string& file) {
    std::filesystem::path image = std::filesystem::path(path).parent_path() / given;
    std::error_code error;
    if (!std::filesystem::is_regular_file(image, error))
        throw ShapeError(std::format("{}: no texture {} (looked for {})", path, given, image.lexically_normal().generic_string()));
    image = std::filesystem::weakly_canonical(image, error);
    if (image.parent_path().filename() != "textures")
        throw ShapeError(std::format("{}: {} is not in a textures folder, which the build compresses (content/materials/textures/, "
                                     "or a scene's textures/)",
                                     path, given));
    file = image.string();
    return image.parent_path().parent_path().filename().string() + "/" + image.stem().string();
}

Material MaterialOf(const std::string& path, const slime::SlangMaterial& generated) {
    Material m;
    m.name = std::filesystem::path(path).stem().string();
    m.file = Canonical(path);
    for (const auto& [key, form] : generated.values) {
        if (form.kind == slime::FormKind::String) {
            std::string file;
            std::string texture = Texture(path, form.text, file);
            if (key == "color") {
                m.baseColorTexture = texture;
                m.baseColorFile = file;
            } else if (key == "emission") {
                // A texture in place of a value: the texture alone, its factor 1.
                m.emissiveTexture = texture;
                m.emissiveFile = file;
                m.emissive = {1, 1, 1};
            }
            continue;
        }
        std::vector<float> numbers;
        if (form.IsVector())
            for (const slime::Form& c : form.items) numbers.push_back((float)c.number);
        else
            numbers.push_back((float)form.number);
        float3 color = numbers.size() == 3 ? float3{numbers[0], numbers[1], numbers[2]} : float3{numbers[0], numbers[0], numbers[0]};
        if (key == "color") m.baseColor = color;
        else if (key == "emission") m.emissive = color;
        else if (key == "roughness") m.roughness = numbers[0];
        else if (key == "metallic") m.metallic = numbers[0];
        else if (key == "alpha") m.alpha = numbers[0];
        else if (key == "scale") m.textureScale = numbers[0];
    }
    if (generated.procedural) {
        m.code = generated.source;
        for (const std::string& given : generated.textures) {
            std::string file;
            m.textures.push_back(Texture(path, given, file));
        }
        // A volume is looked for beside the materials/ folder the file is in, then in the library's.
        std::string folder = std::filesystem::path(path).parent_path().parent_path().string();
        for (const std::string& name : generated.volumes) {
            std::string file = FindVolume(name, folder, "");
            if (file.empty())
                throw ShapeError(std::format("{}: no volume '{}' (looked for {}.dds in {}/volumes/ and content/volumes/)", path, name, name,
                                             std::filesystem::path(folder).generic_string()));
            m.volumes.push_back(file);
        }
        m.cavityRadius = (float)generated.cavity;
        m.edgeRadius = (float)generated.edge;
    }
    m.paramTypes = generated.types;
    for (const auto& [field, numbers] : generated.defaults) {
        ParamValue value;
        value.count = (uint32_t)numbers.size();
        for (size_t i = 0; i < numbers.size() && i < 4; ++i) value.v[i] = (float)numbers[i];
        m.paramDefaults[field] = value;
    }
    return m;
}

Material Generate(const std::string& path, const slime::FileReader& read, std::vector<std::string>* warnings) {
    try {
        std::vector<slime::Warning> found;
        slime::Form output = slime::EvaluateMaterial(path, read, &found);
        if (warnings)
            for (const slime::Warning& w : found) warnings->push_back(w.Text());
        return MaterialOf(path, slime::GenerateMaterialSlang(output, std::filesystem::path(path).filename().string()));
    } catch (const slime::Error& error) {
        throw ShapeError(error.what(), error.At().line, error.At().column);
    }
}

}  // namespace

bool IsMaterialFile(const std::string& path) { return slime::IsMaterialFile(path); }

std::vector<std::string> MaterialFolders(const std::string& shapeFolder, const std::string& sceneFolder) {
    std::vector<std::string> folders;
    std::error_code error;
    for (const std::string& base : {shapeFolder, sceneFolder}) {
        if (base.empty()) continue;
        std::string folder = Canonical(std::filesystem::path(base) / "materials");
        if (std::filesystem::is_directory(folder, error) && std::find(folders.begin(), folders.end(), folder) == folders.end())
            folders.push_back(folder);
    }
    if (std::find(folders.begin(), folders.end(), LibraryFolder()) == folders.end()) folders.push_back(LibraryFolder());
    return folders;
}

std::vector<std::string> MaterialFiles(const std::string& shapeFolder, const std::string& sceneFolder) {
    std::vector<std::string> files, stems;
    for (const std::string& folder : MaterialFolders(shapeFolder, sceneFolder))
        for (const std::filesystem::path& file : FilesIn(folder, folder == LibraryFolder())) {
            std::string stem = Normalized(file.stem().string());
            if (std::find(stems.begin(), stems.end(), stem) != stems.end()) continue;
            stems.push_back(stem);
            files.push_back(Canonical(file));
        }
    return files;
}

std::string FindMaterialFile(const std::string& name, const std::string& shapeFolder, const std::string& sceneFolder) {
    std::string wanted = Normalized(name);
    for (const std::string& folder : MaterialFolders(shapeFolder, sceneFolder))
        for (const std::filesystem::path& file : FilesIn(folder, folder == LibraryFolder()))
            if (Normalized(file.stem().string()) == wanted) return Canonical(file);
    return {};
}

Material LoadMaterial(const std::string& path, std::vector<std::string>* warnings) {
    return Generate(path, slime::ReadFile, warnings);
}

Material MaterialFromText(const std::string& path, const std::string& text, std::vector<std::string>* warnings) {
    return Generate(path, [&](const std::string&) { return text; }, warnings);
}

Material GuessMaterial(const std::string& name) {
    struct Word {
        const char* word;
        float3 color;
        float metallic = 0.0f;
        float roughness = 0.6f;
    };
    static const Word kWords[] = {
        {"red", {0.7f, 0.08f, 0.06f}},      {"green", {0.12f, 0.45f, 0.12f}},   {"blue", {0.08f, 0.2f, 0.65f}},
        {"yellow", {0.85f, 0.7f, 0.08f}},   {"orange", {0.9f, 0.38f, 0.05f}},   {"purple", {0.35f, 0.1f, 0.5f}},
        {"violet", {0.45f, 0.2f, 0.65f}},   {"pink", {0.9f, 0.45f, 0.6f}},      {"brown", {0.35f, 0.2f, 0.1f}},
        {"black", {0.02f, 0.02f, 0.02f}},   {"white", {0.85f, 0.85f, 0.83f}},   {"gray", {0.4f, 0.4f, 0.4f}},
        {"grey", {0.4f, 0.4f, 0.4f}},       {"cyan", {0.1f, 0.6f, 0.65f}},      {"teal", {0.05f, 0.4f, 0.4f}},
        {"magenta", {0.7f, 0.1f, 0.5f}},    {"beige", {0.75f, 0.65f, 0.5f}},    {"tan", {0.6f, 0.45f, 0.3f}},
        {"navy", {0.03f, 0.06f, 0.25f}},    {"maroon", {0.35f, 0.04f, 0.05f}},  {"olive", {0.35f, 0.35f, 0.1f}},
        {"lime", {0.45f, 0.75f, 0.1f}},     {"cream", {0.9f, 0.85f, 0.7f}},     {"ivory", {0.9f, 0.88f, 0.8f}},
        {"gold", {1.0f, 0.77f, 0.34f}, 1, 0.3f},     {"silver", {0.95f, 0.93f, 0.88f}, 1, 0.25f},
        {"chrome", {0.55f, 0.56f, 0.56f}, 1, 0.05f}, {"steel", {0.56f, 0.57f, 0.58f}, 1, 0.35f},
        {"iron", {0.3f, 0.29f, 0.28f}, 1, 0.5f},     {"brass", {0.9f, 0.7f, 0.35f}, 1, 0.3f},
        {"copper", {0.95f, 0.64f, 0.54f}, 1, 0.35f}, {"bronze", {0.7f, 0.45f, 0.2f}, 1, 0.4f},
        {"aluminium", {0.91f, 0.92f, 0.92f}, 1, 0.3f}, {"aluminum", {0.91f, 0.92f, 0.92f}, 1, 0.3f},
    };
    Material m;
    m.name = name;
    m.guessed = true;
    // The words of the material's name, a variant's left out: its slots share the color.
    std::string material = name.substr(0, name.find('/'));
    std::vector<std::string> words;
    std::string word;
    for (char c : material + "-") {
        if (c == '-' || c == '_' || c == ' ') {
            if (!word.empty()) words.push_back(word);
            word.clear();
        } else {
            word += (char)std::tolower((unsigned char)c);
        }
    }
    const Word* found = nullptr;
    for (const std::string& w : words)
        for (const Word& known : kWords)
            if (w == known.word) found = &known;
    if (found) {
        m.baseColor = found->color;
        m.metallic = found->metallic;
        m.roughness = found->roughness;
        bool dark = std::find(words.begin(), words.end(), "dark") != words.end();
        bool light = std::find(words.begin(), words.end(), "light") != words.end() || std::find(words.begin(), words.end(), "pale") != words.end();
        if (dark) m.baseColor = m.baseColor * 0.4f;
        if (light) m.baseColor = m.baseColor + (float3{0.9f, 0.9f, 0.9f} - m.baseColor) * 0.5f;
        return m;
    }
    // A muted color: a hue from the hash of the name, at a low saturation and a middle value.
    uint64_t hash = 0xCBF29CE484222325ull;
    for (char c : material) hash = (hash ^ (uint8_t)c) * 0x100000001B3ull;
    float hue = (float)(hash % 3600) / 3600.0f * 6.0f;
    float saturation = 0.3f + 0.15f * (float)((hash >> 16) % 100) / 100.0f;
    float value = 0.5f + 0.2f * (float)((hash >> 32) % 100) / 100.0f;
    auto channel = [&](float offset) {
        float k = std::fmod(offset + hue, 6.0f);
        float t = std::clamp(std::min(k, 4.0f - k), 0.0f, 1.0f);
        return value * (1.0f - saturation * t);
    };
    m.baseColor = {channel(5.0f), channel(3.0f), channel(1.0f)};
    return m;
}
