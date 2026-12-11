// The editor's core: its Objects and files, evaluating them, undo, the Scene handed to the engine, and each frame.

#include "Editor.h"

void Editor::Remember() {
    m_undo.push_back({objects, selected, m_revision});
    if (m_undo.size() > 200) m_undo.erase(m_undo.begin());
    m_redo.clear();
    m_revision = ++m_lastRevision;
}

int Editor::OpenFile(const std::string& path, float time, bool missing) {
    std::string absolute = std::filesystem::absolute(path).string();
    for (size_t i = 0; i < files.size(); ++i)
        if (files[i].path == absolute) return (int)i;
    std::error_code error;
    bool readable = std::filesystem::is_regular_file(absolute, error);
    if (!readable && !missing) {
        message = absolute + ": cannot read the file";
        return -1;
    }
    SlimeFile file;
    file.path = absolute;
    file.editor = NewTextEditor();
    file.written = WrittenAt(absolute);
    file.editor->SetText(ReadText(absolute));
    // The text as the editor holds it (its line ends) is the saved text: saving writes it.
    file.text = file.saved = file.editor->GetText();
    files.push_back(std::move(file));
    if (readable) {
        Evaluate(files.back(), time);
    } else {
        files.back().error = files.back().Name() + ": cannot read the file";
        files.back().editedAt = time;
    }
    return (int)files.size() - 1;
}

std::unique_ptr<TextEditor> Editor::NewTextEditor() {
    auto editor = std::make_unique<TextEditor>();
    editor->SetLanguageDefinition(SlimeLanguage());
    // The line the cursor is on shows only while the text editor has the keyboard: selecting an Object leaves no line
    // marked.
    TextEditor::Palette palette = TextEditor::GetDarkPalette();
    palette[(int)TextEditor::PaletteIndex::CurrentLineFillInactive] = 0;
    palette[(int)TextEditor::PaletteIndex::CurrentLineEdge] = 0;
    editor->SetPalette(palette);
    editor->SetShowWhitespaces(false);
    editor->SetTabSize(2);
    return editor;
}

void Editor::AddObject(size_t file, float3 position) {
    Remember();
    EditorObject o;
    o.id = m_nextId++;
    o.file = file;
    o.name = std::filesystem::path(files[file].path).stem().string();
    int same = 0;
    for (const EditorObject& other : objects)
        if (other.IsShape() && other.file == file) ++same;
    if (same) o.name += " " + std::to_string(same + 1);
    o.position = position;
    objects.push_back(std::move(o));
    selected = (int)objects.size() - 1;
    rebuild = true;
}

void Editor::RemoveSelected() {
    if (selected < 0) return;
    Remember();
    objects.erase(objects.begin() + selected);
    selected = objects.empty() ? -1 : std::min(selected, (int)objects.size() - 1);
    rebuild = true;
}

void Editor::Evaluate(SlimeFile& file, float time) {
    file.stale = false;
    file.editedAt = time;
    file.material = IsMaterialFile(file.path);
    try {
        if (file.material) {
            // Checked as it is typed; the scene reads the file from disk, so the edit shows once saved.
            MaterialFromText(file.path, file.text, &file.warnings);
        } else {
            file.shape = Shape::FromSlimeText(file.path, file.text, &file.warnings);
            rebuild = true;
        }
        file.error.clear();
        file.errorLine = file.errorColumn = 0;
        file.editor->SetErrorMarkers({});
    } catch (const ShapeError& error) {
        file.error = error.what();
        file.errorLine = error.line;
        file.errorColumn = error.column;
        TextEditor::ErrorMarkers markers;
        if (error.line > 0) markers[(int)error.line] = error.what();
        file.editor->SetErrorMarkers(markers);
    }
}

bool Editor::Save(SlimeFile& file) {
    if (!WriteText(file.path, file.text)) {
        message = file.path + ": cannot write the file";
        return false;
    }
    file.written = WrittenAt(file.path);
    file.saved = file.text;
    return true;
}

void Editor::PreviewFrom(std::vector<PreviewSide> sides, uint32_t framesPerSide, std::optional<float3> target, std::optional<float> extent, uint32_t view, bool orthographic, bool alongAxes) {
    preview = true;
    m_framePending = true;  // framed whole, even when a scene file has a camera
    m_previewSides = std::move(sides);
    m_framesPerSide = std::max(framesPerSide, 1u);
    m_previewTarget = target;
    m_previewView = view;
    m_orthographic = orthographic;
    m_previewExtent = extent;
    m_alongAxes = alongAxes;
}

bool Editor::Timed(const Shape& shape) {
    const auto& types = shape.ParamTypes();
    return std::any_of(types.begin(), types.end(), [](const auto& t) { return t.first == "time" && t.second == "float"; });
}

