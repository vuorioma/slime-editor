// The Object window: the selected Object's name, transform and params, a light's or the camera's settings.

#include "Editor.h"

#include "slime/Evaluator.h"

namespace {

// A Param's control, labelled label: a checkbox for a bool (uint), a drag for the rest, at a speed from its default's
// size. True when the value changed.
bool ParamInput(const char* label, const std::string& type, ParamValue& value, const ParamValue& standard) {
    if (type == "uint") {
        bool on = value.v[0] != 0.0f;
        bool changed = ImGui::Checkbox(label, &on);
        value.v[0] = on ? 1.0f : 0.0f;
        return changed;
    }
    if (type == "int") {
        int n = (int)std::lround(value.v[0]);
        bool changed = ImGui::DragInt(label, &n, 0.1f);
        value.v[0] = (float)n;
        return changed;
    }
    float size = 0.0f;
    for (uint32_t c = 0; c < standard.count; ++c) size = std::max(size, std::abs(standard.v[c]));
    float speed = std::max(size, 0.1f) * 0.005f;
    return ImGui::DragScalarN(label, ImGuiDataType_Float, value.v, (int)value.count, speed, nullptr, nullptr, "%.3f");
}

}  // namespace

void Editor::ObjectWindow(const Frame& frame) {
    ImVec2 display = ImGui::GetIO().DisplaySize;
    float top = m_menuHeight + SceneHeight();
    ImGui::SetNextWindowPos({0, top});
    ImGui::SetNextWindowSize({SideWidth(), display.y - top});
    ImGui::Begin("Object", nullptr, ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse);
    // The controls keep their width as the side bar's changes: a wider side bar leaves more room for their labels.
    ImGui::PushItemWidth(kControlWidth);
    // An Object selected anywhere (a click in the view, a new one) leaves the camera.
    if (selected >= 0) m_cameraSelected = false;
    if (m_cameraSelected) CameraPanel();
    if (selected >= 0) {
        EditorObject& o = objects[selected];
        // Each edit is one step to undo: the state before it is kept as it starts.
        EditorObject before = o;
        bool started = false;
        InputText("Name", o.name);
        started |= ImGui::IsItemActivated();
        ImGui::TextDisabled("%s", KindName(o).c_str());
        ImGui::SeparatorText("Transform");
        ImGui::DragFloat3("Position", &o.position.x, 0.01f, 0, 0, "%.3f m");
        started |= ImGui::IsItemActivated();
        ImGui::DragFloat3("Rotation", &o.rotation.x, 0.5f, 0, 0, "%.1f deg");
        started |= ImGui::IsItemActivated();
        // A light or a camera has no size.
        ImGui::BeginDisabled(!o.IsShape());
        ImGui::DragFloat("Scale", &o.scale, 0.005f, 0.001f, 1000.0f, "%.3f", ImGuiSliderFlags_AlwaysClamp);
        started |= ImGui::IsItemActivated();
        ImGui::EndDisabled();
        if (ImGui::Button("Reset transform")) {
            started = true;
            o.position = {};
            o.rotation = {};
            o.scale = 1.0f;
        }
        ImGui::SeparatorText("Params");
        if (o.kind == SceneObjectType::Light) started |= LightControls(o);
        if (started) {
            std::swap(objects[selected], before);
            Remember();
            std::swap(objects[selected], before);
        }
        if (o.IsShape()) {
            if (files[o.file].shape) ParamControls(o, *files[o.file].shape);
            if (files[o.file].shape) MaterialControls(o, frame.time);
        }
    }
    if (!message.empty()) {
        ImGui::Separator();
        ImGui::PushTextWrapPos(0);
        ImGui::TextColored({1.0f, 0.5f, 0.4f, 1.0f}, "%s", message.c_str());
        ImGui::PopTextWrapPos();
        if (ImGui::SmallButton("Dismiss")) message.clear();
    }
    ImGui::PopItemWidth();
    ImGui::End();
}

