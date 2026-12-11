// The scene's file: saving, auto-saving, temporary scenes, loading; and files changed on disk by another program.

#include "Editor.h"

void Editor::CheckDisk(float time) {
    if (time - m_diskCheckedAt < kDiskCheckInterval || m_changedOnDisk >= 0) return;
    m_diskCheckedAt = time;
    // The scene file, written by another program: read again with the camera kept, once a drag or the typing in a
    // field has ended. It takes the place of a change here not yet saved, which Undo gives back.
    if (!scenePath.empty() && !Editing()) {
        std::filesystem::file_time_type now = WrittenAt(scenePath);
        if (now != m_sceneWritten && now != std::filesystem::file_time_type{}) {
            m_sceneWritten = now;
            bool replaced = SceneDirty();
            ReloadScene(time);
            if (replaced)
                message = SceneName() + " changed on disk before your last change was saved, and was read again: Undo gives your change back";
            return;
        }
    }
    // A material file the scene reads written, or one added to or removed from a materials/ folder its slots look in:
    // the scene is made again, its slots finding their materials anew.
    for (const auto& [path, at] : m_materialTimes)
        if (WrittenAt(path) != at) {
            rebuild = true;
            m_materialTimes.clear();
            break;
        }
    for (size_t i = 0; i < files.size(); ++i) {
        SlimeFile& file = files[i];
        std::filesystem::file_time_type now = WrittenAt(file.path);
        if (now == file.written || now == std::filesystem::file_time_type{}) continue;
        if (!file.Dirty()) {
            Reload(file, now);
            continue;
        }
        // Edited here too: asks, unless the text on disk is the editor's already.
        TextEditor disk;
        disk.SetText(ReadText(file.path));
        if (disk.GetText() == file.text) {
            file.saved = file.text;
            file.written = now;
            continue;
        }
        m_changedOnDisk = (int)i;
        m_changedOnDiskAt = now;
        return;
    }
}

void Editor::Reload(SlimeFile& file, std::filesystem::file_time_type now) {
    file.written = now;
    TextEditor::Coordinates cursor = file.editor->GetCursorPosition();
    std::string text = ReadText(file.path);
    file.editor->SetText(text);
    file.editor->SetCursorPosition(cursor);
    std::string held = file.editor->GetText();
    if (held == file.text && held == file.saved) return;
    file.text = file.saved = held;
    file.stale = true;
    file.editedAt = -kEvaluateDelay;
}

void Editor::ChangedOnDiskDialog() {
    if (m_changedOnDisk < 0) return;
    if (m_changedOnDisk >= (int)files.size()) {
        m_changedOnDisk = -1;
        return;
    }
    SlimeFile& file = files[m_changedOnDisk];
    if (!ImGui::IsPopupOpen("Changed on disk")) ImGui::OpenPopup("Changed on disk");
    ImVec2 display = ImGui::GetIO().DisplaySize;
    ImGui::SetNextWindowPos({display.x * 0.5f, display.y * 0.5f}, ImGuiCond_Appearing, {0.5f, 0.5f});
    if (!ImGui::BeginPopupModal("Changed on disk", nullptr, ImGuiWindowFlags_AlwaysAutoResize)) return;
    ImGui::Text("%s has changed on disk, and has unsaved edits here.", file.Name().c_str());
    ImGui::Spacing();
    if (ImGui::Button("Reload")) {
        ImGui::CloseCurrentPopup();
        Reload(file, m_changedOnDiskAt);
        m_changedOnDisk = -1;
    }
    ImGui::SameLine();
    if (ImGui::Button("Keep mine")) {
        ImGui::CloseCurrentPopup();
        file.written = m_changedOnDiskAt;
        m_changedOnDisk = -1;
    }
    ImGui::EndPopup();
}

std::string Editor::SceneName() const {
    if (scenePath.empty()) return "Untitled scene";
    return Temporary() ? "Untitled scene (temporary)" : std::filesystem::path(scenePath).filename().string();
}

void Editor::MarkSceneSaved() {
    m_savedRevision = m_revision;
    m_exportChanged = false;
}

