#include "Headless.h"

#include "Editor.h"

#include "slime/Evaluator.h"

#include <wincodec.h>
#include <wrl/client.h>

// Writes path's mesh to glb, with no window: its slots' materials as their names find them. Returns the process's exit code.
// --info prints a table: a name, then its value, one to a row; a value of several lines takes a row each, its name on
// the first.
void Row(const char* name, const std::string& value) { printf("%-16s%s\n", name, value.c_str()); }
void Rows(const char* name, const std::vector<std::string>& values) {
    if (values.empty()) Row(name, "none");
    for (size_t i = 0; i < values.size(); ++i) Row(i == 0 ? name : "", values[i]);
}

std::vector<std::string> SlotLines(const Scene& scene, const std::vector<std::string>& names, bool guessedOnly) {
    std::vector<std::string> lines;
    for (size_t i = 0; i < scene.objects.size() && i < names.size(); ++i) {
        const Object& object = scene.objects[i];
        if (!object.shape) continue;
        const std::vector<std::string>& slots = object.shape->MaterialSlots();
        for (size_t k = 0; k < slots.size() && k < object.materials.size(); ++k) {
            if (slots[k] == "default" && !object.shape->PaintsFallback()) continue;
            const Material& m = scene.materials[object.materials[k]];
            if (guessedOnly && !m.guessed) continue;
            std::string what = m.guessed ? std::format("guessed {} (no material file {}.slime)", m.name, slime::MaterialFileStem(slots[k]))
                                         : std::format("\"{}\"", m.file.empty() ? m.name : m.file);
            lines.push_back(std::format("{}: @{} {}", names[i], slots[k], what));
        }
        for (const std::string& unused : scene.UnusedSlotParams(object))
            if (!guessedOnly) lines.push_back(std::format("{}: {} is not a Param of its slot's material", names[i], unused));
    }
    return lines;
}

// --info: a scene file's facts, for an agent to find its way, its Objects being in the file itself: where it and its
// parts are, how many Objects of each kind, the files' errors and warnings, each slot's material (and which are
// guessed), and the .slime files in its folder that no Object uses yet.
void PrintScene(const std::string& path) {
    namespace fs = std::filesystem;
    Row("Scene path", std::format("\"{}\"", fs::absolute(path).string()));
    Editor editor;
    if (!editor.LoadScene(path, 0.0f)) {
        Row("Error", editor.message);
        return;
    }
    fs::path folder = fs::path(editor.scenePath).parent_path();
    Row("Temporary", editor.Temporary() ? "yes: saving it moves its folder, and these paths stop working; run --info again" : "no");
    Row("Shapes folder", std::format("\"{}\"", (folder / "shapes").string()));
    size_t lights = 0;
    for (const EditorObject& o : editor.objects)
        if (!o.IsShape()) ++lights;
    Row("Objects", std::to_string(editor.objects.size()));
    Row("Shapes", std::to_string(editor.objects.size() - lights));
    Row("Lights", std::to_string(lights));
    Row("Shape files", std::to_string(editor.files.size()));
    auto shown = [&](const std::string& file) {
        fs::path relative = fs::path(file).lexically_relative(folder);
        return (relative.empty() || *relative.begin() == ".." ? fs::path(file) : relative).generic_string();
    };
    std::vector<std::string> errors, warnings, unused;
    for (const SlimeFile& file : editor.files) {
        if (!file.error.empty()) errors.push_back(file.error);
        for (const std::string& warning : file.warnings) warnings.push_back(shown(file.path) + ": " + warning);
    }
    // What reading the scene warned of, but the files' errors.
    std::istringstream lines(editor.message);
    for (std::string line; std::getline(lines, line);)
        if (std::none_of(editor.files.begin(), editor.files.end(), [&](const SlimeFile& f) { return !f.error.empty() && line.ends_with(f.error); }))
            warnings.push_back(line);
    std::error_code error;
    for (const fs::directory_entry& entry : fs::recursive_directory_iterator(folder, error)) {
        if (entry.path().extension() != ".slime" || IsMaterialFile(entry.path().string())) continue;
        fs::path absolute = fs::absolute(entry.path()).lexically_normal();
        if (std::none_of(editor.files.begin(), editor.files.end(), [&](const SlimeFile& f) { return fs::path(f.path).lexically_normal() == absolute; }))
            unused.push_back(shown(absolute.string()));
    }
    // Each slot's material, as the editor binds it: an agent writes or binds the guessed ones.
    std::string messageBefore = editor.message;
    editor.message.clear();
    Scene scene = editor.BuildScene();
    if (!editor.message.empty()) errors.push_back(editor.message);
    editor.message = messageBefore;
    std::vector<std::string> names;
    for (const Object& object : scene.objects)
        for (const EditorObject& o : editor.objects)
            if (Tag(o.id) == object.name) names.push_back(o.name);
    Row("Materials", std::format("\"{}\"", (folder / "materials").string()));
    Rows("Errors", errors);
    Rows("Warnings", warnings);
    Rows("Slots", SlotLines(scene, names, false));
    Rows("Unused files", unused);
}

// --info: the scene file named, or with none the scene of each editor running, a blank line between them; a file under
// OpenEditors() whose process has ended is removed.
int PrintInfo(const std::string& sceneFile) {
    Row("Program", std::format("\"{}\"", ProgramPath()));
    if (!sceneFile.empty()) {
        PrintScene(sceneFile);
        return 0;
    }
    size_t running = 0;
    std::error_code error;
    for (const std::filesystem::directory_entry& entry : std::filesystem::directory_iterator(OpenEditors(), error)) {
        DWORD process = (DWORD)strtoul(entry.path().stem().string().c_str(), nullptr, 10);
        if (process == 0 || !Running(process)) {
            std::filesystem::remove(entry.path(), error);
            continue;
        }
        printf("\n");
        Row("Process id", std::to_string(process));
        PrintScene(ReadText(entry.path().string()));
        ++running;
    }
    if (running == 0) Row("Editors", "none running: ask the user to open the Slime editor, or name a scene: --info scene.json");
    return 0;
}

