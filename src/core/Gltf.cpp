#include "core/Gltf.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstring>
#include <filesystem>
#include <format>
#include <fstream>
#include <iterator>
#include <map>
#include <stdexcept>

namespace {

// glTF's numbers for what an accessor holds and what a buffer view is for.
constexpr int kFloat = 5126;
constexpr int kUnsignedInt = 5125;
constexpr int kArrayBuffer = 34962;
constexpr int kElementArrayBuffer = 34963;

std::string Quoted(const std::string& text) {
    std::string out = "\"";
    for (char c : text) {
        if (c == '"' || c == '\\') out += '\\';
        if ((unsigned char)c < 0x20) {
            out += std::format("\\u{:04x}", (unsigned)c);
            continue;
        }
        out += c;
    }
    return out + "\"";
}

std::string Number(float x) { return std::isfinite(x) ? std::format("{}", x) : "0"; }

// The binary chunk and the JSON's bufferViews and accessors, as they are added.
struct Writer {
    std::vector<uint8_t> binary;
    std::vector<std::string> views;
    std::vector<std::string> accessors;

    // Adds bytes as a buffer view and an accessor of count elements of type (VEC3...) and component; returns the
    // accessor's index. minMax, when given, is the accessor's "min" and "max".
    uint32_t Add(const void* data, size_t bytes, uint32_t count, const char* type, int component, int target, const std::string& minMax = {}) {
        while (binary.size() % 4) binary.push_back(0);
        size_t offset = binary.size();
        binary.resize(offset + bytes);
        if (bytes) memcpy(binary.data() + offset, data, bytes);
        views.push_back(std::format(R"({{"buffer":0,"byteOffset":{},"byteLength":{},"target":{}}})", offset, bytes, target));
        accessors.push_back(std::format(R"({{"bufferView":{},"componentType":{},"count":{},"type":"{}"{}}})", views.size() - 1, component,
                                        count, type, minMax));
        return (uint32_t)accessors.size() - 1;
    }

    // Adds bytes as a buffer view of no target, an image's; returns the view's index.
    uint32_t AddView(const void* data, size_t bytes) {
        while (binary.size() % 4) binary.push_back(0);
        size_t offset = binary.size();
        binary.resize(offset + bytes);
        if (bytes) memcpy(binary.data() + offset, data, bytes);
        views.push_back(std::format(R"({{"buffer":0,"byteOffset":{},"byteLength":{}}})", offset, bytes));
        return (uint32_t)views.size() - 1;
    }
};

std::string Join(const std::vector<std::string>& items) {
    std::string out;
    for (size_t i = 0; i < items.size(); ++i) out += (i ? "," : "") + items[i];
    return out;
}

}  // namespace