void Editor::CameraPanel() {
    Camera view = orbit.ToCamera();
    std::string name = "Camera";
    ImGui::BeginDisabled();
    InputText("Name", name);
    ImGui::EndDisabled();
    ImGui::TextDisabled("The view");
    ImGui::SeparatorText("Transform");
    float3 position = view.position;
    if (ImGui::DragFloat3("Position", &position.x, 0.01f, 0, 0, "%.3f m")) orbit.target = orbit.target + (position - view.position);
    float3 rotation = FacingRotation(orbit.target - view.position);
    if (ImGui::DragFloat3("Rotation", &rotation.x, 0.5f, 0, 0, "%.1f deg")) {
        // Turned about where it stands.
        rotation.x = std::clamp(rotation.x, -89.0f, 89.0f);
        float3 forward = ForwardOf({rotation.x, rotation.y, 0.0f});
        orbit.yaw = std::atan2(-forward.x, -forward.z);
        orbit.pitch = std::asin(std::clamp(-forward.y, -1.0f, 1.0f));
        orbit.target = view.position + forward * orbit.distance;
    }
    ImGui::SeparatorText("Params");
    ImGui::DragFloat("Field of view", &orbit.fovDegrees, 0.2f, 5.0f, 150.0f, "%.1f deg", ImGuiSliderFlags_AlwaysClamp);
}

bool Editor::LightControls(EditorObject& o) {
    SceneLight& l = o.light;
    bool started = false;
    int kind = l.directional ? 1 : 0;
    const char* kinds[] = {"Point", "Directional"};
    if (ImGui::Combo("Kind", &kind, kinds, 2)) {
        l.directional = kind == 1;
        started = rebuild = true;
    }
    ImGui::ColorEdit3("Color", &l.color.x);
    started |= ImGui::IsItemActivated();
    ImGui::DragFloat("Intensity", &l.intensity, 0.05f, 0.0f, 1000.0f, "%.2f", ImGuiSliderFlags_AlwaysClamp);
    started |= ImGui::IsItemActivated();
    if (!l.directional) {
        ImGui::DragFloat("Range", &l.range, 0.05f, 0.1f, 1000.0f, "%.2f m", ImGuiSliderFlags_AlwaysClamp);
        started |= ImGui::IsItemActivated();
        ImGui::DragFloat("Bulb radius", &l.radius, 0.002f, 0.0f, 5.0f, "%.3f m", ImGuiSliderFlags_AlwaysClamp);
        started |= ImGui::IsItemActivated();
    }
    started |= ImGui::Checkbox("Shadows", &l.shadows);
    return started;
}

void Editor::AddLight(bool directional) {
    Remember();
    EditorObject o;
    o.id = m_nextId++;
    o.kind = SceneObjectType::Light;
    o.light.directional = directional;
    o.name = directional ? "sun" : "light";
    o.position = orbit.target + float3{0, 2, 0};
    if (directional) o.rotation = {50, 30, 0};
    objects.push_back(std::move(o));
    selected = (int)objects.size() - 1;
    rebuild = true;
}

void Editor::TimeControls() {
    if (ImGui::Button(playing ? "Pause" : "Play", {ImGui::GetFrameHeight() * 2.5f, 0})) playing = !playing;
    ImGui::SameLine();
    ImGui::SetNextItemWidth(ImGui::CalcItemWidth() - ImGui::GetItemRectSize().x - ImGui::GetStyle().ItemSpacing.x);
    if (ImGui::DragFloat("##clock", &clock, 0.01f, 0.0f, 0.0f, "%.2f s")) playing = false;
    ImGui::SameLine(0, ImGui::GetStyle().ItemInnerSpacing.x);
    ImGui::TextUnformatted("time");
    if (clock != 0.0f) {
        ImGui::SameLine();
        if (ImGui::SmallButton("reset")) clock = 0.0f;
    }
}

