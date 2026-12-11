// The menu bar, the Export window and the dialogs that ask about unsaved changes.

#include "Editor.h"

std::vector<ExportItem> Editor::ExportItems() const {
    std::vector<ExportItem> items;
    for (int i = 0; i < (int)objects.size(); ++i) {
        if (!exportScene && i != selected) continue;
        const EditorObject& o = objects[i];
        if (!o.IsShape() || !files[o.file].shape) continue;
        const SlimeFile& file = files[o.file];
        // Its slots' materials, as the scene the engine draws binds them.
        std::vector<Material> materials;
        if (int b = BuiltIndex(o.id); b >= 0)
            for (uint32_t id : built.objects[b].materials) materials.push_back(built.materials[id]);
        items.push_back({o.name, *file.shape, ValuesOf(o, *file.shape), TransformOf(o), std::move(materials)});
    }
    return items;
}

void Editor::Ask(Pending what, float time) {
    m_pending = what;
    if (SceneDirty() || FilesDirty() || (Temporary() && !objects.empty())) m_askUnsaved = true;
    else RunPending(time);
}

void Editor::RunPending(float time) {
    Pending what = std::exchange(m_pending, Pending::None);
    if (what == Pending::NewScene) {
        NewTemporaryScene();
    } else if (what == Pending::OpenScene) {
        std::string path = AskFile(false, FileKind::Scene);
        if (path.empty()) return;
        std::string left = Temporary() && objects.empty() ? scenePath : std::string();
        if (LoadScene(path, time) && !left.empty() && left != scenePath) {
            std::swap(left, scenePath);  // RemoveIfEmpty looks at the scene it is in
            RemoveIfEmpty();
            std::swap(left, scenePath);
        }
    } else if (what == Pending::Quit) {
        RemoveIfEmpty();
        m_quit = true;
    }
}

void Editor::UnsavedDialog(float time) {
    if (std::exchange(m_askUnsaved, false)) ImGui::OpenPopup("Unsaved changes");
    ImVec2 display = ImGui::GetIO().DisplaySize;
    ImGui::SetNextWindowPos({display.x * 0.5f, display.y * 0.5f}, ImGuiCond_Appearing, {0.5f, 0.5f});
    if (!ImGui::BeginPopupModal("Unsaved changes", nullptr, ImGuiWindowFlags_AlwaysAutoResize)) return;
    if (Temporary())
        ImGui::Text("The scene is temporary, in %s: Save moves it where you choose.",
                    std::filesystem::path(scenePath).parent_path().string().c_str());
    else if (SceneDirty())
        ImGui::Text("%s has unsaved changes.", SceneName().c_str());
    std::string edited;
    for (const SlimeFile& file : files)
        if (file.Dirty()) edited += (edited.empty() ? "" : ", ") + file.Name();
    if (!edited.empty()) ImGui::Text("Files with unsaved edits: %s", edited.c_str());
    ImGui::Spacing();
    if (ImGui::Button("Save")) {
        ImGui::CloseCurrentPopup();
        bool saved = (!SceneDirty() && !Temporary()) || SaveScene(false);
        for (SlimeFile& file : files)
            if (saved && file.Dirty()) saved = Save(file);
        if (saved) RunPending(time);
        else m_pending = Pending::None;
    }
    ImGui::SameLine();
    if (ImGui::Button("Don't save")) {
        ImGui::CloseCurrentPopup();
        RunPending(time);
    }
    ImGui::SameLine();
    if (ImGui::Button("Cancel")) {
        ImGui::CloseCurrentPopup();
        m_pending = Pending::None;
    }
    ImGui::EndPopup();
}

void Editor::AddFromDialog(float time) {
    std::string path = AskFile(false);
    if (path.empty()) return;
    int file = OpenFile(path, time);
    if (file >= 0) AddObject((size_t)file, NewPlace());
}

void Editor::NewFile(float time, Primitive primitive) {
    std::filesystem::path folder = (scenePath.empty() ? std::filesystem::current_path() : std::filesystem::path(scenePath).parent_path()) / "shapes";
    std::string base = primitive == Primitive::Box ? "new_box" : "new_sphere";
    std::string path;
    for (int n = 1; path.empty(); ++n) {
        std::string stem = n == 1 ? base : std::format("{}_{}", base, n);
        std::string candidate = std::filesystem::absolute(folder / (stem + ".slime")).string();
        std::error_code error;
        bool taken = std::filesystem::exists(candidate, error) ||
                     std::any_of(files.begin(), files.end(), [&](const SlimeFile& f) { return std::filesystem::path(f.path).stem() == stem; });
        if (!taken) path = candidate;
    }
    std::error_code error;
    std::filesystem::create_directories(folder, error);
    if (!WriteText(path, NewFileText(path, primitive))) {
        message = path + ": cannot write the file";
        return;
    }
    int file = OpenFile(path, time);
    if (file >= 0) AddObject((size_t)file, NewPlace());
}