bool WriteGlb(const std::string& path, const std::vector<GltfMesh>& meshes, const std::vector<GltfMaterial>& materials,
              const std::vector<GltfNode>& nodes, std::string& error) {
    Writer w;
    std::vector<std::string> meshJson;
    for (const GltfMesh& mesh : meshes) {
        uint32_t count = (uint32_t)mesh.positions.size();
        float3 lo = {1e30f, 1e30f, 1e30f}, hi = {-1e30f, -1e30f, -1e30f};
        for (float3 p : mesh.positions) {
            lo = {std::min(lo.x, p.x), std::min(lo.y, p.y), std::min(lo.z, p.z)};
            hi = {std::max(hi.x, p.x), std::max(hi.y, p.y), std::max(hi.z, p.z)};
        }
        if (count == 0) lo = hi = {};
        std::string bounds = std::format(R"(,"min":[{},{},{}],"max":[{},{},{}])", Number(lo.x), Number(lo.y), Number(lo.z), Number(hi.x),
                                         Number(hi.y), Number(hi.z));
        std::vector<std::string> attributes;
        attributes.push_back(std::format(R"("POSITION":{})", w.Add(mesh.positions.data(), count * sizeof(float3), count, "VEC3", kFloat, kArrayBuffer, bounds)));
        if (mesh.normals.size() == count && count)
            attributes.push_back(std::format(R"("NORMAL":{})", w.Add(mesh.normals.data(), count * sizeof(float3), count, "VEC3", kFloat, kArrayBuffer)));
        if (mesh.uvs.size() == count && count)
            attributes.push_back(std::format(R"("TEXCOORD_0":{})", w.Add(mesh.uvs.data(), count * sizeof(float2), count, "VEC2", kFloat, kArrayBuffer)));
        if (mesh.colors.size() == count && count)
            attributes.push_back(std::format(R"("COLOR_0":{})", w.Add(mesh.colors.data(), count * sizeof(float4), count, "VEC4", kFloat, kArrayBuffer)));
        for (const GltfMesh::Custom& custom : mesh.custom)
            if (custom.values.size() == count && count)
                attributes.push_back(std::format("{}:{}", Quoted(custom.name),
                                                 w.Add(custom.values.data(), count * sizeof(float4), count, "VEC4", kFloat, kArrayBuffer)));
        std::string attributeJson = "{" + Join(attributes) + "}";

        std::vector<std::string> primitives;
        for (const GltfPrimitive& primitive : mesh.primitives) {
            if (primitive.indices.empty()) continue;
            uint32_t indices = w.Add(primitive.indices.data(), primitive.indices.size() * sizeof(uint32_t), (uint32_t)primitive.indices.size(),
                                     "SCALAR", kUnsignedInt, kElementArrayBuffer);
            primitives.push_back(std::format(R"({{"attributes":{},"indices":{},"material":{},"mode":4}})", attributeJson, indices, primitive.material));
        }
        meshJson.push_back(std::format(R"({{"name":{},"primitives":[{}]}})", Quoted(mesh.name), Join(primitives)));
    }

    // The images, each file once, in the binary chunk; a texture of each, all with one repeating sampler.
    std::vector<std::string> imageJson, textureJson;
    std::map<std::string, uint32_t> textureOf;
    auto texture = [&](const std::string& file) {
        auto [it, added] = textureOf.try_emplace(file, (uint32_t)textureJson.size());
        if (!added) return it->second;
        std::string extension = std::filesystem::path(file).extension().string();
        std::transform(extension.begin(), extension.end(), extension.begin(), [](unsigned char c) { return (char)std::tolower(c); });
        const char* mime = extension == ".png" ? "image/png" : extension == ".jpg" || extension == ".jpeg" ? "image/jpeg" : nullptr;
        if (!mime) throw std::runtime_error(file + ": a glTF image is a PNG or a JPEG");
        std::ifstream in(file, std::ios::binary);
        std::vector<char> bytes((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
        if (!in && !in.eof()) throw std::runtime_error(file + ": cannot read the image");
        imageJson.push_back(std::format(R"({{"bufferView":{},"mimeType":"{}"}})", w.AddView(bytes.data(), bytes.size()), mime));
        textureJson.push_back(std::format(R"({{"sampler":0,"source":{}}})", imageJson.size() - 1));
        return it->second;
    };
    std::vector<std::string> materialJson;
    try {
        for (const GltfMaterial& m : materials) {
            std::string pbr = std::format(R"("baseColorFactor":[{},{},{},{}],"metallicFactor":{},"roughnessFactor":{})", Number(m.baseColor.x),
                                          Number(m.baseColor.y), Number(m.baseColor.z), Number(m.baseColor.w), Number(m.metallic),
                                          Number(m.roughness));
            std::string extra;
            if (!m.baseColorTexture.empty()) pbr += std::format(R"(,"baseColorTexture":{{"index":{}}})", texture(m.baseColorTexture));
            if (!m.ormTexture.empty()) {
                uint32_t orm = texture(m.ormTexture);
                pbr += std::format(R"(,"metallicRoughnessTexture":{{"index":{}}})", orm);
                extra += std::format(R"(,"occlusionTexture":{{"index":{}}})", orm);
            }
            if (!m.normalTexture.empty()) extra += std::format(R"(,"normalTexture":{{"index":{}}})", texture(m.normalTexture));
            if (!m.emissiveTexture.empty()) extra += std::format(R"(,"emissiveTexture":{{"index":{}}})", texture(m.emissiveTexture));
            if (m.emissive.x > 0.0f || m.emissive.y > 0.0f || m.emissive.z > 0.0f)
                extra += std::format(R"(,"emissiveFactor":[{},{},{}])", Number(std::min(m.emissive.x, 1.0f)), Number(std::min(m.emissive.y, 1.0f)),
                                     Number(std::min(m.emissive.z, 1.0f)));
            materialJson.push_back(std::format(R"({{"name":{},"pbrMetallicRoughness":{{{}}}{}}})", Quoted(m.name), pbr, extra));
        }
    } catch (const std::exception& e) {
        error = e.what();
        return false;
    }
    std::string textures;
    if (!textureJson.empty())
        textures = std::format(R"("images":[{}],"textures":[{}],"samplers":[{{"magFilter":9729,"minFilter":9987,"wrapS":10497,"wrapT":10497}}],)",
                               Join(imageJson), Join(textureJson));

    std::vector<std::string> nodeJson, roots;
    for (size_t i = 0; i < nodes.size(); ++i) {
        const GltfNode& n = nodes[i];
        nodeJson.push_back(std::format(R"({{"name":{},"mesh":{},"translation":[{},{},{}],"rotation":[{},{},{},{}],"scale":[{},{},{}]}})", Quoted(n.name),
                                       n.mesh, Number(n.translation.x), Number(n.translation.y), Number(n.translation.z), Number(n.rotation.x),
                                       Number(n.rotation.y), Number(n.rotation.z), Number(n.rotation.w), Number(n.scale), Number(n.scale),
                                       Number(n.scale)));
        roots.push_back(std::to_string(i));
    }
    while (w.binary.size() % 4) w.binary.push_back(0);

    std::string json = std::format(
        R"({{"asset":{{"version":"2.0","generator":"Slime editor"}},"scene":0,"scenes":[{{"nodes":[{}]}}],"nodes":[{}],"meshes":[{}],"materials":[{}],)"
        R"({}"buffers":[{{"byteLength":{}}}],"bufferViews":[{}],"accessors":[{}]}})",
        Join(roots), Join(nodeJson), Join(meshJson), Join(materialJson), textures, w.binary.size(), Join(w.views), Join(w.accessors));
    while (json.size() % 4) json += ' ';

    // The header, then the JSON chunk and the binary chunk, each its length and type before it.
    auto u32 = [](std::vector<uint8_t>& out, uint32_t v) {
        for (int i = 0; i < 4; ++i) out.push_back((uint8_t)(v >> (8 * i)));
    };
    std::vector<uint8_t> file;
    u32(file, 0x46546C67);  // glTF
    u32(file, 2);
    u32(file, (uint32_t)(12 + 8 + json.size() + 8 + w.binary.size()));
    u32(file, (uint32_t)json.size());
    u32(file, 0x4E4F534A);  // JSON
    file.insert(file.end(), json.begin(), json.end());
    u32(file, (uint32_t)w.binary.size());
    u32(file, 0x004E4942);  // BIN
    file.insert(file.end(), w.binary.begin(), w.binary.end());

    std::ofstream out(path, std::ios::binary);
    out.write((const char*)file.data(), (std::streamsize)file.size());
    if (!out) {
        error = path + ": cannot write the file";
        return false;
    }
    return true;
}
