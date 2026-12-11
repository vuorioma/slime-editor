#include "Tools.h"

#include "Editor.h"

quat RotationOf(float3 degrees) {
    quat x = AxisAngle({1, 0, 0}, Radians(degrees.x));
    quat y = AxisAngle({0, 1, 0}, Radians(degrees.y));
    quat z = AxisAngle({0, 0, 1}, Radians(degrees.z));
    return Normalize(z * y * x);
}

Transform TransformOf(const EditorObject& o) { return {o.position, RotationOf(o.rotation), o.scale}; }

float3 ForwardOf(float3 degrees) { return Rotate(RotationOf(degrees), {0, 0, 1}); }

float3 FacingRotation(float3 forward) {
    forward = Normalize(forward);
    return {-std::asin(std::clamp(forward.y, -1.0f, 1.0f)) * 180.0f / kPi, std::atan2(forward.x, forward.z) * 180.0f / kPi, 0.0f};
}

Light LightOf(const EditorObject& o) {
    Light light;
    light.type = o.light.directional ? Light::Type::Directional : Light::Type::Point;
    light.position = o.position;
    light.direction = ForwardOf(o.rotation);
    light.color = o.light.color * o.light.intensity;
    light.range = o.light.range;
    light.bulbRadius = o.light.radius;
    light.castsShadows = o.light.shadows;
    return light;
}

void DrawKindIcon(ImDrawList* draw, ImVec2 c, float s, const EditorObject& o, ImU32 color) {
    float h = 0.5f * s, w = std::max(1.0f, s / 10.0f);
    auto at = [&](float x, float y) { return ImVec2{c.x + x * h, c.y + y * h}; };
    if (o.kind == SceneObjectType::Shape) {
        draw->AddRect(at(-0.8f, -0.4f), at(0.4f, 0.8f), color, 0.0f, 0, w);
        draw->AddLine(at(-0.8f, -0.4f), at(-0.4f, -0.8f), color, w);
        draw->AddLine(at(-0.4f, -0.8f), at(0.8f, -0.8f), color, w);
        draw->AddLine(at(0.4f, -0.4f), at(0.8f, -0.8f), color, w);
        draw->AddLine(at(0.8f, -0.8f), at(0.8f, 0.4f), color, w);
        draw->AddLine(at(0.4f, 0.8f), at(0.8f, 0.4f), color, w);
    } else {
        float3 tint = o.light.color / std::max({o.light.color.x, o.light.color.y, o.light.color.z, 1e-3f});
        ImU32 fill = IM_COL32((int)(255 * tint.x), (int)(255 * tint.y), (int)(255 * tint.z), 255);
        if (o.light.directional) {
            draw->AddCircleFilled(at(-0.3f, -0.3f), 0.42f * h, fill);
            draw->AddCircle(at(-0.3f, -0.3f), 0.42f * h, color, 0, w);
            for (float k : {-0.5f, 0.0f, 0.5f}) draw->AddLine(at(0.1f + k, 0.3f - k), at(0.55f + k, 0.75f - k), color, w);
        } else {
            draw->AddCircleFilled(c, 0.42f * h, fill);
            draw->AddCircle(c, 0.42f * h, color, 0, w);
            for (int i = 0; i < 8; ++i) {
                float a = i * kPi / 4.0f, x = std::cos(a), y = std::sin(a);
                draw->AddLine(at(0.62f * x, 0.62f * y), at(0.95f * x, 0.95f * y), color, w);
            }
        }
    }
}

void DrawCameraIcon(ImDrawList* draw, ImVec2 c, float s, ImU32 color) {
    float h = 0.5f * s;
    auto at = [&](float x, float y) { return ImVec2{c.x + x * h, c.y + y * h}; };
    draw->AddRectFilled(at(-0.95f, -0.35f), at(0.25f, 0.65f), color, 0.15f * h);
    draw->AddTriangleFilled(at(0.2f, 0.15f), at(0.95f, -0.35f), at(0.95f, 0.65f), color);
    draw->AddCircleFilled(at(-0.6f, -0.62f), 0.26f * h, color);
    draw->AddCircleFilled(at(-0.05f, -0.62f), 0.26f * h, color);
}

std::string Tag(uint32_t id) { return "#" + std::to_string(id); }

int ResizeCallback(ImGuiInputTextCallbackData* data) {
    if (data->EventFlag == ImGuiInputTextFlags_CallbackResize) {
        auto* text = (std::string*)data->UserData;
        text->resize((size_t)data->BufTextLen);
        data->Buf = text->data();
    }
    return 0;
}

bool InputText(const char* label, std::string& text) {
    return ImGui::InputText(label, text.data(), text.capacity() + 1, ImGuiInputTextFlags_CallbackResize, ResizeCallback, &text);
}

void DrawBox(const Aabb& box, const Camera& camera, ImVec4 view, ImU32 color) {
    if (!(box.min.x <= box.max.x)) return;
    Projector projector(camera, view);
    ImDrawList* draw = ImGui::GetBackgroundDrawList();
    // Corner c is on the max side along X for bit 1, Y for bit 2, Z for bit 4.
    float3 corners[8];
    for (int c = 0; c < 8; ++c)
        corners[c] = {c & 1 ? box.max.x : box.min.x, c & 2 ? box.max.y : box.min.y, c & 4 ? box.max.z : box.min.z};
    for (int c = 0; c < 8; ++c)
        for (int bit : {1, 2, 4})
            if (!(c & bit)) projector.Line(draw, corners[c], corners[c | bit], color, 1.5f);
}

float PixelLength(ImVec2 v) { return std::sqrt(v.x * v.x + v.y * v.y); }

float SegmentDistance(ImVec2 p, ImVec2 a, ImVec2 b) {
    ImVec2 ab = {b.x - a.x, b.y - a.y}, ap = {p.x - a.x, p.y - a.y};
    float t = std::clamp((ap.x * ab.x + ap.y * ab.y) / std::max(ab.x * ab.x + ab.y * ab.y, 1e-6f), 0.0f, 1.0f);
    return PixelLength({ap.x - ab.x * t, ap.y - ab.y * t});
}

float3 EulerOf(quat q) {
    float4x4 m = RotationMatrix(q);
    float y = std::asin(std::clamp(-m.m[2][0], -1.0f, 1.0f));
    float x = std::atan2(m.m[2][1], m.m[2][2]);
    float z = std::atan2(m.m[1][0], m.m[0][0]);
    // At Y = +-90 degrees X and Z turn about one axis: all of it goes to X.
    if (std::abs(m.m[2][0]) > 0.9999f) {
        z = 0.0f;
        x = std::atan2(-m.m[1][2], m.m[1][1]);
    }
    constexpr float kDegrees = 180.0f / kPi;
    return {x * kDegrees, y * kDegrees, z * kDegrees};
}