int ExportFile(const std::string& path, const std::string& glb, float voxel, float keep, uint32_t triangles) {
    std::vector<std::string> warnings;
    try {
        Shape shape = Shape::FromSlimeText(std::filesystem::absolute(path).string(), ReadText(path), &warnings);
        for (const std::string& w : warnings) fprintf(stderr, "%s\n", w.c_str());
        // Its slots' materials, as a scene binds them by name.
        Scene scene;
        uint32_t added = scene.Add(Object(path, shape, MaterialNames{}));
        std::vector<Material> materials;
        for (uint32_t id : scene.objects[added].materials) materials.push_back(scene.materials[id]);
        ExportItem item = {std::filesystem::path(path).stem().string(), shape, shape.ParamDefaults(), Transform{}, std::move(materials)};
        MeshSettings settings;
        settings.voxel = voxel;
        ExportOptions options;
        options.keep = keep;
        options.triangles = triangles;
        ExportResult result = Export({item}, settings, glb, [](float done) { printf("\rMeshing %3.0f%%", done * 100.0f); }, options);
        printf("\n");
        if (!result.error.empty()) {
            fprintf(stderr, "%s\n", result.error.c_str());
            return 1;
        }
        printf("%s: %zu triangles\n", glb.c_str(), result.triangles);
        return 0;
    } catch (const ShapeError& error) {
        fprintf(stderr, "%s\n", error.what());
        return 1;
    }
}

// Writes a scene file's Objects to glb, with no window, at the scene's export settings or the ones given: the slots'
// materials as the scene binds them. Returns the process's exit code.
int ExportScene(const std::string& path, const std::string& glb, std::optional<float> voxel, std::optional<float> keep,
                std::optional<uint32_t> triangles) {
    Editor editor;
    if (!editor.LoadScene(path, 0.0f)) {
        fprintf(stderr, "%s\n", editor.message.c_str());
        return 1;
    }
    if (!editor.message.empty()) fprintf(stderr, "%s\n", editor.message.c_str());
    editor.exportScene = true;
    if (voxel) editor.exportSettings.voxel = *voxel;
    if (keep) editor.exportOptions.keep = *keep;
    if (triangles) editor.exportOptions.triangles = *triangles;
    editor.BuildScene();
    std::vector<ExportItem> items = editor.ExportItems();
    if (items.empty()) {
        fprintf(stderr, "%s: no Object has compiled\n", path.c_str());
        return 1;
    }
    ExportResult result = Export(items, editor.exportSettings, glb, [](float done) { printf("\rMeshing %3.0f%%", done * 100.0f); }, editor.exportOptions);
    printf("\n");
    if (!result.error.empty()) {
        fprintf(stderr, "%s\n", result.error.c_str());
        return 1;
    }
    printf("%s: %zu Objects, %zu triangles\n", glb.c_str(), items.size(), result.triangles);
    return 0;
}

// The .bmp at from written as a .png at to, by the Windows Imaging Component; false, and to left as it was, when it fails.
bool SavePng(const std::filesystem::path& from, const std::filesystem::path& to) {
    bool com = SUCCEEDED(CoInitializeEx(nullptr, COINIT_MULTITHREADED));
    bool ok = false;
    {
        Microsoft::WRL::ComPtr<IWICImagingFactory> factory;
        Microsoft::WRL::ComPtr<IWICBitmapDecoder> decoder;
        Microsoft::WRL::ComPtr<IWICBitmapFrameDecode> source;
        Microsoft::WRL::ComPtr<IWICStream> stream;
        Microsoft::WRL::ComPtr<IWICBitmapEncoder> encoder;
        Microsoft::WRL::ComPtr<IWICBitmapFrameEncode> frame;
        std::filesystem::path temp = to;
        temp += ".part";
        ok = SUCCEEDED(CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&factory))) &&
             SUCCEEDED(factory->CreateDecoderFromFilename(from.c_str(), nullptr, GENERIC_READ, WICDecodeMetadataCacheOnDemand, &decoder)) &&
             SUCCEEDED(decoder->GetFrame(0, &source)) && SUCCEEDED(factory->CreateStream(&stream)) &&
             SUCCEEDED(stream->InitializeFromFilename(temp.c_str(), GENERIC_WRITE)) &&
             SUCCEEDED(factory->CreateEncoder(GUID_ContainerFormatPng, nullptr, &encoder)) &&
             SUCCEEDED(encoder->Initialize(stream.Get(), WICBitmapEncoderNoCache)) && SUCCEEDED(encoder->CreateNewFrame(&frame, nullptr)) &&
             SUCCEEDED(frame->Initialize(nullptr)) && SUCCEEDED(frame->WriteSource(source.Get(), nullptr)) && SUCCEEDED(frame->Commit()) &&
             SUCCEEDED(encoder->Commit());
        frame.Reset();
        encoder.Reset();
        stream.Reset();
        std::error_code error;
        if (ok) std::filesystem::rename(temp, to, error);
        if (!ok || error) std::filesystem::remove(temp, error);
        ok = ok && !error;
    }
    if (com) CoUninitialize();
    return ok;
}

// A comma-separated list of angles in degrees, as --yaw and --pitch take them: 0,90,180.
