// The Object window: the selected Object's name, transform and params, a light's or the camera's settings.

#include "Editor.h"

void Editor::ObjectWindow(const Frame& frame) {
    ImVec2 display = ImGui::GetIO().DisplaySize;
    float top = m_menuHeight + SceneHeight();
    ImGui::SetNextWindowPos({0, top});
    ImGui::SetNextWindowSize({kSideWidth, display.y - top});
    ImGui::Begin("Object", nullptr, ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse);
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
            FileStatus(files[o.file], frame);
        }
    }
    if (!message.empty()) {
        ImGui::Separator();
        ImGui::PushTextWrapPos(0);
        ImGui::TextColored({1.0f, 0.5f, 0.4f, 1.0f}, "%s", message.c_str());
        ImGui::PopTextWrapPos();
        if (ImGui::SmallButton("Dismiss")) message.clear();
    }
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
        bool changed = false;
        if (type == "uint") {
            bool on = value.v[0] != 0.0f;
            changed = ImGui::Checkbox(field.c_str(), &on);
            value.v[0] = on ? 1.0f : 0.0f;
        } else if (type == "int") {
            int n = (int)std::lround(value.v[0]);
            changed = ImGui::DragInt(field.c_str(), &n, 0.1f);
            value.v[0] = (float)n;
        } else {
            // Unbounded, at a speed from the default's size.
            float size = 0.0f;
            for (uint32_t c = 0; c < standard.count; ++c) size = std::max(size, std::abs(standard.v[c]));
            float speed = std::max(size, 0.1f) * 0.005f;
            changed = ImGui::DragScalarN(field.c_str(), ImGuiDataType_Float, value.v, (int)value.count, speed, nullptr, nullptr, "%.3f");
        }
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
