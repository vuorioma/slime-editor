#pragma once

// What the editor draws over the view and moves with the mouse: Objects' icons and boxes, the gizmo that moves and
// turns the selected Object, and the camera that orbits a point; and the math between an Object's degrees and the
// engine's transforms.

#include "Engine.h"

#include <imgui.h>

#include <algorithm>
#include <cmath>
#include <string>

struct EditorObject;

quat RotationOf(float3 degrees);

Transform TransformOf(const EditorObject& o);

// The way an Object turned by these degrees faces: its +Z.
float3 ForwardOf(float3 degrees);

// The rotation in degrees that faces +Z along forward, level (no roll).
float3 FacingRotation(float3 forward);

// The engine's light for a light Object: its color times its intensity, from where it stands or along its +Z.
Light LightOf(const EditorObject& o);

// A small picture of what an Object is, centered at c and s pixels across: a cube for a shape; a bulb with rays for a
// point light, a sun with parallel beams for a directional one, both filled with their color.
void DrawKindIcon(ImDrawList* draw, ImVec2 c, float s, const EditorObject& o, ImU32 color);

// The camera's picture, as DrawKindIcon draws an Object's: its body, lens and film reels.
void DrawCameraIcon(ImDrawList* draw, ImVec2 c, float s, ImU32 color);

std::string Tag(uint32_t id);

// An ImGui text box over a std::string, which grows as it is typed into.
int ResizeCallback(ImGuiInputTextCallbackData* data);

bool InputText(const char* label, std::string& text);

// From world points to the window's pixels, for one camera drawing into view (its top left x, y and size z, w, in the
// window's pixels): what ImGui draws over the frame with.
class Projector {
public:
    Projector(const Camera& camera, ImVec4 view) : m_origin(view.x, view.y), m_size(view.z, view.w), m_nearZ(-camera.nearZ) {
        m_view = camera.View();
        m_projection = camera.Projection(m_size.x / std::max(m_size.y, 1.0f));
    }

    // Where p lands in the window; false when it is behind the camera.
    bool Pixel(float3 p, ImVec2& pixel) const {
        float3 v = ToView(p);
        if (v.z > m_nearZ) return false;
        pixel = ToPixel(v);
        return true;
    }

    // A line from a to b, cut at the near plane so that no part behind the camera wraps around the screen.
    void Line(ImDrawList* draw, float3 a, float3 b, ImU32 color, float thickness) const {
        a = ToView(a);
        b = ToView(b);
        if (a.z > m_nearZ && b.z > m_nearZ) return;
        if (a.z > m_nearZ) a = a + (b - a) * ((m_nearZ - a.z) / (b.z - a.z));
        else if (b.z > m_nearZ) b = b + (a - b) * ((m_nearZ - b.z) / (a.z - b.z));
        draw->AddLine(ToPixel(a), ToPixel(b), color, thickness);
    }

private:
    float4x4 m_view, m_projection;
    ImVec2 m_origin, m_size;
    float m_nearZ;

    float3 ToView(float3 p) const {
        float4 v = m_view * float4{p.x, p.y, p.z, 1.0f};
        return {v.x, v.y, v.z};
    }
    ImVec2 ToPixel(float3 v) const {
        float4 clip = m_projection * float4{v.x, v.y, v.z, 1.0f};
        return {m_origin.x + (clip.x / clip.w * 0.5f + 0.5f) * m_size.x, m_origin.y + (0.5f - clip.y / clip.w * 0.5f) * m_size.y};
    }
};

// Draws the edges of box over the frame (ImGui's background draw list), as the camera sees it in view.
void DrawBox(const Aabb& box, const Camera& camera, ImVec4 view, ImU32 color);

float PixelLength(ImVec2 v);

// The distance in pixels from p to the segment from a to b.
float SegmentDistance(ImVec2 p, ImVec2 a, ImVec2 b);

// The rotation in degrees about X, then Y, then Z that q is (q = Z * Y * X, as RotationOf makes it).
float3 EulerOf(quat q);

// Handles on the selected Object, drawn over the frame: three arrows that move it along X, Y and Z (W), or three
// rings that turn it about them (E); the axes the world's, or the Object's own (Space). Ctrl snaps: 0.1 m, 15 degrees.
class Gizmo {
public:
    enum class Mode { Translate, Rotate };
    Mode mode = Mode::Translate;
    bool local = false;

    bool Dragging() const { return m_active >= 0; }