SceneFile Editor::ToSceneFile() const {
    constexpr float kDegrees = 180.0f / kPi;
    SceneFile scene;
    for (const EditorObject& o : objects) {
        SceneFileObject out;
        out.type = o.kind;
        out.name = o.name;
        out.position = o.position;
        out.rotation = o.rotation;
        out.scale = o.scale;
        out.light = o.light;
        if (o.IsShape()) {
            const SlimeFile& file = files[o.file];
            out.file = file.path;
            out.params = o.params;
            out.slots = o.slots;
            // A bool Param (a checkbox) is written as true or false.
            if (file.shape)
                for (const auto& [field, type] : file.shape->ParamTypes())
                    if (type == "uint" && o.params.contains(field)) out.bools.insert(field);
        }
        scene.objects.push_back(std::move(out));
    }
    scene.selected = selected;
    scene.environment = environment;
    scene.camera = SceneFileCamera{orbit.target, orbit.distance, orbit.yaw * kDegrees, orbit.pitch * kDegrees, orbit.fovDegrees};
    scene.exportScene = exportScene;
    scene.exportSettings = exportSettings;
    scene.exportOptions = exportOptions;
    return scene;
}

bool Editor::SaveScene(bool choose) {
    std::string path = scenePath;
    if (choose || Temporary() || path.empty()) path = AskFile(true, FileKind::Scene);
    if (path.empty()) return false;
    if (Temporary() && !MoveTemporaryScene(path)) return false;
    if (!WriteSceneFile(path, ToSceneFile())) {
        message = path + ": cannot write the file";
        return false;
    }
    scenePath = std::filesystem::absolute(path).string();
    m_sceneWritten = WrittenAt(scenePath);
    MarkSceneSaved();
    return true;
}

bool Editor::MoveTemporaryScene(const std::string& path) {
    namespace fs = std::filesystem;
    fs::path from = fs::path(scenePath).parent_path(), to = fs::path(path).parent_path();
    if (Inside(to, from) || to.lexically_normal() == from.lexically_normal()) {
        message = "Choose a folder outside the temporary scene's, " + from.string();
        return false;
    }
    std::error_code error;
    std::vector<fs::path> entries;
    for (const fs::directory_entry& entry : fs::directory_iterator(from, error)) {
        if (entry.path().filename() == fs::path(scenePath).filename()) continue;  // written anew there
        if (fs::exists(to / entry.path().filename())) {
            message = (to / entry.path().filename()).string() + " already exists: save the scene in an empty folder";
            return false;
        }
        entries.push_back(entry.path());
    }
    if (error) {
        message = from.string() + ": cannot read the folder";
        return false;
    }
    for (const fs::path& entry : entries) {
        fs::path target = to / entry.filename();
        fs::rename(entry, target, error);
        if (error) {  // another drive: copied, then removed
            error.clear();
            fs::copy(entry, target, fs::copy_options::recursive, error);
            if (!error) fs::remove_all(entry, error);
        }
        if (error) {
            message = std::format("{}: cannot move it to {} ({}); what was moved is there", entry.string(), to.string(), error.message());
            return false;
        }
    }
    fs::remove_all(from, error);
    for (SlimeFile& file : files) {
        if (!Inside(file.path, from)) continue;
        file.path = (to / fs::path(file.path).lexically_normal().lexically_relative(from.lexically_normal())).string();
        file.written = WrittenAt(file.path);
        file.stale = true;
        file.editedAt = -kEvaluateDelay;
    }
    return true;
}

void Editor::NewTemporaryScene() {
    namespace fs = std::filesystem;
    RemoveIfEmpty();
    ClearScene();
    auto now = std::chrono::zoned_time{std::chrono::current_zone(), std::chrono::floor<std::chrono::seconds>(std::chrono::system_clock::now())};
    std::string stem = std::format("untitled-{:%Y-%m-%d-%H%M%S}", now);
    fs::path folder = TemporaryScenes() / stem;
    for (int n = 2; fs::exists(folder); ++n) folder = TemporaryScenes() / std::format("{}-{}", stem, n);
    std::error_code error;
    fs::create_directories(folder / "shapes", error);
    std::string path = (folder / "scene.json").string();
    if (error || !WriteSceneFile(path, ToSceneFile())) {
        message = folder.string() + ": cannot make the temporary scene there";
        return;
    }
    scenePath = path;
    m_sceneWritten = WrittenAt(scenePath);
}

void Editor::RemoveIfEmpty() {
    if (!Temporary() || !objects.empty()) return;
    namespace fs = std::filesystem;
    fs::path folder = fs::path(scenePath).parent_path();
    std::error_code error;
    for (const fs::directory_entry& entry : fs::recursive_directory_iterator(folder, error))
        if (!entry.is_directory() && entry.path() != fs::path(scenePath)) return;
    if (!error) fs::remove_all(folder, error);
}