void Editor::MenuBar(Frame& frame) {
    if (!ImGui::BeginMainMenuBar()) return;
    m_menuHeight = ImGui::GetWindowSize().y;
    if (ImGui::BeginMenu("File")) {
        if (ImGui::MenuItem("New scene")) Ask(Pending::NewScene, frame.time);
        if (ImGui::MenuItem("Open scene...")) Ask(Pending::OpenScene, frame.time);
        if (ImGui::MenuItem("Save scene", "Ctrl+Shift+S")) SaveScene(false);
        if (ImGui::MenuItem("Save scene as...")) SaveScene(true);
        ImGui::Separator();
        if (ImGui::MenuItem("New sphere")) NewFile(frame.time, Primitive::Sphere);
        if (ImGui::MenuItem("New box")) NewFile(frame.time, Primitive::Box);
        if (ImGui::MenuItem("Open file...")) AddFromDialog(frame.time);
        if (ImGui::MenuItem("Save", "Ctrl+S", false, SelectedFile() != nullptr)) SaveSelected();
        if (ImGui::MenuItem("Save all")) {
            for (SlimeFile& file : files)
                if (file.Dirty()) Save(file);
        }
        ImGui::Separator();
        if (ImGui::MenuItem("Export...", nullptr, showExport)) showExport = !showExport;
        ImGui::Separator();
        if (ImGui::MenuItem("Quit")) Ask(Pending::Quit, frame.time);
        ImGui::EndMenu();
    }
    if (ImGui::BeginMenu("Edit")) {
        if (ImGui::MenuItem("Undo", "Ctrl+Z", false, !m_undo.empty())) Undo();
        if (ImGui::MenuItem("Redo", "Ctrl+Y", false, !m_redo.empty())) Redo();
        ImGui::EndMenu();
    }
    if (ImGui::BeginMenu("Object")) {
        if (ImGui::MenuItem("Add from file...")) AddFromDialog(frame.time);
        if (ImGui::MenuItem("Add sphere")) NewFile(frame.time, Primitive::Sphere);
        if (ImGui::MenuItem("Add box")) NewFile(frame.time, Primitive::Box);
        if (ImGui::MenuItem("Copy", "Ctrl+D", false, selected >= 0)) CopySelected();
        if (ImGui::MenuItem("Remove", nullptr, false, selected >= 0)) RemoveSelected();
        ImGui::EndMenu();
    }
    if (ImGui::BeginMenu("View")) {
        if (ImGui::MenuItem("Frame selected", "F", false, selected >= 0)) FrameSelected();
        ImGui::Separator();
        // The viewer's shots: front, back, left, right 15 degrees above, and top.
        const std::pair<const char*, float> sides[] = {{"Front", 0.0f}, {"Back", 180.0f}, {"Left", 90.0f}, {"Right", -90.0f}};
        for (const auto& [name, yaw] : sides)
            if (ImGui::MenuItem(name)) {
                orbit.yaw = Radians(yaw);
                orbit.pitch = Radians(15.0f);
            }
        if (ImGui::MenuItem("Top")) orbit.pitch = Radians(89.0f);
        ImGui::EndMenu();
    }
    ImGui::TextDisabled("  %s%s", SceneName().c_str(), SceneDirty() ? " *" : "");
    if (frame.compiling) ImGui::TextDisabled("  compiling...");
    ImGui::EndMainMenuBar();
}

void Editor::RunExport(const std::string& path) {
    if (m_exporting.valid()) return;
    std::vector<ExportItem> items = ExportItems();
    if (items.empty()) {
        exportMessage = exportScene ? "No Object has compiled." : "Select an Object that has compiled.";
        return;
    }
    m_exportPath = path;
    m_exportProgress = std::make_shared<std::atomic<float>>(0.0f);
    m_exporting = std::async(std::launch::async, [items = std::move(items), settings = exportSettings, path, options = exportOptions,
                                                  progress = m_exportProgress] {
        return Export(items, settings, path, [&](float done) { progress->store(done); }, options);
    });
    exportMessage = path.empty() ? "Meshing..." : "Meshing and writing...";
}