ShapeParams Editor::ValuesOf(const EditorObject& o, const Shape& shape) const {
    ShapeParams values = shape.ParamDefaults();
    for (auto& [field, value] : values) {
        auto set = o.params.find(field);
        if (set != o.params.end() && set->second.count == value.count) value = set->second;
    }
    if (Timed(shape)) values["time"] = clock;
    return values;
}

std::string Editor::SceneFolder() const { return scenePath.empty() ? std::string() : std::filesystem::path(scenePath).parent_path().string(); }

int Editor::BuiltIndex(uint32_t id) const {
    std::string tag = Tag(id);
    for (size_t i = 0; i < built.objects.size(); ++i)
        if (built.objects[i].name == tag) return (int)i;
    return -1;
}

std::map<std::string, ShapeParams, std::less<>> Editor::SlotParamsOf(const EditorObject& o) {
    std::map<std::string, ShapeParams, std::less<>> values;
    for (const auto& [slot, s] : o.slots)
        if (!s.params.empty()) values[slot] = s.params;
    return values;
}

Scene Editor::BuildScene() {
    Scene scene;
    scene.folder = SceneFolder();
    // On black, with neither fog nor haze over it; the sky still lights it. A scene file's environment in its place.
    scene.environment.background = float3{0, 0, 0};
    scene.environment.fogDensity = 0.0f;
    if (environment) {
        scene.environment.sky = environment->sky;
        scene.environment.skyIntensity = environment->intensity;
        scene.environment.background = environment->background;
        scene.environment.sunThreshold = environment->sunThreshold;
    }
    for (const EditorObject& o : objects) {
        if (!o.IsShape() || !files[o.file].shape) continue;
        const SlimeFile& file = files[o.file];
        // The slots the Object binds that the shape still paints: one it no longer does keeps its binding, unused.
        const std::vector<std::string>& painted = file.shape->MaterialSlots();
        auto paints = [&](const std::string& slot) { return std::find(painted.begin(), painted.end(), slot) != painted.end(); };
        MaterialNames materials;
        for (const auto& [slot, s] : o.slots)
            if (!s.material.empty() && paints(slot)) materials.byName.emplace(slot, MaterialRef(s.material));
        Object object(Tag(o.id), *file.shape, ValuesOf(o, *file.shape), materials);
        for (auto& [slot, values] : SlotParamsOf(o))
            if (paints(slot)) object.slotParams[slot] = std::move(values);
        object.dynamic = true;
        object.local = TransformOf(o);
        try {
            scene.Add(object);
        } catch (const ShapeError& error) {
            message = error.what();
            // Its values for a Param its material lacks left out, it shows; a material file that does not compile, not.
            object.slotParams.clear();
            try {
                scene.Add(object);
            } catch (const ShapeError&) {
            }
        }
    }
    scene.lights = SceneLights();
    scene.AddCamera(orbit.ToCamera().position, orbit.target);
    // What the scene reads of materials, as it is on disk now (CheckDisk).
    m_materialTimes.clear();
    for (const std::string& path : scene.MaterialPaths()) m_materialTimes[path] = WrittenAt(path);
    built = scene;
    return scene;
}

std::vector<Light> Editor::SceneLights() const {
    std::vector<Light> lights;
    for (const EditorObject& o : objects)
        if (o.kind == SceneObjectType::Light) lights.push_back(LightOf(o));
    return lights;
}

void Editor::Sync(Frame& frame) {
    std::map<std::string, const EditorObject*, std::less<>> byTag;
    for (const EditorObject& o : objects)
        if (o.IsShape()) byTag[Tag(o.id)] = &o;
    for (Object& object : frame.scene.objects) {
        auto it = byTag.find(object.name);
        // Removed in the editor, and still in the scene until the next one compiles.
        if (it == byTag.end()) {
            object.visible = false;
            continue;
        }
        const EditorObject& o = *it->second;
        object.visible = true;
        object.local = TransformOf(o);
        // Every value as the file has it now, its defaults too, which an edit may have changed: for the fields
        // the shape the engine has takes, as it may be a compile behind.
        const SlimeFile& file = files[o.file];
        if (!object.shape || !file.shape) continue;
        ShapeParams values = ValuesOf(o, *file.shape);
        for (auto& [field, value] : object.params) {
            auto now = values.find(field);
            if (now != values.end() && now->second.count == value.count) value = now->second;
        }
        // The slots' values, for the slots the engine's shape paints and the values its materials take.
        std::map<std::string, ShapeParams, std::less<>> slotValues;
        const std::vector<std::string>& painted = object.shape->MaterialSlots();
        for (auto& [slot, own] : SlotParamsOf(o)) {
            size_t k = std::find(painted.begin(), painted.end(), slot) - painted.begin();
            if (k >= object.materials.size() || object.materials[k] >= frame.scene.materials.size()) continue;
            const ShapeParams& defaults = frame.scene.materials[object.materials[k]].paramDefaults;
            for (auto& [field, value] : own)
                if (auto standard = defaults.find(field); standard != defaults.end() && standard->second.count == value.count) slotValues[slot][field] = value;
        }
        object.slotParams = std::move(slotValues);
    }
    // The lights as they are now: moved, recolored or dimmed in place (a light added or removed rebuilds).
    frame.scene.lights = SceneLights();
    // A scene with no Object would have no shapes to compile: the last one stays, its Objects hidden.
    bool any = std::any_of(objects.begin(), objects.end(), [&](const EditorObject& o) { return o.IsShape() && files[o.file].shape.has_value(); });
    if (rebuild && any) frame.Rebuild(BuildScene());
    rebuild = false;
}