void Editor::ParamControls(EditorObject& o, const Shape& shape) {
    // Each edit is one step to undo, as the transform's are.
    EditorObject before = o;
    bool started = false;
    ShapeParams values = ValuesOf(o, shape);
    for (const auto& [field, type] : shape.ParamTypes()) {
        ImGui::PushID(field.c_str());
        auto it = values.find(field);
        if (it == values.end()) {
            ImGui::PopID();
            continue;
        }
        if (field == "time" && type == "float") {
            TimeControls();
            ImGui::PopID();
            continue;
        }
        ParamValue value = it->second;
        const ParamValue& standard = shape.ParamDefaults().at(field);
        bool changed = ParamInput(field.c_str(), type, value, standard);
        started |= ImGui::IsItemActivated();
        if (changed) o.params[field] = value;
        if (!(value == standard)) {
            ImGui::SameLine();
            if (ImGui::SmallButton("reset")) {
                started = true;
                o.params.erase(field);
            }
        }
        ImGui::PopID();
    }
    if (shape.ParamTypes().empty()) {
        ImGui::TextDisabled("The shape has no Params.");
    } else if (ImGui::SmallButton("Reset all")) {
        started = true;
        o.params.clear();
    }
    if (started) {
        std::swap(o, before);
        Remember();
        std::swap(o, before);
    }
}

