// The File window: the selected Object's .slime file in a text editor, with find, go to line and its status.

#include "Editor.h"

float Editor::FileTop() {
    ImVec2 display = ImGui::GetIO().DisplaySize;
    float space = display.y - m_menuHeight;
    m_fileHeight = std::max(std::min(m_fileHeight, space - kMinPaneHeight), std::min(kMinPaneHeight, space));
    return display.y - m_fileHeight;
}

void Editor::SaveSelected() {
    if (SlimeFile* file = SelectedFile()) Save(*file);
}

void Editor::CopySelected() {
    if (selected < 0) return;
    Remember();
    EditorObject copy = objects[selected];
    copy.id = m_nextId++;
    copy.name += " copy";
    copy.position = copy.position + float3{1, 0, 0};
    objects.push_back(std::move(copy));
    selected = (int)objects.size() - 1;
    rebuild = true;
}

void Editor::FindAndLine(SlimeFile& file) {
    ImGuiIO& io = ImGui::GetIO();
    bool editorFocused = ImGui::IsWindowFocused(ImGuiFocusedFlags_ChildWindows);
    if (editorFocused && io.KeyCtrl && ImGui::IsKeyPressed(ImGuiKey_F, false)) m_showFind = m_focusBox = true, m_showLine = false;
    if (editorFocused && io.KeyCtrl && ImGui::IsKeyPressed(ImGuiKey_G, false)) m_showLine = m_focusBox = true, m_showFind = false;
    TextEditor& editor = *file.editor;
    if (m_showFind) {
        ImGui::SetNextItemWidth(200);
        if (std::exchange(m_focusBox, false)) ImGui::SetKeyboardFocusHere();
        bool next = ImGui::InputText("##find", m_find.data(), m_find.capacity() + 1,
                                     ImGuiInputTextFlags_CallbackResize | ImGuiInputTextFlags_EnterReturnsTrue, ResizeCallback, &m_find);
        ImGui::SameLine();
        next |= ImGui::SmallButton("Next");
        ImGui::SameLine();
        if (ImGui::SmallButton("x##find")) m_showFind = false;
        if (next && !m_find.empty()) FindNext(editor);
    }
    if (m_showLine) {
        ImGui::SetNextItemWidth(120);
        if (std::exchange(m_focusBox, false)) ImGui::SetKeyboardFocusHere();
        bool go = ImGui::InputInt("Line", &m_line, 0, 0, ImGuiInputTextFlags_EnterReturnsTrue);
        ImGui::SameLine();
        go |= ImGui::SmallButton("Go");
        ImGui::SameLine();
        if (ImGui::SmallButton("x##line")) m_showLine = false;
        if (go) {
            int line = std::clamp(m_line, 1, std::max(editor.GetTotalLines(), 1)) - 1;
            editor.SetCursorPosition({line, 0});
            m_showLine = false;
        }
    }
}

void Editor::FindNext(TextEditor& editor) const {
    std::vector<std::string> lines = editor.GetTextLines();
    TextEditor::Coordinates cursor = editor.GetCursorPosition();
    int start = cursor.mLine, total = (int)lines.size();
    for (int k = 0; k <= total; ++k) {
        int line = (start + k) % std::max(total, 1);
        size_t from = 0;
        // On the cursor's line, from the cursor, which a find leaves at the end of what it found (columns count tabs
        // as the editor shows them; Slime files have none).
        if (k == 0) from = (size_t)cursor.mColumn;
        if (line >= total || from > lines[line].size()) continue;
        size_t at = lines[line].find(m_find, from);
        if (at == std::string::npos) continue;
        TextEditor::Coordinates begin(line, (int)at), end(line, (int)(at + m_find.size()));
        editor.SetCursorPosition(end);
        editor.SetSelection(begin, end);
        return;
    }
}

float Editor::SideWidth() {
    float width = ImGui::GetIO().DisplaySize.x;
    m_sideWidth = std::max(std::min(m_sideWidth, width - kMinViewWidth), std::min(kMinSideWidth, width));
    return m_sideWidth;
}

void Editor::SideSplitter() {
    ImVec2 display = ImGui::GetIO().DisplaySize;
    float x = SideWidth();
    ImGui::SetNextWindowPos({x - 0.5f * kSplitterHeight, m_menuHeight});
    ImGui::SetNextWindowSize({kSplitterHeight, display.y - m_menuHeight});
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, {0, 0});
    ImGui::PushStyleVar(ImGuiStyleVar_WindowMinSize, {1, 1});
    ImGui::Begin("##side splitter", nullptr,
                 ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoBackground | ImGuiWindowFlags_NoSavedSettings |
                     ImGuiWindowFlags_NoFocusOnAppearing | ImGuiWindowFlags_NoNav);
    ImGui::PopStyleVar(2);
    ImGui::InvisibleButton("##drag", {kSplitterHeight, display.y - m_menuHeight});
    bool active = ImGui::IsItemActive(), hovered = ImGui::IsItemHovered();
    if (active) m_sideWidth += ImGui::GetIO().MouseDelta.x;
    if (active || hovered) ImGui::SetMouseCursor(ImGuiMouseCursor_ResizeEW);
    ImGuiCol color = active ? ImGuiCol_SeparatorActive : hovered ? ImGuiCol_SeparatorHovered : ImGuiCol_Separator;
    if (active || hovered) ImGui::GetWindowDrawList()->AddLine({x, m_menuHeight}, {x, display.y}, ImGui::GetColorU32(color), 3.0f);
    ImGui::End();
}