    // Draws the handles of the Object at position, turned by rotation (degrees), and drags them. began is set on the frame a drag starts, for undo. Returns whether the
    // mouse is the gizmo's: over a handle, or dragging one.
    bool Update(float3& position, float3& rotation, const Camera& camera, ImVec4 view, bool& began) {
        began = false;
        ImGuiIO& io = ImGui::GetIO();
        Projector projector(camera, view);
        ImVec2 center;
        if (!projector.Pixel(position, center)) {
            m_active = -1;
            return false;
        }
        quat orientation = RotationOf(rotation);
        float size = 0.18f * Length(camera.position - position);
        float3 axes[3] = {{1, 0, 0}, {0, 1, 0}, {0, 0, 1}};
        if (local)
            for (float3& axis : axes) axis = Rotate(orientation, axis);
        const ImU32 colors[3] = {IM_COL32(230, 70, 70, 255), IM_COL32(90, 200, 90, 255), IM_COL32(80, 130, 240, 255)};
        const ImU32 highlight = IM_COL32(255, 220, 80, 255);
        ImDrawList* draw = ImGui::GetBackgroundDrawList();
        ImVec2 mouse = io.MousePos;

        // The handle under the mouse, unless a drag holds one.
        int hovered = -1;
        float best = 8.0f;
        std::vector<ImVec2> ring[3];
        for (int a = 0; a < 3; ++a) {
            if (mode == Mode::Translate) {
                ImVec2 end;
                if (!projector.Pixel(position + axes[a] * size, end)) continue;
                float d = SegmentDistance(mouse, center, end);
                if (d < best) best = d, hovered = a;
            } else {
                float3 u = Normalize(Cross(axes[a], std::abs(axes[a].y) < 0.9f ? float3{0, 1, 0} : float3{1, 0, 0}));
                float3 v = Cross(axes[a], u);
                for (int k = 0; k <= 64; ++k) {
                    float angle = 2.0f * kPi * k / 64;
                    ImVec2 pixel;
                    if (projector.Pixel(position + (u * std::cos(angle) + v * std::sin(angle)) * size, pixel)) ring[a].push_back(pixel);
                }
                for (size_t k = 1; k < ring[a].size(); ++k) {
                    float d = SegmentDistance(mouse, ring[a][k - 1], ring[a][k]);
                    if (d < best) best = d, hovered = a;
                }
            }
        }
        if (io.WantCaptureMouse && m_active < 0) hovered = -1;

        // A drag starts on a handle, and holds it until the button is let go.
        if (m_active < 0 && hovered >= 0 && ImGui::IsMouseClicked(ImGuiMouseButton_Left)) {
            m_active = hovered;
            m_startMouse = mouse;
            m_startCenter = center;
            m_startPosition = position;
            m_startOrientation = orientation;
            m_axis = axes[hovered];
            began = true;
        }
        if (m_active >= 0 && !ImGui::IsMouseDown(ImGuiMouseButton_Left)) m_active = -1;
        if (m_active >= 0) Drag(position, rotation, camera, projector, size, io.KeyCtrl);

        for (int a = 0; a < 3; ++a) {
            ImU32 color = a == m_active || (m_active < 0 && a == hovered) ? highlight : colors[a];
            if (mode == Mode::Translate) {
                ImVec2 end;
                if (!projector.Pixel(position + axes[a] * size, end)) continue;
                draw->AddLine(center, end, color, 3.0f);
                draw->AddCircleFilled(end, 5.0f, color);
            } else if (ring[a].size() > 1) {
                draw->AddPolyline(ring[a].data(), (int)ring[a].size(), color, ImDrawFlags_None, 2.5f);
            }
        }
        draw->AddCircleFilled(center, 3.0f, IM_COL32(255, 255, 255, 200));
        return m_active >= 0 || hovered >= 0;
    }

private:
    int m_active = -1;  // the axis being dragged
    ImVec2 m_startMouse, m_startCenter;
    float3 m_startPosition;
    quat m_startOrientation;
    float3 m_axis;

