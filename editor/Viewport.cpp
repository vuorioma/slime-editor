// The view: what a click picks, the selection's outline, the lights' icons, framing, and the gizmo.

#include "Editor.h"

void Editor::Click(Frame& frame, bool gizmoMouse) {
    ImGuiIO& io = ImGui::GetIO();
    if (ImGui::IsMouseClicked(ImGuiMouseButton_Left)) m_pressInView = !io.WantCaptureMouse && !gizmoMouse;
    if (ImGui::IsMouseReleased(ImGuiMouseButton_Left)) {
        if (m_pressInView && io.MouseDragMaxDistanceSqr[ImGuiMouseButton_Left] < 16.0f) {
            int icon = IconAt(io.MousePos);
            if (icon >= 0) selected = icon;
            else frame.Pick({io.MousePos.x, io.MousePos.y});
        }
        m_pressInView = false;
    }
}

void Editor::Outline(Frame& frame) const {
    if (selected < 0) return;
    std::string tag = Tag(objects[selected].id);
    for (size_t i = 0; i < frame.scene.objects.size() && i < frame.bounds.size(); ++i)
        if (frame.scene.objects[i].name == tag) DrawBox(frame.bounds[i], frame.camera, m_view, IM_COL32(255, 200, 80, 255));
}

void Editor::FrameFromBounds(const Frame& frame) {
    if (!m_framePending || selected < 0) return;
    if (!objects[selected].IsShape()) {
        orbit.target = objects[selected].position;
        orbit.distance = 3.0f;
        m_framePending = false;
        return;
    }
    std::string tag = Tag(objects[selected].id);
    for (size_t i = 0; i < frame.scene.objects.size() && i < frame.bounds.size(); ++i) {
        const Aabb& box = frame.bounds[i];
        if (frame.scene.objects[i].name != tag || !(box.min.x <= box.max.x)) continue;
        float radius = std::max(Length(box.HalfSize()), 0.05f);
        orbit.target = box.Center();
        orbit.distance = 1.15f * radius / std::sin(0.5f * frame.camera.fovY);
        m_framePending = false;
    }
}

void Editor::FrameAll(const Frame& frame) {
    if (!m_framePending) return;
    Aabb all;
    all.min = float3{1e30f, 1e30f, 1e30f};
    all.max = float3{-1e30f, -1e30f, -1e30f};
    size_t known = 0;
    for (size_t i = 0; i < frame.scene.objects.size() && i < frame.bounds.size(); ++i) {
        const Aabb& box = frame.bounds[i];
        if (!frame.scene.objects[i].shape || !(box.min.x <= box.max.x)) continue;
        all.min = Min(all.min, box.min);
        all.max = Max(all.max, box.max);
        ++known;
    }
    if (known == 0) return;
    float radius = std::max(Length(all.HalfSize()), 0.05f);
    orbit.target = m_previewTarget.value_or(all.Center());
    // --extent, the height the view covers at the target: so far back that it does, in either projection.
    float halfFov = Radians(0.5f * (m_orthographic ? kOrthographicFov : orbit.fovDegrees));
    if (m_previewExtent) {
        orbit.distance = 0.5f * *m_previewExtent / std::tan(halfFov);
    } else if (m_orthographic) {
        // Half the view's height: the box's largest half size seen along an axis, else its radius, and wide
        // enough for the box in a view taller than wide.
        float3 half = all.HalfSize();
        float size = m_alongAxes ? std::max({half.x, half.y, half.z, 0.05f}) : radius;
        ImVec2 display = ImGui::GetIO().DisplaySize;
        float aspect = display.x > 0.0f && display.y > 0.0f ? display.x / display.y : 1.0f;
        orbit.distance = 1.08f * size * std::max(1.0f, 1.0f / aspect) / std::tan(halfFov);
    } else {
        orbit.distance = 1.1f * radius / std::sin(halfFov);
    }
    m_framePending = false;
}

void Editor::DrawIcons(const Frame& frame) {
    m_icons.clear();
    Projector projector(frame.camera, m_view);
    ImDrawList* draw = ImGui::GetBackgroundDrawList();
    for (int i = 0; i < (int)objects.size(); ++i) {
        const EditorObject& o = objects[i];
        if (o.IsShape()) continue;
        ImVec2 p;
        if (!projector.Pixel(o.position, p)) continue;
        if (p.x < m_view.x || p.y < m_view.y || p.x > m_view.x + m_view.z || p.y > m_view.y + m_view.w) continue;
        ImU32 color = i == selected ? IM_COL32(255, 200, 80, 255) : IM_COL32(235, 235, 235, 235);
        if (o.light.directional)
            projector.Line(draw, o.position, o.position + ForwardOf(o.rotation) * 0.6f, color, 1.5f);
        draw->AddCircleFilled(p, 13.0f, IM_COL32(20, 20, 20, 160));
        DrawKindIcon(draw, p, 18.0f, o, color);
        m_icons.push_back({i, p});
    }
}