void Editor::ExportDone() {
    if (!m_exporting.valid() || m_exporting.wait_for(std::chrono::seconds(0)) != std::future_status::ready) return;
    exported = m_exporting.get();
    showPreview = exported.error.empty();
    if (!exported.error.empty()) exportMessage = exported.error;
    else exportMessage = std::format("{} triangles{}", exported.triangles, m_exportPath.empty() ? "" : ", written to " + m_exportPath);
}

void Editor::ExportWindow() {
    ExportDone();
    ImVec2 display = ImGui::GetIO().DisplaySize;
    ImGui::SetNextWindowPos({display.x - 10.0f, FileTop() - 10.0f}, ImGuiCond_Always, {1.0f, 1.0f});
    if (!showExport) {
        ImGui::SetNextWindowBgAlpha(0.75f);
        ImGui::Begin("##export button", nullptr,
                     ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoSavedSettings |
                         ImGuiWindowFlags_NoFocusOnAppearing | ImGuiWindowFlags_NoNav);
        if (ImGui::Button("Export")) showExport = true;
        ImGui::End();
        return;
    }
    if (!ImGui::Begin("Export", &showExport,
                      ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoCollapse |
                          ImGuiWindowFlags_NoSavedSettings)) {
        ImGui::End();
        return;
    }
    // A change to the settings is a change to the scene's file.
    auto state = [&] {
        return std::tuple(exportScene, exportSettings.voxel, exportSettings.padding, exportSettings.cells, exportOptions.triangles,
                          exportOptions.keep, exportOptions.error);
    };
    auto before = state();
    int scope = exportScene ? 1 : 0;
    ImGui::RadioButton("Selected Object", &scope, 0);
    ImGui::SameLine();
    ImGui::RadioButton("Whole scene", &scope, 1);
    exportScene = scope == 1;
    float millimeters = exportSettings.voxel * 1000.0f;
    if (ImGui::DragFloat("Voxel", &millimeters, 0.05f, 0.1f, 100.0f, "%.2f mm", ImGuiSliderFlags_Logarithmic | ImGuiSliderFlags_AlwaysClamp))
        exportSettings.voxel = millimeters / 1000.0f;
    ImGui::DragFloat("Padding", &exportSettings.padding, 0.001f, 0.0f, 1.0f, "%.3f m", ImGuiSliderFlags_AlwaysClamp);
    int cells = (int)exportSettings.cells;
    if (ImGui::SliderInt("Brick cells", &cells, 4, 16)) exportSettings.cells = (uint32_t)cells;
    ImGui::TextDisabled("In each shape's own meters; at most %u cells along a side.", exportSettings.maxCells);
    int triangles = (int)exportOptions.triangles;
    if (ImGui::InputInt("Triangles", &triangles, 1000, 10000)) exportOptions.triangles = (uint32_t)std::max(triangles, 0);
    ImGui::SetItemTooltip("The most triangles a mesh keeps, about; 0 for no limit.");
    float keep = exportOptions.keep * 100.0f;
    if (ImGui::SliderFloat("Keep", &keep, 1.0f, 100.0f, "%.0f%% of the triangles", ImGuiSliderFlags_AlwaysClamp)) exportOptions.keep = keep / 100.0f;
    ImGui::BeginDisabled(exportOptions.keep >= 1.0f && exportOptions.triangles == 0);
    float error = exportOptions.error * 100.0f;
    if (ImGui::DragFloat("Most error", &error, 0.01f, 0.01f, 10.0f, "%.2f%% of the size", ImGuiSliderFlags_AlwaysClamp))
        exportOptions.error = error / 100.0f;
    ImGui::EndDisabled();
    if (state() != before) m_exportChanged = true;
    bool busy = m_exporting.valid();
    ImGui::BeginDisabled(busy);
    if (ImGui::Button("Preview")) RunExport({});
    ImGui::SameLine();
    if (ImGui::Button("Export .glb...")) {
        std::string path = AskFile(true, FileKind::Glb);
        if (!path.empty()) RunExport(path);
    }
    ImGui::EndDisabled();
    ImGui::Checkbox("Show the mesh", &showPreview);
    if (!exportMessage.empty()) {
        ImGui::PushTextWrapPos(ImGui::GetCursorPosX() + 340);
        ImGui::TextColored(exported.error.empty() ? ImVec4{0.7f, 0.9f, 0.7f, 1} : ImVec4{1.0f, 0.5f, 0.4f, 1}, "%s", exportMessage.c_str());
        ImGui::PopTextWrapPos();
    }
    if (busy) ImGui::ProgressBar(m_exportProgress->load(), {-1, 0});
    ImGui::End();
}
