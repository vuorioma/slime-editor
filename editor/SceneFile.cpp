#include "SceneFile.h"

#include <nlohmann/json.hpp>

#include <algorithm>
#include <cmath>
#include <filesystem>
#include <format>
#include <fstream>
#include <iterator>
#include <utility>

namespace {

// Keys in the order they are written.
using Json = nlohmann::ordered_json;

constexpr int kVersion = 2;

// --- Writing

std::string FromU8(const std::u8string& text) { return {text.begin(), text.end()}; }

// file's path from folder, with forward slashes; absolute when there is no way from one to the other (another drive).
std::string RelativePath(const std::string& file, const std::string& folder) {
    std::error_code error;
    std::filesystem::path relative = std::filesystem::relative(file, folder, error);
    if (error || relative.empty()) relative = file;
    return FromU8(relative.generic_u8string());
}

Json Array(const float* v, uint32_t count) {
    Json array = Json::array();
    for (uint32_t i = 0; i < count; ++i) array.push_back(v[i]);
    return array;
}

Json Array(float3 v) { return Array(&v.x, 3); }

// What a number is written as: a float as its shortest text that reads back the same float (0.3, not
// 0.30000001192092896), as every number here is one.
std::string NumberText(const Json& j) {
    if (!j.is_number_float()) return j.dump();
    float f = (float)j.get<double>();
    return std::isfinite(f) ? std::format("{}", f) : "null";
}

std::string Inline(const Json& j) {
    if (j.is_number()) return NumberText(j);
    if (j.is_primitive()) return j.dump(-1, ' ', false, Json::error_handler_t::replace);
    std::string text = j.is_array() ? "[" : "{";
    bool first = true;
    for (auto it = j.begin(); it != j.end(); ++it) {
        if (!first) text += ", ";
        first = false;
        if (j.is_object()) text += Json(it.key()).dump(-1, ' ', false, Json::error_handler_t::replace) + ": ";
        text += Inline(*it);
    }
    return text + (j.is_array() ? "]" : "}");
}

// Whether j goes on one line: a value, or an array or object of values, of arrays or objects of values, and of objects
// of those (a slot's params), that fits in a line. An object in an array never does, so each of the scene's Objects is
// a block of its own, a line a field, and each of its slots a line.
bool OneLine(const Json& j, bool inArray) {
    if (j.is_primitive() || j.empty()) return true;
    if (j.is_object() && inArray) return false;
    auto values = [](const Json& c) { return std::all_of(c.begin(), c.end(), [](const Json& v) { return v.is_primitive(); }); };
    auto flat = [&](const Json& c) { return c.is_primitive() || values(c); };
    for (const Json& child : j)
        if (!flat(child) && !(child.is_object() && std::all_of(child.begin(), child.end(), flat))) return false;
    return Inline(j).size() <= 100;
}

// Two spaces an indent, short arrays and objects on a line, so that a change to an Object is a change to its lines.
void Write(const Json& j, int indent, bool inArray, std::string& out) {
    if (OneLine(j, inArray)) {
        out += Inline(j);
        return;
    }
    std::string pad(indent + 2, ' ');
    out += j.is_array() ? "[\n" : "{\n";
    bool first = true;
    for (auto it = j.begin(); it != j.end(); ++it) {
        if (!first) out += ",\n";
        first = false;
        out += pad;
        if (j.is_object()) out += Json(it.key()).dump(-1, ' ', false, Json::error_handler_t::replace) + ": ";
        Write(*it, indent + 2, j.is_array(), out);
    }
    out += "\n" + std::string(indent, ' ') + (j.is_array() ? "]" : "}");
}

// --- Reading

// Reads the values of one JSON object into the scene's, each where it says, warning about any of the wrong kind.
class Fields {
public:
    Fields(const Json& j, std::string where, std::vector<std::string>& warnings) : m_j(j), m_where(std::move(where)), m_warnings(warnings) {}

    const Json* Find(const char* key) const {
        auto it = m_j.find(key);
        return it == m_j.end() || it->is_null() ? nullptr : &*it;
    }

    void Warn(const char* key, const std::string& what) const { m_warnings.push_back(std::format("{}{}: {}", m_where, key, what)); }

    // A number with ok true of it, or a warning.
    template <class Ok>
    void Number(const char* key, float& out, Ok ok, const char* what) const {
        const Json* j = Find(key);
        if (!j) return;
        if (!j->is_number()) return Warn(key, "not a number");
        float f = j->get<float>();
        if (!std::isfinite(f) || !ok(f)) return Warn(key, what);
        out = f;
    }
    void Number(const char* key, float& out) const {
        Number(key, out, [](float) { return true; }, "");
    }

