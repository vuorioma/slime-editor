// The Slime editor (README.md): the command line, then the editor's window or a run with no window (Headless.h).

#include "Editor.h"
#include "Headless.h"

static std::vector<float> Angles(const char* text) {
    std::vector<float> angles;
    for (const char* at = text; *at;) {
        char* end = nullptr;
        float angle = strtof(at, &end);
        if (end == at) return {};
        angles.push_back(angle);
        at = *end == ',' ? end + 1 : end;
        if (*end && *end != ',') return {};
    }
    return angles;
}

// A view's name for --mode: the view menu's, in lower case with dashes for spaces ("material-ids").
std::string ModeName(uint32_t view) {
    std::string name = ViewName(view);
    for (char& c : name) c = c == ' ' ? '-' : (char)std::tolower((unsigned char)c);
    return name;
}

// Every --mode, as the usage lists them: preview and rendered first, as the view menu has them.
std::string PreviewModes() {
    std::string modes = ModeName(kViewPreview) + "|" + ModeName(kViewLit);
    for (uint32_t i = 0; i < kViewCount; ++i)
        if (i != kViewPreview && i != kViewLit) modes += "|" + ModeName(i);
    return modes;
}

int main(int argc, char** argv) {
    // The first .slime file on the command line, if any, and the first scene file (.json), if any.
    std::string first, sceneFile, glb, preview;
    bool info = false;
    std::optional<float> voxel, keep;
    std::optional<uint32_t> triangles;
    std::vector<float> yaws = {35.0f}, pitches = {25.0f};
    uint32_t framesPerSide = 30;
    std::optional<float3> target;
    std::optional<float> extent;
    std::string mode = "rendered", from, projection = "perspective";
    // Anything else on the command line is an error, not ignored: a mistyped --preview would otherwise open the editor's
    // window on a new scene, as agents checking their work found.
    static const char* const kValued[] = {"--export", "--voxel", "--keep",  "--triangles", "--preview",    "--yaw",   "--pitch",
                                          "--target", "--frames", "--mode", "--from",      "--projection", "--extent"};
    for (int i = 1; i < argc; ++i) {
        bool valued = AppOptionValues(argv[i]) == 1 ||
                      std::any_of(std::begin(kValued), std::end(kValued), [&](const char* name) { return strcmp(argv[i], name) == 0; });
        if (valued && i + 1 == argc) {
            fprintf(stderr, "%s: needs a value after it\n", argv[i]);
            return 2;
        }
        std::string extension = std::filesystem::path(argv[i]).extension().string();
        if (strcmp(argv[i], "--export") == 0) glb = argv[++i];
        else if (strcmp(argv[i], "--voxel") == 0) voxel = (float)atof(argv[++i]);
        else if (strcmp(argv[i], "--keep") == 0) keep = std::clamp((float)atof(argv[++i]), 0.01f, 1.0f);
        else if (strcmp(argv[i], "--triangles") == 0) triangles = (uint32_t)std::max(atoi(argv[++i]), 0);
        else if (strcmp(argv[i], "--preview") == 0) preview = argv[++i];
        else if (strcmp(argv[i], "--info") == 0) info = true;
        else if (strcmp(argv[i], "--yaw") == 0) yaws = Angles(argv[++i]);
        else if (strcmp(argv[i], "--pitch") == 0) pitches = Angles(argv[++i]);
        else if (strcmp(argv[i], "--target") == 0) {
            float3 t;
            if (sscanf_s(argv[++i], "%f,%f,%f", &t.x, &t.y, &t.z) != 3) {
                fprintf(stderr, "--target %s: three numbers, x,y,z\n", argv[i]);
                return 2;
            }
            target = t;
        } else if (strcmp(argv[i], "--distance") == 0) {
            fprintf(stderr, "--distance: replaced by --extent meters, the height the view covers at --target, in either projection\n");
            return 2;
        } else if (strcmp(argv[i], "--frames") == 0) framesPerSide = (uint32_t)std::max(atoi(argv[++i]), 1);
        else if (strcmp(argv[i], "--mode") == 0) mode = argv[++i];
        else if (strcmp(argv[i], "--from") == 0) from = argv[++i];
        else if (strcmp(argv[i], "--projection") == 0) projection = argv[++i];
        else if (strcmp(argv[i], "--extent") == 0) extent = std::max((float)atof(argv[++i]), 0.01f);
        else if (int values = AppOptionValues(argv[i]); values >= 0) i += values;
        else if (argv[i][0] == '-') {
            fprintf(stderr, "%s: not an option of the editor%s\n", argv[i], strchr(argv[i], '=') ? " (a value goes after a space, not '=')" : "");
            return 2;
        } else if (extension == ".slime" && first.empty()) first = argv[i];
        else if (extension == ".json" && sceneFile.empty()) sceneFile = argv[i];
        else {
            fprintf(stderr, "%s: not an option, nor the one .slime file or scene file (.json) the editor takes\n", argv[i]);
            return 2;
        }
    }
    if (info) return PrintInfo(sceneFile);
    if (!glb.empty()) {
        if (!sceneFile.empty()) return ExportScene(sceneFile, glb, voxel, keep, triangles);
        if (first.empty()) {
            fprintf(stderr, "usage: editor shape.slime|scene.json --export shape.glb [--voxel meters] [--triangles n] [--keep share]\n");
            return 2;
        }
        return ExportFile(first, glb, voxel.value_or(MeshSettings().voxel), keep.value_or(1.0f), triangles.value_or(ExportOptions().triangles));
    }
    std::string previewKind = std::filesystem::path(preview).extension().string();
    if (!preview.empty() && ((first.empty() && sceneFile.empty()) || (previewKind != ".bmp" && previewKind != ".png"))) {
        fprintf(stderr, "usage: editor shape.slime|scene.json --preview image.bmp|image.png [--yaw degrees] [--pitch degrees] "
                        "[--from front,back,left,right,top,bottom] [--projection perspective|orthographic] [--mode %s] "
                        "[--target x,y,z] [--extent meters] [--frames n] [--size WxH]\n",
                        PreviewModes().c_str());
        return 2;
    }
    // The view, by the name the editor's view menu gives it, in lower case with dashes for spaces.
    uint32_t view = kViewCount;
    for (uint32_t i = 0; i < kViewCount; ++i)
        if (ModeName(i) == mode) view = i;
    if (!preview.empty() && view == kViewCount) {
        fprintf(stderr, "--mode %s: not one of %s\n", mode.c_str(), PreviewModes().c_str());
        return 2;
    }
    bool orthographic = projection == "orthographic";
    if (!preview.empty() && !orthographic && projection != "perspective") {
        fprintf(stderr, "--projection %s: perspective or orthographic\n", projection.c_str());
        return 2;
    }
    // --from: sides by name, in place of --yaw and --pitch. Left is the shape's own, +X, as front is +Z.
    std::vector<std::string> fromNames;
    if (!from.empty()) {
        bool angles = false;
        for (int i = 1; i < argc; ++i) angles = angles || strcmp(argv[i], "--yaw") == 0 || strcmp(argv[i], "--pitch") == 0;
        if (angles) {
            fprintf(stderr, "--from: in place of --yaw and --pitch, not with them\n");
            return 2;
        }
        static const std::pair<const char*, std::pair<float, float>> kSides[] = {
            {"front", {0.0f, 0.0f}}, {"back", {180.0f, 0.0f}}, {"left", {90.0f, 0.0f}},
            {"right", {-90.0f, 0.0f}}, {"top", {0.0f, 90.0f}}, {"bottom", {0.0f, -90.0f}}};
        yaws.clear();
        pitches.clear();
        for (std::string_view rest = from; !rest.empty();) {
            size_t comma = rest.find(',');
            std::string_view name = rest.substr(0, comma);
            rest = comma == std::string_view::npos ? std::string_view() : rest.substr(comma + 1);
            auto side = std::find_if(std::begin(kSides), std::end(kSides), [&](const auto& s) { return name == s.first; });
            if (side == std::end(kSides)) {
                fprintf(stderr, "--from %s: not one of front, back, left, right, top, bottom\n", std::string(name).c_str());
                return 2;
            }
            fromNames.emplace_back(name);
            yaws.push_back(side->second.first);
            pitches.push_back(side->second.second);
        }
    }
    Editor editor;
    // A scene file named on the command line is the scene; one that cannot be read leaves it empty, and says why.
    if (!sceneFile.empty()) {
        if (!editor.LoadScene(sceneFile, 0.0f) && !preview.empty()) {
            fprintf(stderr, "%s\n", editor.message.c_str());
            return 1;
        }
        // Its warnings and the files that do not compile, which the preview draws without.
        if (!preview.empty() && !editor.message.empty()) fprintf(stderr, "%s\n", editor.message.c_str());
        editor.rebuild = false;
        first.clear();
    }
    // Else a new temporary scene, which the file named on the command line, if any, starts (written to the scene file a
    // second later); one that does not compile leaves it empty, and the Scene window adds to it.
    if (sceneFile.empty() && preview.empty()) editor.NewTemporaryScene();
    if (!first.empty()) {
        int file = editor.OpenFile(first, 0.0f);
        if (file >= 0 && editor.files[file].shape) {
            editor.AddObject((size_t)file, {0, 0, 0});
            editor.rebuild = false;
            if (!preview.empty()) editor.MarkSceneSaved();
        } else if (file >= 0) {
            editor.message = editor.files[file].error;
            if (!preview.empty()) {
                fprintf(stderr, "%s\n", editor.message.c_str());
                return 1;
            }
        }
    }
    Scene scene = editor.BuildScene();
    if (!preview.empty()) {
        // What a material file does not compile, and the slots whose names find no material file, so an agent writes them.
        if (!editor.message.empty()) fprintf(stderr, "%s\n", editor.message.c_str());
        std::vector<std::string> names;
        for (const Object& object : scene.objects)
            for (const EditorObject& o : editor.objects)
                if (Tag(o.id) == object.name) names.push_back(o.name);
        for (const std::string& line : SlotLines(scene, names, true)) fprintf(stderr, "%s\n", line.c_str());
    }
    AppSettings settings = {.title = "Slime editor", .width = 1536, .height = 1024, .captureMouse = false, .watchFiles = false,
                            .showCompiles = false, .confirmClose = preview.empty(), .stats = false,
                            .view = preview.empty() ? kViewPreview : view, .maxDistance = 200.0f, .haze = 0.0f};
    // Orthographic, the camera stands far off, and a hit's tolerance, a share of the distance, narrows with the lens to
    // stay about a pixel's footprint.
    if (!preview.empty() && orthographic) {
        settings.maxDistance = 1e6f;
        settings.hitEpsilon *= std::tan(Radians(0.5f * Editor::kOrthographicFov)) / std::tan(Radians(30.0f));
    }
    auto update = [&](Frame& frame) { editor.Update(frame); };
    if (preview.empty()) {
        int code = RunApp(argc, argv, scene, settings, update);
        std::error_code error;
        std::filesystem::remove(OpenEditorFile(GetCurrentProcessId()), error);
        return code;
    }

    // A preview is a scripted run in a hidden window: n frames a side, the last of each captured into a folder of its own,
    // then written where it was asked for.
    if (yaws.empty() || pitches.empty() || (yaws.size() > 1 && pitches.size() > 1 && yaws.size() != pitches.size())) {
        fprintf(stderr, "--yaw and --pitch: lists of angles, of the same length unless one has a single angle\n");
        return 2;
    }
    // One preview at a time on the machine: each takes gigabytes and the GPU the editor runs on, and several at once
    // (agents building parts side by side) ran out of both. Windows frees the mutex when its holder ends, even by a crash.
    HANDLE previewLock = CreateMutexW(nullptr, FALSE, L"Local\\SlimeEditorPreview");
    if (previewLock && WaitForSingleObject(previewLock, 0) == WAIT_TIMEOUT) {
        fprintf(stderr, "waiting for another preview to finish\n");
        WaitForSingleObject(previewLock, INFINITE);
    }
    std::filesystem::path folder = std::filesystem::temp_directory_path() / std::format("slime_preview_{}", GetCurrentProcessId());
    std::filesystem::remove_all(folder);
    std::filesystem::create_directories(folder);
    size_t count = std::max(yaws.size(), pitches.size());
    std::vector<Editor::PreviewSide> sides;
    std::vector<std::filesystem::path> outputs;
    for (size_t i = 0; i < count; ++i) {
        float yaw = yaws[yaws.size() == 1 ? 0 : i], pitch = pitches[pitches.size() == 1 ? 0 : i];
        sides.push_back({yaw, pitch, (folder / std::format("side_{}.bmp", i)).string()});
        std::filesystem::path output = preview;
        if (count > 1 && !fromNames.empty()) output.replace_filename(std::format("{}_{}{}", output.stem().string(), fromNames[i], previewKind));
        else if (count > 1) output.replace_filename(std::format("{}_{}_{}{}", output.stem().string(), yaw, pitch, previewKind));
        outputs.push_back(output);
    }
    editor.PreviewFrom(sides, framesPerSide, target, extent, view, orthographic, !fromNames.empty());
    // The command line, but the frames (every side's) and the preview's own options that take a value.
    std::vector<char*> args;
    for (int i = 0; i < argc; ++i) {
        if (strcmp(argv[i], "--frames") == 0 || strcmp(argv[i], "--projection") == 0 || strcmp(argv[i], "--mode") == 0 ||
            strcmp(argv[i], "--from") == 0 || strcmp(argv[i], "--extent") == 0) {
            ++i;
            continue;
        }
        args.push_back(argv[i]);
    }
    std::string total = std::to_string(framesPerSide * count);
    char hidden[] = "--hidden", framesFlag[] = "--frames";
    args.insert(args.end(), {hidden, framesFlag, total.data()});
    int code = RunApp((int)args.size(), args.data(), scene, settings, update);
    bool drawn = true;
    for (size_t i = 0; i < count; ++i) {
        std::error_code error;
        const std::filesystem::path& output = outputs[i];
        if (!std::filesystem::exists(sides[i].path)) {
            fprintf(stderr, "%s: no image was drawn\n", output.string().c_str());
            drawn = false;
            continue;
        }
        if (previewKind == ".png") {
            if (SavePng(sides[i].path, output.string())) printf("wrote %s\n", output.string().c_str());
            continue;
        }
        std::filesystem::copy_file(sides[i].path, output, std::filesystem::copy_options::overwrite_existing, error);
        if (!error) printf("wrote %s\n", output.string().c_str());
    }
    std::error_code error;
    std::filesystem::remove_all(folder, error);
    return code ? code : drawn ? 0 : 1;
}
