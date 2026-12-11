#include "Files.h"

#include "slime/Builtins.h"
#include "slime/Math.h"

#include <commdlg.h>

#include <algorithm>
#include <format>
#include <fstream>
#include <iterator>

const TextEditor::LanguageDefinition& SlimeLanguage() {
    static const TextEditor::LanguageDefinition language = [] {
        using Palette = TextEditor::PaletteIndex;
        TextEditor::LanguageDefinition l;
        l.mName = "Slime";
        for (const char* keyword : {"def", "defn", "fn", "let", "for", "if", "pick", "range", "->", "->>", "get", "merge", "true", "false"}) l.mKeywords.insert(keyword);
        for (const slime::NodeSpec& node : slime::Nodes()) {
            if (node.internal) continue;
            TextEditor::Identifier identifier;
            identifier.mDeclaration = node.usage + "\n" + node.doc;
            l.mIdentifiers.try_emplace(node.name, identifier);
        }
        for (const std::string& function : slime::MathFunctionNames()) {
            TextEditor::Identifier identifier;
            identifier.mDeclaration = "math: (" + function + " ...)";
            l.mIdentifiers.try_emplace(function, identifier);
        }
        l.mTokenRegexStrings = {
            {R"(\"(\\.|[^\"])*\")", Palette::String},
            {R"(:[A-Za-z][A-Za-z0-9\-]*)", Palette::Preprocessor},  // a keyword argument
            {R"([+-]?([0-9]+([.][0-9]*)?|[.][0-9]+)([eE][+-]?[0-9]+)?)", Palette::Number},
            {R"([A-Za-z_+\-*/<>=!?%][A-Za-z0-9_+\-*/<>=!?%.]*)", Palette::Identifier},
            {R"([\(\)\[\]\{\}])", Palette::Punctuation},
        };
        l.mSingleLineComment = ";";
        // Slime has no block comments; Lisp's markers, which no Slime file has, stand in for them.
        l.mCommentStart = "#|";
        l.mCommentEnd = "|#";
        // Nor a preprocessor: a character no file has.
        l.mPreprocChar = '\x01';
        l.mAutoIndentation = true;
        l.mCaseSensitive = true;
        return l;
    }();
    return language;
}

std::filesystem::file_time_type WrittenAt(const std::string& path) {
    std::error_code error;
    std::filesystem::file_time_type time = std::filesystem::last_write_time(path, error);
    return error ? std::filesystem::file_time_type{} : time;
}

std::string ReadText(const std::string& path) {
    std::ifstream in(path, std::ios::binary);
    if (!in) return {};
    return {std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>()};
}

bool WriteText(const std::string& path, const std::string& text) {
    std::ofstream out(path, std::ios::binary);
    out << text;
    return (bool)out;
}

std::string AskFile(bool create, FileKind kind) {
    char file[MAX_PATH] = {};
    OPENFILENAMEA dialog = {sizeof(dialog)};
    dialog.lpstrFilter = kind == FileKind::Glb     ? "glTF binary (*.glb)\0*.glb\0"
                         : kind == FileKind::Scene ? "Scenes (*.json)\0*.json\0"
                                                   : "Slime shapes (*.slime)\0*.slime\0";
    dialog.lpstrFile = file;
    dialog.nMaxFile = MAX_PATH;
    dialog.lpstrDefExt = kind == FileKind::Glb ? "glb" : kind == FileKind::Scene ? "json" : "slime";
    dialog.Flags = OFN_NOCHANGEDIR | (create ? OFN_OVERWRITEPROMPT : OFN_FILEMUSTEXIST);
    bool chosen = create ? GetSaveFileNameA(&dialog) : GetOpenFileNameA(&dialog);
    return chosen ? std::filesystem::absolute(file).string() : std::string();
}

std::string MainName(const std::string& path) {
    std::string name = std::filesystem::path(path).stem().string();
    std::replace(name.begin(), name.end(), '_', '-');
    return name;
}

std::string NewFileText(const std::string& path, Primitive primitive) {
    std::string name = MainName(path);
    const char* material = "(def surface {:color [0.8 0.55 0.35] :roughness 0.6})\n\n";
    if (primitive == Primitive::Box)
        return std::format("{}(defn {} [(size [1 1 1]) (round 0.0)]\n  \"A box size wide, tall and deep, its edges rounded by round. Origin at its center.\"\n"
                           "  (paint surface (box :size size :round round)))\n",
                           material, name);
    return std::format("{}(defn {} [(r 0.5)]\n  \"A ball r in radius. Origin at its center.\"\n  (paint surface (sphere :r r)))\n", material, name);
}

std::filesystem::path TemporaryScenes() {
    wchar_t local[MAX_PATH];
    DWORD length = GetEnvironmentVariableW(L"LOCALAPPDATA", local, MAX_PATH);
    std::filesystem::path root = length > 0 && length < MAX_PATH ? std::filesystem::path(local) : std::filesystem::temp_directory_path();
    return root / "Slime" / "scenes";
}

bool Inside(const std::filesystem::path& path, const std::filesystem::path& folder) {
    std::filesystem::path relative = path.lexically_normal().lexically_relative(folder.lexically_normal());
    return !relative.empty() && *relative.begin() != "..";
}

std::filesystem::path OpenEditors() { return TemporaryScenes().parent_path() / "open"; }

std::filesystem::path OpenEditorFile(DWORD process) { return OpenEditors() / std::format("{}.txt", process); }

bool Running(DWORD process) {
    HANDLE handle = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, process);
    if (!handle) return false;
    DWORD code = 0;
    bool running = GetExitCodeProcess(handle, &code) && code == STILL_ACTIVE;
    CloseHandle(handle);
    return running;
}

std::string ProgramPath() {
    wchar_t path[MAX_PATH];
    DWORD length = GetModuleFileNameW(nullptr, path, MAX_PATH);
    return length > 0 && length < MAX_PATH ? std::filesystem::path(path).string() : std::string("editor.exe");
}