    void Vector(const char* key, float3& out) const {
        const Json* j = Find(key);
        if (!j) return;
        if (!j->is_array() || j->size() != 3 || !std::all_of(j->begin(), j->end(), [](const Json& c) { return c.is_number(); }))
            return Warn(key, "not an array of 3 numbers");
        out = {(*j)[0].get<float>(), (*j)[1].get<float>(), (*j)[2].get<float>()};
    }

    void Bool(const char* key, bool& out) const {
        const Json* j = Find(key);
        if (!j) return;
        if (!j->is_boolean()) return Warn(key, "not true or false");
        out = j->get<bool>();
    }

    void String(const char* key, std::string& out) const {
        const Json* j = Find(key);
        if (!j) return;
        if (!j->is_string()) return Warn(key, "not a string");
        out = j->get<std::string>();
    }

    const std::string& Where() const { return m_where; }

private:
    const Json& m_j;
    std::string m_where;  // where the object is in the file, such as "objects[2]."
    std::vector<std::string>& m_warnings;
};

std::string AbsolutePath(const std::string& file, const std::string& folder) {
    std::filesystem::path path(std::u8string(file.begin(), file.end()));
    if (path.is_relative()) path = std::filesystem::path(folder) / path;
    return path.lexically_normal().string();
}

void ReadParams(const Json& j, const Fields& object, ShapeParams& params, std::set<std::string, std::less<>>& bools, std::vector<std::string>& warnings) {
    if (!j.is_object()) return object.Warn("params", "not an object");
    for (auto it = j.begin(); it != j.end(); ++it) {
        std::string where = std::format("{}params.{}", object.Where(), it.key());
        const Json& v = *it;
        ParamValue value;
        if (v.is_boolean()) {
            value = ParamValue(v.get<bool>() ? 1.0f : 0.0f);
            bools.insert(it.key());
        } else if (v.is_number()) {
            value = ParamValue(v.get<float>());
        } else if (v.is_array() && v.size() >= 1 && v.size() <= 4 && std::all_of(v.begin(), v.end(), [](const Json& c) { return c.is_number(); })) {
            value.count = (uint32_t)v.size();
            for (uint32_t c = 0; c < value.count; ++c) value.v[c] = v[c].get<float>();
        } else {
            warnings.push_back(where + ": not a number, an array of 1 to 4 numbers, or true or false");
            continue;
        }
        params[it.key()] = value;
    }
}

Json ParamsJson(const ShapeParams& params, const std::set<std::string, std::less<>>& bools) {
    Json out = Json::object();
    for (const auto& [name, value] : params) {
        if (bools.contains(name)) out[name] = value.v[0] != 0.0f;
        else if (value.count == 1) out[name] = value.v[0];
        else out[name] = Array(value.v, value.count);
    }
    return out;
}

// A shape's "materials": each slot's binding and values, by full slot name.
void ReadSlots(const Json& j, const Fields& object, SceneSlots& slots, std::vector<std::string>& warnings) {
    if (!j.is_object()) return object.Warn("materials", "not an object");
    for (auto it = j.begin(); it != j.end(); ++it) {
        std::string where = std::format("{}materials.{}.", object.Where(), it.key());
        if (!it->is_object()) {
            warnings.push_back(where + ": not an object; left out");
            continue;
        }
        Fields f(*it, where, warnings);
        SceneSlot slot;
        f.String("material", slot.material);
        if (const Json* params = f.Find("params")) ReadParams(*params, f, slot.params, slot.bools, warnings);
        if (!slot.Empty()) slots[it.key()] = std::move(slot);
    }
}

}  // namespace