void Editor::Splitter() {
    ImVec2 display = ImGui::GetIO().DisplaySize;
    float top = FileTop();
    float side = SideWidth();
    ImGui::SetNextWindowPos({side, top - 0.5f * kSplitterHeight});
    ImGui::SetNextWindowSize({display.x - side, kSplitterHeight});
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, {0, 0});
    ImGui::PushStyleVar(ImGuiStyleVar_WindowMinSize, {1, 1});
    ImGui::Begin("##splitter", nullptr,
                 ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoBackground | ImGuiWindowFlags_NoSavedSettings |
                     ImGuiWindowFlags_NoFocusOnAppearing | ImGuiWindowFlags_NoNav);
    ImGui::PopStyleVar(2);
    ImGui::InvisibleButton("##drag", {display.x - side, kSplitterHeight});
    bool active = ImGui::IsItemActive(), hovered = ImGui::IsItemHovered();
    if (active) m_fileHeight -= ImGui::GetIO().MouseDelta.y;
    if (active || hovered) ImGui::SetMouseCursor(ImGuiMouseCursor_ResizeNS);
    ImGuiCol color = active ? ImGuiCol_SeparatorActive : hovered ? ImGuiCol_SeparatorHovered : ImGuiCol_Separator;
    ImGui::GetWindowDrawList()->AddLine({side, top}, {display.x, top}, ImGui::GetColorU32(color), active || hovered ? 3.0f : 1.0f);
    ImGui::End();
}

void Editor::FileWindow(Frame& frame) {
    ImVec2 display = ImGui::GetIO().DisplaySize;
    float top = FileTop();
    ImGui::SetNextWindowPos({SideWidth(), top});
    ImGui::SetNextWindowSize({display.x - SideWidth(), display.y - top});
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, {0, 0});
    ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);
    ImGui::Begin("File", nullptr,
                 ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse |
                     ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoBringToFrontOnFocus);
    ImGui::PopStyleVar(2);
    // A material file opened from a slot shows until another Object is selected.
    if (m_shownFile >= 0 && selected != m_shownFor) m_shownFile = -1;
    SlimeFile* file = SelectedFile();
    if (!file) {
        ImGui::End();
        return;
    }
    if (m_shownFile >= 0) {
        ImGui::TextDisabled("%s%s: a material, which the scene reads once it is saved (Ctrl+S)", file->Name().c_str(), file->Dirty() ? " *" : "");
        ImGui::SameLine();
        if (ImGui::SmallButton("Back to the shape")) m_shownFile = -1;
        if (!file->error.empty()) ImGui::TextColored({1.0f, 0.5f, 0.4f, 1.0f}, "%s", file->error.c_str());
    }
    FindAndLine(*file);
    file->editor->Render("##text", {-1, -1}, false);
    if (file->editor->IsTextChanged()) {
        file->text = file->editor->GetText();
        file->stale = true;
        file->editedAt = frame.time;
    }
    ImGui::End();
}

void Editor::CompileStatus(const Frame& frame) {
    SlimeFile* shown = SelectedFile();
    if (!shown) return;
    SlimeFile& file = *shown;
    if (!frame.compiling && file.error.empty() && frame.compileError.empty()) return;
    ImVec2 display = ImGui::GetIO().DisplaySize;
    float side = SideWidth();
    ImGui::SetNextWindowPos({side + 10.0f, FileTop() - 10.0f}, ImGuiCond_Always, {0.0f, 1.0f});
    // Wide enough for an error, leaving the Export button its corner.
    ImGui::SetNextWindowSizeConstraints({0, 0}, {std::max(0.6f * (display.x - side), 200.0f), FLT_MAX});
    ImGui::SetNextWindowBgAlpha(0.75f);
    ImGui::Begin("##compile status", nullptr,
                 ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoSavedSettings |
                     ImGuiWindowFlags_NoFocusOnAppearing | ImGuiWindowFlags_NoNav);
    ImGui::PushTextWrapPos(std::max(0.6f * (display.x - side), 200.0f) - ImGui::GetStyle().WindowPadding.x);
    ImGui::TextDisabled("%s%s", file.Name().c_str(), file.Dirty() ? " *" : "");
    if (!file.error.empty()) {
        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4{1.0f, 0.5f, 0.4f, 1.0f});
        if (ImGui::Selectable(file.error.c_str()) && file.errorLine > 0)
            file.editor->SetCursorPosition({(int)file.errorLine - 1, (int)std::max(file.errorColumn, 1u) - 1});
        ImGui::PopStyleColor();
    }
    if (!frame.compileError.empty()) ImGui::TextColored({1.0f, 0.5f, 0.4f, 1.0f}, "%s", frame.compileError.c_str());
    for (const std::string& w : file.warnings) ImGui::TextColored({0.95f, 0.8f, 0.4f, 1.0f}, "%s", w.c_str());
    if (file.error.empty() && frame.compileError.empty()) {
        ImGui::SameLine();
        ImGui::TextDisabled("Compiling...");
    }
    ImGui::PopTextWrapPos();
    ImGui::End();
}