int Editor::IconAt(ImVec2 mouse) const {
    for (const auto& [index, p] : m_icons)
        if (PixelLength({mouse.x - p.x, mouse.y - p.y}) <= 13.0f) return index;
    return -1;
}

void Editor::DrawPreview(const Camera& camera) const {
    constexpr size_t kPreviewTriangles = 60000;
    if (!showPreview || exported.meshes.empty()) return;
    Projector projector(camera, m_view);
    ImDrawList* draw = ImGui::GetBackgroundDrawList();
    size_t total = std::max<size_t>(exported.triangles, 1);
    size_t step = std::max<size_t>(1, total / kPreviewTriangles);
    for (size_t i = 0; i < exported.meshOfItem.size(); ++i) {
        const TriangleMesh& mesh = exported.meshes[exported.meshOfItem[i]];
        const Transform& t = exported.transforms[i];
        for (size_t k = 0; k + 2 < mesh.indices.size(); k += 3 * step) {
            float3 a = t.Apply(mesh.positions[mesh.indices[k]]);
            float3 b = t.Apply(mesh.positions[mesh.indices[k + 1]]);
            float3 c = t.Apply(mesh.positions[mesh.indices[k + 2]]);
            projector.Line(draw, a, b, IM_COL32(120, 220, 255, 60), 1.0f);
            projector.Line(draw, b, c, IM_COL32(120, 220, 255, 60), 1.0f);
            projector.Line(draw, c, a, IM_COL32(120, 220, 255, 60), 1.0f);
        }
    }
}

void Editor::ViewWindow(Frame& frame) {
    ImGui::SetNextWindowPos({ImGui::GetIO().DisplaySize.x - 10.0f, m_menuHeight + 10.0f}, ImGuiCond_Always, {1.0f, 0.0f});
    ImGui::SetNextWindowBgAlpha(0.75f);
    ImGui::Begin("##view", nullptr,
                 ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoSavedSettings |
                     ImGuiWindowFlags_NoFocusOnAppearing | ImGuiWindowFlags_NoNav);
    ImGui::SetNextItemWidth(160.0f);
    if (ImGui::BeginCombo("##view", ViewName(frame.view))) {
        // Preview and Rendered first, then the debug views.
        auto item = [&](uint32_t view) {
            if (ImGui::Selectable(ViewName(view), view == frame.view)) frame.view = view;
        };
        item(kViewPreview);
        item(kViewLit);
        ImGui::Separator();
        for (uint32_t i = 0; i < kViewCount; ++i)
            if (i != kViewPreview && i != kViewLit) item(i);
        ImGui::EndCombo();
    }
    ImGui::End();
}

void Editor::Viewport(Frame& frame) {
    FrameFromBounds(frame);
    orbit.Update();
    orbit.Fly(frame.input, frame.dt);
    frame.camera = orbit.ToCamera();
    // The view: right of the Scene and Shape windows and above the text editor (there, empty, with nothing selected
    // too, so the view keeps its place). The engine renders the scene into it alone, at its size.
    ImVec2 display = ImGui::GetIO().DisplaySize;
    m_view = {SideWidth(), m_menuHeight, std::max(display.x - SideWidth(), 1.0f), std::max(FileTop() - m_menuHeight, 1.0f)};
    frame.viewport = {m_view.x, m_view.y, m_view.z, m_view.w};
    // What is drawn over the view stays inside it, not behind the side bar or the text editor.
    ImDrawList* background = ImGui::GetBackgroundDrawList();
    background->PushClipRect({m_view.x, m_view.y}, {m_view.x + m_view.z, m_view.y + m_view.w}, true);
    Outline(frame);
    DrawIcons(frame);
    DrawPreview(frame.camera);
    // The gizmo has the mouse over its handles; elsewhere a click picks.
    bool gizmoMouse = false;
    if (selected >= 0) {
        bool began = false;
        EditorObject& o = objects[selected];
        EditorObject before = o;
        gizmoMouse = gizmo.Update(o.position, o.rotation, frame.camera, m_view, began);
        if (began) {
            std::swap(o, before);
            Remember();
            std::swap(o, before);
        }
    }
    background->PopClipRect();
    Click(frame, gizmoMouse);
}