void Editor::AutoSave(float time) {
    if (Editing()) m_editingAt = time;
    if (scenePath.empty() || !SceneDirty() || Editing() || time - m_editingAt < kAutoSaveDelay) return;
    std::filesystem::file_time_type now = WrittenAt(scenePath);
    if (now != m_sceneWritten && now != std::filesystem::file_time_type{}) return;
    if (!WriteSceneFile(scenePath, ToSceneFile())) {
        message = scenePath + ": cannot write the file";
        m_editingAt = time + 5.0f;  // tried again in a while
        return;
    }
    m_sceneWritten = WrittenAt(scenePath);
    MarkSceneSaved();
}

void Editor::Publish() {
    if (scenePath == m_published) return;
    std::error_code error;
    std::filesystem::create_directories(OpenEditors(), error);
    if (WriteText(OpenEditorFile(GetCurrentProcessId()).string(), scenePath)) m_published = scenePath;
}

void Editor::ClearScene() {
    objects.clear();
    environment.reset();
    files.clear();
    selected = -1;
    m_undo.clear();
    m_redo.clear();
    m_revision = ++m_lastRevision;
    MarkSceneSaved();
    scenePath.clear();
    m_renaming = 0;
    exported = {};
    showPreview = false;
    exportMessage.clear();
    rebuild = true;
}

void Editor::ReloadScene(float time) {
    Orbit kept = orbit;
    int keptSelected = selected;
    std::string path = scenePath;
    if (!LoadScene(path, time, true)) return;
    orbit = kept;
    m_framePending = false;
    if (keptSelected < (int)objects.size()) selected = keptSelected;
}

bool Editor::LoadScene(const std::string& path, float time, bool reload) {
    std::vector<std::string> warnings;
    SceneFile scene;
    try {
        scene = ReadSceneFile(path, warnings);
    } catch (const SceneFileError& error) {
        message = error.what();
        return false;
    }
    if (reload) {
        Remember();
        objects.clear();
        environment.reset();
        m_renaming = 0;
        rebuild = true;
        MarkSceneSaved();  // what the file has
    } else {
        ClearScene();
    }
    scenePath = std::filesystem::absolute(path).string();
    m_sceneWritten = WrittenAt(scenePath);
    for (const SceneFileObject& in : scene.objects) {
        EditorObject o;
        o.id = m_nextId++;
        o.name = in.name;
        o.kind = in.type;
        o.position = in.position;
        o.rotation = in.rotation;
        o.scale = in.scale;
        o.light = in.light;
        if (!o.IsShape()) {
            objects.push_back(std::move(o));
            continue;
        }
        size_t file = (size_t)OpenFile(in.file, time, true);
        o.file = file;
        o.params = in.params;
        o.slots = in.slots;
        if (const std::optional<Shape>& shape = files[file].shape) {
            for (auto it = o.params.begin(); it != o.params.end();) {
                auto standard = shape->ParamDefaults().find(it->first);
                if (standard == shape->ParamDefaults().end())
                    warnings.push_back(std::format("{}: {} has no Param {}; left out", o.name, files[file].Name(), it->first));
                else if (standard->second.count != it->second.count)
                    warnings.push_back(std::format("{}: {} is {} numbers, not {}; left out", o.name, it->first, standard->second.count, it->second.count));
                else {
                    ++it;
                    continue;
                }
                it = o.params.erase(it);
            }
        }
        objects.push_back(std::move(o));
    }
    selected = scene.selected;
    if (scene.camera) {
        orbit.target = scene.camera->target;
        orbit.distance = std::clamp(scene.camera->distance, 0.05f, 500.0f);
        orbit.yaw = Radians(scene.camera->yaw);
        orbit.pitch = Radians(std::clamp(scene.camera->pitch, -89.0f, 89.0f));
        orbit.fovDegrees = scene.camera->fov;
        m_framePending = false;
    } else {
        m_framePending = true;
    }
    environment = scene.environment;
    exportScene = scene.exportScene;
    exportSettings = scene.exportSettings;
    exportOptions = scene.exportOptions;
    for (const SlimeFile& file : files)
        if (!file.error.empty()) warnings.push_back(file.error);
    message.clear();
    for (const std::string& warning : warnings) message += (message.empty() ? "" : "\n") + SceneName() + ": " + warning;
    return true;
}
