// The Scene window: the camera and the Objects, to select, add, rename and remove.

#include "Editor.h"

void Editor::SceneWindow(Frame& frame) {
    ImVec2 display = ImGui::GetIO().DisplaySize;
    ImGui::SetNextWindowPos({0, m_menuHeight});
    ImGui::SetNextWindowSize({SideWidth(), SceneHeight()});
    ImGui::Begin("Scene", nullptr, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse);
    if (ImGui::Button("Add")) ImGui::OpenPopup("add");
    if (ImGui::BeginPopup("add")) {
        if (ImGui::BeginMenu("Shape")) {
            if (ImGui::MenuItem("From a .slime file...")) AddFromDialog(frame.time);
            if (ImGui::MenuItem("New sphere")) NewFile(frame.time, Primitive::Sphere);
            if (ImGui::MenuItem("New box")) NewFile(frame.time, Primitive::Box);
            ImGui::EndMenu();
        }
        if (ImGui::BeginMenu("Light")) {
            if (ImGui::MenuItem("Point light")) AddLight(false);
            if (ImGui::MenuItem("Directional light")) AddLight(true);
            ImGui::EndMenu();
        }
        ImGui::Separator();
        if (ImGui::MenuItem("Copy of the selected", "Ctrl+D", false, selected >= 0)) CopySelected();
        ImGui::EndPopup();
    }
    ImGui::SameLine();
    ImGui::BeginDisabled(selected < 0);
    if (ImGui::Button("Remove")) RemoveSelected();
    ImGui::EndDisabled();

    // The list fills the window, and scrolls beyond it.
    ImGui::BeginChild("objects", {0, 0}, ImGuiChildFlags_Borders);
    float iconSize = ImGui::GetTextLineHeight();
    // The camera, the scene's one, which is the view: first, always there.
    {
        ImVec2 row = ImGui::GetCursorScreenPos();
        DrawCameraIcon(ImGui::GetWindowDrawList(), {row.x + 0.5f * iconSize, row.y + 0.5f * iconSize}, iconSize, ImGui::GetColorU32(ImGuiCol_Text));
        ImGui::SetCursorScreenPos({row.x + iconSize + 6.0f, row.y});
        if (ImGui::Selectable("Camera", m_cameraSelected)) {
            m_cameraSelected = true;
            selected = -1;
        }
    }
    for (int i = 0; i < (int)objects.size(); ++i) {
        const EditorObject& o = objects[i];
        ImGui::PushID((int)o.id);
        // The kind's icon, then the name.
        ImVec2 row = ImGui::GetCursorScreenPos();
        DrawKindIcon(ImGui::GetWindowDrawList(), {row.x + 0.5f * iconSize, row.y + 0.5f * iconSize}, iconSize, o,
                     ImGui::GetColorU32(ImGuiCol_Text));
        ImGui::SetCursorScreenPos({row.x + iconSize + 6.0f, row.y});
        if (m_renaming == (int)o.id) {
            // Renamed in place: Enter or a click elsewhere ends it.
            EditorObject& named = objects[i];
            if (m_focusRename) ImGui::SetKeyboardFocusHere();
            m_focusRename = false;
            std::string before = named.name;
            InputText("##name", named.name);
            if (ImGui::IsItemActivated()) {
                std::swap(named.name, before);
                Remember();
                std::swap(named.name, before);
            }
            if (ImGui::IsItemDeactivated()) m_renaming = 0;
            ImGui::PopID();
            continue;
        }
        std::string label = o.name;
        if (o.IsShape()) label += std::string(files[o.file].Dirty() ? " *" : "") + (files[o.file].shape ? "" : "  (not compiled)");
        if (ImGui::Selectable(label.c_str(), i == selected, ImGuiSelectableFlags_AllowDoubleClick)) {
            selected = i;
            if (ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left)) {
                m_renaming = (int)o.id;
                m_focusRename = true;
            }
        }
        ImGui::PopID();
    }
    ImGui::EndChild();
    ImGui::End();
    ObjectWindow(frame);
}

std::string Editor::KindName(const EditorObject& o) const {
    if (o.IsShape()) return files[o.file].Name();
    return o.light.directional ? "Directional light" : "Point light";
}