std::string SceneFileText(const SceneFile& scene, const std::string& folder) {
    Json root;
    root["version"] = kVersion;
    if (scene.camera) {
        const SceneFileCamera& c = *scene.camera;
        root["camera"] = {{"target", Array(c.target)}, {"distance", c.distance}, {"yaw", c.yaw}, {"pitch", c.pitch}, {"fov", c.fov}};
    }
    if (scene.environment) {
        const SceneFileEnvironment& e = *scene.environment;
        root["environment"] = {{"sky", RelativePath(e.sky, folder)}, {"intensity", e.intensity}, {"sunThreshold", e.sunThreshold}};
        if (e.background) root["environment"]["background"] = Array(*e.background);
        else root["environment"]["background"] = "sky";
    }
    root["selected"] = scene.selected;
    const MeshSettings& mesh = scene.exportSettings;
    const ExportOptions& options = scene.exportOptions;
    root["export"] = {{"scope", scene.exportScene ? "scene" : "selected"}, {"voxel", mesh.voxel}, {"padding", mesh.padding},
                      {"brickCells", mesh.cells}, {"triangles", options.triangles}, {"keep", options.keep}, {"error", options.error}};
    Json objects = Json::array();
    for (const SceneFileObject& o : scene.objects) {
        Json params = Json::object();
        const char* type = "shape";
        if (o.type == SceneObjectType::Light) {
            type = "light";
            const SceneLight& l = o.light;
            params = {{"kind", l.directional ? "directional" : "point"}, {"color", Array(l.color)}, {"intensity", l.intensity},
                      {"range", l.range}, {"radius", l.radius}, {"shadows", l.shadows}};
        } else {
            params = ParamsJson(o.params, o.bools);
        }
        Json object = {{"type", type}, {"name", o.name}};
        if (o.type == SceneObjectType::Shape) object["file"] = RelativePath(o.file, folder);
        object["position"] = Array(o.position);
        object["rotation"] = Array(o.rotation);
        object["scale"] = o.scale;
        object["params"] = std::move(params);
        if (o.type == SceneObjectType::Shape) {
            Json slots = Json::object();
            for (const auto& [name, slot] : o.slots) {
                if (slot.Empty()) continue;
                Json s = Json::object();
                if (!slot.material.empty()) s["material"] = slot.material;
                if (!slot.params.empty()) s["params"] = ParamsJson(slot.params, slot.bools);
                slots[name] = std::move(s);
            }
            if (!slots.empty()) object["materials"] = std::move(slots);
        }
        objects.push_back(std::move(object));
    }
    root["objects"] = std::move(objects);
    std::string text;
    Write(root, 0, false, text);
    return text + "\n";
}