    void Drag(float3& position, float3& rotation, const Camera& camera, const Projector& projector, float size, bool snap) {
        ImVec2 mouse = ImGui::GetIO().MousePos;
        if (mode == Mode::Translate) {
            // The mouse's move along the axis as the screen shows it, in the axis's meters.
            ImVec2 end;
            if (!projector.Pixel(m_startPosition + m_axis * size, end)) return;
            ImVec2 screen = {end.x - m_startCenter.x, end.y - m_startCenter.y};
            float length = std::max(PixelLength(screen), 1.0f);
            float along = ((mouse.x - m_startMouse.x) * screen.x + (mouse.y - m_startMouse.y) * screen.y) / (length * length) * size;
            if (snap) along = std::round(along / 0.1f) * 0.1f;
            position = m_startPosition + m_axis * along;
            return;
        }
        // The mouse's turn about the Object's center on the screen. Seen from the side the axis points to, a turn
        // about it goes counterclockwise; the screen's Y points down, so its angles go clockwise.
        float start = std::atan2(m_startMouse.y - m_startCenter.y, m_startMouse.x - m_startCenter.x);
        float now = std::atan2(mouse.y - m_startCenter.y, mouse.x - m_startCenter.x);
        float angle = now - start;
        if (Dot(m_axis, camera.position - m_startPosition) > 0.0f) angle = -angle;
        if (snap) angle = std::round(angle / Radians(15.0f)) * Radians(15.0f);
        rotation = EulerOf(Normalize(AxisAngle(m_axis, angle) * m_startOrientation));
    }
};

// A camera orbiting target, distance away, turned yaw about Y (0 looks from +Z) and pitch above the ground.
struct Orbit {
    float3 target = {0, 0.5f, 0};
    float distance = 4.0f;
    float yaw = 0.0f;
    float pitch = Radians(20.0f);
    float fovDegrees = 60.0f;  // vertical; a camera Object's when looking through it

    Camera ToCamera() const {
        float3 offset = {std::cos(pitch) * std::sin(yaw), std::sin(pitch), std::cos(pitch) * std::cos(yaw)};
        Camera camera;
        camera.fovY = Radians(fovDegrees);
        camera.position = target + offset * distance;
        float3 forward = -offset;
        camera.yaw = std::atan2(-forward.x, -forward.z);
        camera.pitch = std::asin(std::clamp(forward.y, -1.0f, 1.0f));
        return camera;
    }

    // Right drag turns, middle drag pans, the wheel zooms: unless the mouse is over a window.
    void Update() {
        ImGuiIO& io = ImGui::GetIO();
        if (io.WantCaptureMouse) return;
        if (ImGui::IsMouseDown(ImGuiMouseButton_Right)) {
            yaw -= io.MouseDelta.x * 0.006f;
            pitch = std::clamp(pitch + io.MouseDelta.y * 0.006f, Radians(-89.0f), Radians(89.0f));
        }
        if (ImGui::IsMouseDown(ImGuiMouseButton_Middle)) {
            Camera camera = ToCamera();
            float k = distance * 0.0015f;
            target = target - camera.Right() * (io.MouseDelta.x * k) + camera.Up() * (io.MouseDelta.y * k);
        }
        if (io.MouseWheel != 0.0f) distance = std::clamp(distance * std::pow(0.88f, io.MouseWheel), 0.05f, 500.0f);
    }

    // With the mouse captured (Escape): the mouse turns the camera about where it stands, and WASD moves it in the
    // XZ plane, Shift faster.
    void Fly(const InputState& input, float dt) {
        if (!input.looking) return;
        if (input.mouseDelta.x != 0.0f || input.mouseDelta.y != 0.0f) {
            float3 eye = ToCamera().position;
            yaw -= input.mouseDelta.x * 0.0025f;
            pitch = std::clamp(pitch + input.mouseDelta.y * 0.0025f, Radians(-89.0f), Radians(89.0f));
            target = eye - float3{std::cos(pitch) * std::sin(yaw), std::sin(pitch), std::cos(pitch) * std::cos(yaw)} * distance;
        }
        auto axis = [&](uint32_t positive, uint32_t negative) {
            return (input.keyDown[positive] ? 1.0f : 0.0f) - (input.keyDown[negative] ? 1.0f : 0.0f);
        };
        float3 forward = {-std::sin(yaw), 0.0f, -std::cos(yaw)}, right = {std::cos(yaw), 0.0f, -std::sin(yaw)};
        float3 move = forward * axis(ScanCode::W, ScanCode::S) + right * axis(ScanCode::D, ScanCode::A);
        if (Dot(move, move) == 0.0f) return;
        float speed = input.keyDown[ScanCode::LeftShift] ? 16.0f : 4.0f;  // meters per second
        target += Normalize(move) * (speed * dt);
    }
};