void Editor::MaterialControls(EditorObject& o, float time) {
    const Shape& shape = *files[o.file].shape;
    const std::vector<std::string>& slots = shape.MaterialSlots();
    ImGui::SeparatorText("Materials");
    if (slots.empty()) {
        ImGui::TextDisabled("A Slang shape: its slots are numbers.");
        return;
    }
    int index = BuiltIndex(o.id);
    const Object* object = index >= 0 ? &built.objects[index] : nullptr;
    std::string shapeFolder = std::filesystem::path(files[o.file].path).parent_path().string();
    // The material files a slot may be bound to, looked for again a second after the last look.
    if (ImGui::GetTime() - m_choicesAt > 1.0 || m_choicesNear != shapeFolder) {
        m_choices = MaterialFiles(shapeFolder, SceneFolder());
        m_choicesNear = shapeFolder;
        m_choicesAt = ImGui::GetTime();
    }
    EditorObject before = o;
    bool started = false;
    ShapeParams values = ValuesOf(o, shape);
    std::string group;
    bool drawnSlot = false;
    for (size_t k = 0; k < slots.size(); ++k) {
        const std::string& slot = slots[k];
        if (slot == "default" && !shape.PaintsFallback()) continue;
        // A material's variants together, under its name; a gap before each slot but the first.
        size_t slash = slot.find('/');
        std::string base = slot.substr(0, slash);
        if (std::exchange(drawnSlot, true)) ImGui::Dummy({0, ImGui::GetTextLineHeight()});
        if (slash != std::string::npos && base != group) ImGui::TextDisabled("%s", base.c_str());
        group = slash != std::string::npos ? base : std::string();
        ImGui::PushID(slot.c_str());
        const Material* m = object && k < object->materials.size() ? &built.materials[object->materials[k]] : nullptr;
        SceneSlot& s = o.slots[slot];
        std::string shown = (m ? m->name : slime::MaterialFileStem(slot)) + (s.material.empty() ? "" : " (bound)") + (m && m->guessed ? " (guessed)" : "");
        if (ImGui::BeginCombo(slot.c_str(), shown.c_str())) {
            if (ImGui::Selectable(std::format("By its name: {}", slime::MaterialFileStem(slot)).c_str(), s.material.empty()) && !s.material.empty()) {
                started = rebuild = true;
                s.material.clear();
            }
            for (const std::string& file : m_choices) {
                std::string stem = std::filesystem::path(file).stem().string();
                std::filesystem::path folder = std::filesystem::path(file).parent_path();
                std::string label = std::format("{}  ({})", stem, folder.parent_path().filename().string() + "/" + folder.filename().string());
                if (ImGui::Selectable(label.c_str(), s.material == stem) && s.material != stem) {
                    started = rebuild = true;
                    s.material = stem;
                }
            }
            ImGui::EndCombo();
        }
        // The material's Params: the slot's own value, else the Object's Param of that name, else the default.
        if (m)
            for (const auto& [field, type] : m->paramTypes) {
                ImGui::PushID(field.c_str());
                const ParamValue& standard = m->paramDefaults.at(field);
                auto own = s.params.find(field);
                auto shared = values.find(field);
                bool fromObject = own == s.params.end() && shared != values.end() && shared->second.count == standard.count;
                ParamValue value = own != s.params.end() ? own->second : fromObject ? shared->second : standard;
                if (ParamInput(field.c_str(), type, value, standard)) {
                    s.params[field] = value;
                    if (type == "uint") s.bools.insert(field);
                }
                started |= ImGui::IsItemActivated();
                ImGui::SameLine();
                if (own != s.params.end()) {
                    if (ImGui::SmallButton("reset")) {
                        started = true;
                        s.params.erase(field);
                        s.bools.erase(field);
                    }
                } else {
                    ImGui::TextDisabled(fromObject ? "the Object's" : "default");
                }
                ImGui::PopID();
            }
        // Values for Params the bound material does not have: the slot's own material's, kept for when it comes back.
        for (auto it = s.params.begin(); m && it != s.params.end();) {
            if (m->paramDefaults.contains(it->first)) {
                ++it;
                continue;
            }
            ImGui::TextDisabled("%s: not a Param of %s", it->first.c_str(), m->name.c_str());
            ImGui::SameLine();
            ImGui::PushID(it->first.c_str());
            bool remove = ImGui::SmallButton("remove");
            ImGui::PopID();
            if (remove) {
                started = true;
                it = s.params.erase(it);
            } else {
                ++it;
            }
        }
        if (m && !m->file.empty()) {
            if (ImGui::SmallButton("Edit source")) {
                int opened = OpenFile(m->file, time);
                if (opened >= 0) {
                    m_shownFile = opened;
                    m_shownFor = selected;
                }
            }
        } else if (m && m->guessed) {
            ImGui::BeginDisabled(SceneFolder().empty());
            if (ImGui::SmallButton("Make its material file")) NewMaterialFile(m->name, *m, time);
            ImGui::EndDisabled();
            ImGui::SameLine();
            ImGui::TextDisabled("no file has this name");
        }
        ImGui::PopID();
    }
    for (auto it = o.slots.begin(); it != o.slots.end();) it = it->second.Empty() ? o.slots.erase(it) : std::next(it);
    std::erase_if(before.slots, [](const auto& entry) { return entry.second.Empty(); });
    if (started) {
        std::swap(o, before);
        Remember();
        std::swap(o, before);
    }
}

void Editor::NewMaterialFile(const std::string& name, const Material& guess, float time) {
    std::filesystem::path folder = std::filesystem::path(SceneFolder()) / "materials";
    std::string stem = slime::MaterialFileStem(name);
    std::filesystem::path path = folder / (stem + ".slime");
    std::error_code error;
    std::filesystem::create_directories(folder, error);
    if (!std::filesystem::exists(path, error)) {
        const float3& c = guess.baseColor;
        std::string text = std::format(
            "; {0}.slime: a material. Its main function gives its values; its parameters are its Params, which a slot sets.\n\n"
            "(defn {1} []\n  {{:color [{2:.3g} {3:.3g} {4:.3g}] :roughness {5:.3g} :metallic {6:.3g}}})\n",
            stem, slime::MainName(stem), c.x, c.y, c.z, guess.roughness, guess.metallic);
        if (!WriteText(path.string(), text)) {
            message = path.string() + ": cannot write the file";
            return;
        }
    }
    rebuild = true;
    int opened = OpenFile(path.string(), time);
    if (opened >= 0) {
        m_shownFile = opened;
        m_shownFor = selected;
    }
}