SceneFile ParseSceneFile(const std::string& text, const std::string& folder, std::vector<std::string>& warnings) {
    Json root;
    try {
        root = Json::parse(text, nullptr, true, true);  // comments allowed, for a file written by hand
    } catch (const Json::parse_error& error) {
        // Its message without the exception's name: "parse error at line 3, column 5: ...".
        std::string message = error.what();
        if (size_t end = message.find("] "); message.starts_with("[json.exception") && end != std::string::npos) message.erase(0, end + 2);
        throw SceneFileError(message);
    }
    if (!root.is_object()) throw SceneFileError("not a scene: a scene file is a JSON object");
    if (auto version = root.find("version"); version != root.end()) {
        if (!version->is_number_integer()) throw SceneFileError("version: not a whole number");
        if (version->get<int>() > kVersion)
            throw SceneFileError(std::format("version {}: from a newer editor, which reads up to version {}", version->get<int>(), kVersion));
    }

    SceneFile scene;
    Fields top(root, "", warnings);
    if (const Json* camera = top.Find("camera")) {
        if (camera->is_object()) {
            Fields c(*camera, "camera.", warnings);
            SceneFileCamera& out = scene.camera.emplace();
            c.Vector("target", out.target);
            c.Number("distance", out.distance, [](float d) { return d > 0.0f; }, "not more than 0");
            c.Number("yaw", out.yaw);
            c.Number("pitch", out.pitch, [](float p) { return std::abs(p) <= 90.0f; }, "not between -90 and 90");
            c.Number("fov", out.fov, [](float f) { return f > 1.0f && f < 179.0f; }, "not between 1 and 179 degrees");
        } else {
            top.Warn("camera", "not an object");
        }
    }
    if (const Json* environment = top.Find("environment")) {
        if (environment->is_object()) {
            Fields e(*environment, "environment.", warnings);
            SceneFileEnvironment& out = scene.environment.emplace();
            e.String("sky", out.sky);
            if (out.sky.empty()) e.Warn("sky", "no sky file");
            else out.sky = AbsolutePath(out.sky, folder);
            e.Number("intensity", out.intensity, [](float i) { return i >= 0.0f; }, "less than 0");
            e.Number("sunThreshold", out.sunThreshold, [](float t) { return t > 0.0f; }, "not more than 0");
            if (const Json* background = e.Find("background")) {
                if (background->is_string() && background->get<std::string>() == "sky") out.background.reset();
                else e.Vector("background", *out.background);
            }
            if (out.sky.empty()) scene.environment.reset();
        } else {
            top.Warn("environment", "not an object");
        }
    }
    if (const Json* exporting = top.Find("export")) {
        if (exporting->is_object()) {
            Fields e(*exporting, "export.", warnings);
            std::string scope = scene.exportScene ? "scene" : "selected";
            e.String("scope", scope);
            if (scope == "scene" || scope == "selected") scene.exportScene = scope == "scene";
            else e.Warn("scope", "not \"scene\" or \"selected\"");
            MeshSettings& mesh = scene.exportSettings;
            ExportOptions& options = scene.exportOptions;
            e.Number("voxel", mesh.voxel, [](float v) { return v > 0.0f; }, "not more than 0");
            e.Number("padding", mesh.padding, [](float p) { return p >= 0.0f; }, "less than 0");
            float cells = (float)mesh.cells, triangles = (float)options.triangles;
            e.Number("brickCells", cells, [](float n) { return n >= 4 && n <= 16 && n == std::floor(n); }, "not a whole number from 4 to 16");
            e.Number("triangles", triangles, [](float n) { return n >= 0 && n == std::floor(n); }, "not a whole number, 0 or more");
            mesh.cells = (uint32_t)cells;
            options.triangles = (uint32_t)triangles;
            e.Number("keep", options.keep, [](float k) { return k > 0.0f && k <= 1.0f; }, "not more than 0 and at most 1");
            e.Number("error", options.error, [](float k) { return k > 0.0f; }, "not more than 0");
        } else {
            top.Warn("export", "not an object");
        }
    }
    if (const Json* objects = top.Find("objects")) {
        if (!objects->is_array()) top.Warn("objects", "not an array");
        for (size_t i = 0; objects->is_array() && i < objects->size(); ++i) {
            const Json& j = (*objects)[i];
            std::string where = std::format("objects[{}]", i);
            if (!j.is_object()) {
                warnings.push_back(where + ": not an object; left out");
                continue;
            }
            Fields f(j, where + ".", warnings);
            SceneFileObject o;
            std::string type = "shape";
            f.String("type", type);
            if (type == "light") {
                o.type = SceneObjectType::Light;
                o.name = "light";
            } else if (type != "shape") {
                warnings.push_back(std::format("{}: type {} is not shape or light; left out", where, type));
                continue;
            } else {
                f.String("file", o.file);
                if (o.file.empty()) {
                    warnings.push_back(where + ": no file; left out");
                    continue;
                }
                o.file = AbsolutePath(o.file, folder);
                o.name = std::filesystem::path(o.file).stem().string();
            }
            f.String("name", o.name);
            f.Vector("position", o.position);
            f.Vector("rotation", o.rotation);
            f.Number("scale", o.scale, [](float s) { return s > 0.0f; }, "not more than 0");
            const Json* params = f.Find("params");
            if (params && !params->is_object()) {
                f.Warn("params", "not an object");
            } else if (params && o.type == SceneObjectType::Light) {
                Fields p(*params, where + ".params.", warnings);
                std::string kind = "point";
                p.String("kind", kind);
                if (kind != "point" && kind != "directional") p.Warn("kind", "not point or directional");
                SceneLight& l = o.light;
                l.directional = kind == "directional";
                p.Vector("color", l.color);
                p.Number("intensity", l.intensity, [](float x) { return x >= 0.0f; }, "less than 0");
                p.Number("range", l.range, [](float x) { return x > 0.0f; }, "not more than 0");
                p.Number("radius", l.radius, [](float x) { return x >= 0.0f; }, "less than 0");
                p.Bool("shadows", l.shadows);
            } else if (params) {
                ReadParams(*params, f, o.params, o.bools, warnings);
            }
            if (const Json* slots = f.Find("materials"); slots && o.type == SceneObjectType::Shape) ReadSlots(*slots, f, o.slots, warnings);
            scene.objects.push_back(std::move(o));
        }
    }
    if (const Json* selected = top.Find("selected")) {
        if (selected->is_number_integer() && selected->get<int>() >= -1 && selected->get<int>() < (int)scene.objects.size())
            scene.selected = selected->get<int>();
        else
            top.Warn("selected", "not the index of an Object, or -1");
    }
    return scene;
}

SceneFile ReadSceneFile(const std::string& path, std::vector<std::string>& warnings) {
    std::ifstream in(path, std::ios::binary);
    if (!in) throw SceneFileError(path + ": cannot read the file");
    std::string text{std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>()};
    std::string folder = std::filesystem::absolute(path).parent_path().string();
    try {
        return ParseSceneFile(text, folder, warnings);
    } catch (const SceneFileError& error) {
        throw SceneFileError(path + ": " + error.what());
    }
}

bool WriteSceneFile(const std::string& path, const SceneFile& scene) {
    std::filesystem::path absolute = std::filesystem::absolute(path);
    std::string text = SceneFileText(scene, absolute.parent_path().string());
    // Written beside it first, then put in its place, so that a failed write leaves the old file as it was.
    std::filesystem::path part = absolute;
    part += ".part";
    {
        std::ofstream out(part, std::ios::binary);
        out << text;
        if (!out) return false;
    }
    std::error_code error;
    std::filesystem::rename(part, absolute, error);
    if (!error) return true;
    std::filesystem::remove(part, error);
    return false;
}