void Editor::Update(Frame& frame) {
    if (preview) {
        if (m_orthographic) orbit.fovDegrees = kOrthographicFov;
        FrameAll(frame);
        size_t side = std::min<size_t>(m_previewFrame / m_framesPerSide, m_previewSides.size() - 1);
        orbit.yaw = Radians(m_previewSides[side].yaw);
        orbit.pitch = Radians(m_previewSides[side].pitch);
        if (m_previewFrame % m_framesPerSide == m_framesPerSide - 1) frame.capture = m_previewSides[side].path;
        ++m_previewFrame;
        frame.camera = orbit.ToCamera();
        // The orbit's own angles, which ToCamera finds again from its direction but for straight up or down (top and
        // bottom), where that direction has no yaw: from the top, the front is at the bottom of the image.
        frame.camera.yaw = orbit.yaw;
        frame.camera.pitch = -orbit.pitch;
        frame.view = m_previewView;
        Sync(frame);
        return;
    }
    // The files changed on disk, and the ones edited a moment ago, made shapes.
    CheckDisk(frame.time);
    for (SlimeFile& file : files)
        if (file.stale && frame.time - file.editedAt >= kEvaluateDelay) Evaluate(file, frame.time);
    if (playing) clock += frame.dt;

    // The answer to last frame's click: the Object under it, or none.
    if (frame.picked) {
        selected = -1;
        if (*frame.picked >= 0 && *frame.picked < (int32_t)frame.scene.objects.size()) {
            const std::string& tag = frame.scene.objects[*frame.picked].name;
            for (int i = 0; i < (int)objects.size(); ++i)
                if (Tag(objects[i].id) == tag) selected = i;
        }
    }

    ImGuiIO& io = ImGui::GetIO();
    if (!io.WantCaptureKeyboard && !frame.input.looking) {  // captured, WASD moves the camera
        if (ImGui::IsKeyPressed(ImGuiKey_F)) FrameSelected();
        if (ImGui::IsKeyPressed(ImGuiKey_W)) gizmo.mode = Gizmo::Mode::Translate;
        if (ImGui::IsKeyPressed(ImGuiKey_E)) gizmo.mode = Gizmo::Mode::Rotate;
        if (ImGui::IsKeyPressed(ImGuiKey_Space)) gizmo.local = !gizmo.local;
        if (io.KeyCtrl && ImGui::IsKeyPressed(ImGuiKey_Z)) Undo();
        if (io.KeyCtrl && ImGui::IsKeyPressed(ImGuiKey_Y)) Redo();
    }
    if (io.KeyCtrl && !io.KeyShift && ImGui::IsKeyPressed(ImGuiKey_S, false)) SaveSelected();
    if (io.KeyCtrl && io.KeyShift && ImGui::IsKeyPressed(ImGuiKey_S, false)) SaveScene(false);
    if (io.KeyCtrl && !io.WantCaptureKeyboard && ImGui::IsKeyPressed(ImGuiKey_D, false)) CopySelected();
    if (frame.closeRequested) Ask(Pending::Quit, frame.time);

    MenuBar(frame);
    UnsavedDialog(frame.time);
    ChangedOnDiskDialog();
    SceneWindow(frame);
    FileWindow(frame);
    Splitter();
    SideSplitter();
    ViewWindow(frame);
    ExportWindow();
    CompileStatus(frame);
    AutoSave(frame.time);
    Publish();
    Viewport(frame);
    Sync(frame);
    if (m_quit) frame.close = true;
}

void Editor::Step(std::vector<Snapshot>& from, std::vector<Snapshot>& to) {
    if (from.empty()) return;
    to.push_back({objects, selected, m_revision});
    Snapshot back = std::move(from.back());
    from.pop_back();
    m_revision = back.revision;
    bool same = back.objects.size() == objects.size();
    for (size_t i = 0; same && i < objects.size(); ++i) same = back.objects[i].id == objects[i].id;
    objects = std::move(back.objects);
    selected = std::min(back.selected, (int)objects.size() - 1);
    if (!same) rebuild = true;
}
