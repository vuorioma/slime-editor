// Surf: a surf map in a cave. The player starts on a platform at the world's origin, at the top of a tunnel that winds
// down a lap and a bit of a racetrack, and surfs some twenty ramps down it to a finish deck at the bottom, under a glowing ring. Each ramp
// is a wooden slab on one side of the tunnel, sloping 50 to 60 degrees up toward the wall and laid along the path
// (straight, or curving with it), framed in iron and held up by iron trestles on the cave's floor and struts into its
// wall. The cave is some forty sections of tunnel hollowed out of lumpy rock, lit by hanging lamps, and it goes down
// 0.07 to 0.24 m a meter, so that gravity keeps a surfing player going. Only the ramps and the two platforms collide:
// falling off the ramps, below the tunnel's floor, starts the run again. The time shows at the top right.

#include "Engine.h"

#include <imgui.h>

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <iterator>
#include <vector>

namespace {

// --- The path, as shapes/cave_path.slang lays it out --------------------------------------------------------------

// A stretch of the path, with the tunnel around it: it starts at start heading yaw degrees (0 along +Z, 90 along
// +X), runs length meters turning turn degrees toward its +X side, and goes down grade meters per meter. A point on
// it is (across, up, along): meters to its +X side, above the path and along it.
struct Stretch {
    float3 start;
    float yaw = 0;
    float length = 0;
    float turn = 0;
    float grade = 0;
    float2 size0, size1;  // the tunnel's half width and half height at the start and at the end

    bool Curved() const { return std::fabs(turn) > 0.01f; }
    float Radius() const { return length / Radians(std::fabs(turn)); }
    float2 Size(float along) const {
        float t = std::clamp(along / length, 0.0f, 1.0f);
        return {size0.x + (size1.x - size0.x) * t, size0.y + (size1.y - size0.y) * t};
    }

    float3 Place(float across, float up, float along) const {
        float x = across;
        float z = along;
        if (Curved()) {
            float side = turn < 0 ? -1.0f : 1.0f;
            float r = Radius() - side * across;
            float phi = along / Radius();
            x = side * (Radius() - r * std::cos(phi));
            z = r * std::sin(phi);
        }
        float s = std::sin(Radians(yaw)), c = std::cos(Radians(yaw));
        return start + float3{x * c + z * s, up - grade * along, -x * s + z * c};
    }

    // (across, up, along) of a world point.
    float3 Locate(float3 p) const {
        float3 q = p - start;
        float s = std::sin(Radians(yaw)), c = std::cos(Radians(yaw));
        float x = q.x * c - q.z * s;
        float z = q.x * s + q.z * c;
        float across = x, along = z;
        if (Curved()) {
            float side = turn < 0 ? -1.0f : 1.0f;
            float half = Radians(std::fabs(turn)) * 0.5f;
            float2 v = {Radius() - side * x, z};
            float2 turned = {v.x * std::cos(half) + v.y * std::sin(half), v.y * std::cos(half) - v.x * std::sin(half)};
            across = side * (Radius() - Length(v));
            along = Radius() * (half + std::atan2(turned.y, turned.x));
        }
        return {across, q.y + grade * along, along};
    }
};

// The map's sizes are set at kScale times a first, smaller layout.
constexpr float kScale = 1.5f;

// As in cave_tunnel.slang.
constexpr float kCenterUp = 3.0f;        // the tunnel's middle above the path
constexpr float kNoiseAmplitude = 3.3f;  // how far its walls stray from their rounded section

constexpr float kStraight = 65.0f * kScale;  // each of the two stretches of a racetrack's straight
constexpr float kCurveRadius = 60.0f * kScale;
constexpr int kPieces = 10;  // stretches before the finish: a lap of 8, and the first half straight again
constexpr float kFinishLength = 110.0f * kScale;  // the last, straight stretch, where the deck is

// A random stream of its own, so the map is the same on every build.
struct Random {
    uint32_t state;
    float Next() {
        state = state * 1664525u + 1013904223u;
        return (float)(state >> 8) * (1.0f / 16777216.0f);
    }
    float Range(float lo, float hi) { return lo + (hi - lo) * Next(); }
};

// A lap and a bit of a racetrack, a straight, a half turn, a straight back and a half turn, in stretches of a half
// straight and a quarter turn, starting at the origin; and the finish. Straights go down steeper than turns. The tunnel's size changes from
// stretch to stretch, matching where they meet.
std::vector<Stretch> BuildPath() {
    Random random{11};
    auto size = [&] { return float2{random.Range(13.5f, 16.0f) * kScale, random.Range(10.5f, 12.5f) * kScale}; };
    std::vector<Stretch> path;
    float3 at = {0, 0, 0};
    float yaw = 0;
    float2 joint = size();
    for (int piece = 0; piece < kPieces; ++piece) {
        Stretch s;
        s.start = at;
        s.yaw = yaw;
        bool curve = (piece % 8 / 2) % 2 == 1;
        s.length = curve ? kCurveRadius * kPi * 0.5f : kStraight;
        s.turn = curve ? 90.0f : 0.0f;
        s.grade = curve ? random.Range(0.07f, 0.12f) : random.Range(0.12f, 0.24f);
        if (path.empty()) s.grade = 0.22f;  // a steep start, for speed
        s.size0 = joint;
        s.size1 = joint = size();
        path.push_back(s);
        at = s.Place(0, 0, s.length);
        yaw += s.turn;
    }
    Stretch finish;
    finish.start = at;
    finish.yaw = yaw;
    finish.length = kFinishLength;
    finish.grade = 0.05f;
    finish.size0 = joint;
    finish.size1 = float2{16.0f, 12.0f} * kScale;
    path.push_back(finish);
    return path;
}

// --- The ramps ----------------------------------------------------------------------------------------------------

// A slab on one side of the tunnel: its low edge inner meters from the path's middle, on side, its high edge run
// meters farther out, level with the path.
struct Ramp {
    size_t stretch;
    float from, to;  // along it
    float inner;     // the low edge's distance from the path at from
    float drift;     // how much farther out the low edge goes per meter along
    float side;      // +1 the path's +X side, -1 the other
    float run;
    float slope;     // degrees

    float Across(float along) const { return side * (inner + drift * (along - from)); }  // the low edge's
};

constexpr size_t kMaxRamps = 75;
constexpr float kPlatformStart = 3.0f * kScale;  // the start platform, along the first stretch
constexpr float kPlatformEnd = 15.0f * kScale;
constexpr float kPlatformTop = 1.5f * kScale;  // above the path at its middle: it is level, the path is not
constexpr float kDeckStart = 40.0f * kScale;    // the finish deck, along the last

enum class Pattern { Line, Zigzag, Drift, Pair };

// Ramps one after another along each stretch, with gaps to jump, in a pattern per stretch: all on one side,
// zigzagging from one side to the other, zigzagging while their low edges drift in or out, or in pairs facing each
// other across the tunnel. The side the last ramp was on carries on into the next stretch. Lengths start at
// minLength.
std::vector<Ramp> LayRamps(const std::vector<Stretch>& path, float minLength) {
    Random random{29};
    std::vector<Ramp> ramps;
    float side = 1;  // the last ramp's
    for (size_t i = 0; i < path.size(); ++i) {
        const Stretch& s = path[i];
        bool first = i == 0, last = i + 1 == path.size();
        float begin = first ? kPlatformEnd + 3 : 4.5f;
        float end = last ? kDeckStart - 9 : s.length - 4.5f;
        Pattern pattern = Pattern::Line;
        if (!first && !last) {
            const Pattern patterns[] = {Pattern::Line, Pattern::Zigzag, Pattern::Zigzag, Pattern::Zigzag, Pattern::Zigzag,
                                        Pattern::Zigzag, Pattern::Drift, Pattern::Drift, Pattern::Drift, Pattern::Drift,
                                        Pattern::Pair};
            pattern = patterns[(size_t)(random.Next() * std::size(patterns)) % std::size(patterns)];
        }

        std::vector<float2> slots;  // from and to
        for (float at = begin;;) {
            float length = random.Range(minLength, minLength + 12);
            if (at + length > end) {
                if (end - at >= 18) slots.push_back({at, end});
                break;
            }
            slots.push_back({at, at + length});
            at += length + random.Range(15, 24);
        }

        // Low edges far enough from the middle that switching sides is a long jump. Drifting ones go from nearer the
        // middle out, or the other way.
        float inner = random.Range(4.5f, 7.0f);
        float drift = 0;
        if (pattern == Pattern::Drift) {
            bool out = random.Next() < 0.5f;
            inner = out ? 3.5f : 7.0f;
            drift = (out ? 3.5f : -3.5f) / (end - begin);
        }
        if (pattern == Pattern::Line) side = random.Next() < 0.5f ? -1.0f : 1.0f;

        for (size_t k = 0; k < slots.size(); ++k) {
            if (pattern == Pattern::Zigzag || pattern == Pattern::Drift) side = -side;
            float run = random.Range(3.2f, 3.8f) * kScale;
            Ramp ramp{i, slots[k].x, slots[k].y, inner + drift * (slots[k].x - begin), drift, side, run, random.Range(50, 60)};
            ramps.push_back(ramp);
            if (pattern == Pattern::Pair) {
                ramp.side = -side;
                ramps.push_back(ramp);
            }
        }
    }
    return ramps;
}

// The rotation that turns X, Y and Z to x, y and z (unit and at right angles).
quat FromAxes(float3 x, float3 y, float3 z) {
    float trace = x.x + y.y + z.z;
    quat q;
    if (trace > 0) {
        float s = std::sqrt(trace + 1) * 2;
        q = {(y.z - z.y) / s, (z.x - x.z) / s, (x.y - y.x) / s, 0.25f * s};
    } else if (x.x > y.y && x.x > z.z) {
        float s = std::sqrt(1 + x.x - y.y - z.z) * 2;
        q = {0.25f * s, (y.x + x.y) / s, (z.x + x.z) / s, (y.z - z.y) / s};
    } else if (y.y > z.z) {
        float s = std::sqrt(1 + y.y - x.x - z.z) * 2;
        q = {(y.x + x.y) / s, 0.25f * s, (z.y + y.z) / s, (z.x - x.z) / s};
    } else {
        float s = std::sqrt(1 + z.z - x.x - y.y) * 2;
        q = {(z.x + x.z) / s, (z.y + y.z) / s, 0.25f * s, (x.y - y.x) / s};
    }
    return Normalize(q);
}

// A box under the four-cornered face from the edge p0 to p1 across to the edge q0 to q1, its top on the face.
Collider FaceBox(float3 p0, float3 p1, float3 q0, float3 q1) {
    constexpr float kThickness = 0.6f;
    float3 along = Normalize(p1 - p0);
    float3 across = (q0 + q1 - p0 - p1) * 0.5f;
    across = across - along * Dot(across, along);
    float width = Length(across);
    float3 x = across / width;
    float3 y = Cross(along, x);
    if (y.y < 0) y = -y;
    float3 z = Cross(x, y);
    float3 center = (p0 + p1 + q0 + q1) * 0.25f - y * (kThickness * 0.5f);
    return Collider::Box({width, kThickness, Length(p1 - p0)}, center, FromAxes(x, y, z));
}

// What a ramp placed at its stretch's start collides as: its slab's top as a flat box, or along a curve as boxes about 3 m long meeting edge to edge
// (a gap or an overlap between them would catch a sliding player).
std::vector<Collider> RampColliders(const Stretch& s, const Ramp& r) {
    std::vector<Collider> colliders;
    float h = r.run * std::tan(Radians(r.slope));
    int pieces = s.Curved() ? std::max(1, (int)std::ceil((r.to - r.from) / 3)) : 1;
    auto low = [&](float along) { return s.Place(r.Across(along), -h, along) - s.start; };
    auto high = [&](float along) { return s.Place(r.Across(along) + r.side * r.run, 0, along) - s.start; };
    for (int k = 0; k < pieces; ++k) {
        float a0 = r.from + (r.to - r.from) * k / pieces;
        float a1 = r.from + (r.to - r.from) * (k + 1) / pieces;
        colliders.push_back(FaceBox(low(a0), low(a1), high(a0), high(a1)));
    }
    return colliders;
}

// --- The run ----------------------------------------------------------------------------------------------------

// The player's body: the only character the scene has, made by the PlayerController (Frame::AddCharacter).
constexpr uint32_t kPlayerBody = 0;
constexpr float kEyes = 0.7f;  // the camera above the body's center, as PlayerController has it

// The stretch whose tunnel the point is in, or -1 out of all of them: below a floor, or far off.
int StretchAt(const std::vector<Stretch>& path, float3 p) {
    for (size_t i = 0; i < path.size(); ++i) {
        float3 a = path[i].Locate(p);
        if (a.z < -3 || a.z > path[i].length + 3) continue;
        float2 size = path[i].Size(a.z);
        if (std::fabs(a.x) > size.x + 6) continue;
        if (a.y < kCenterUp - size.y - 4.5f || a.y > kCenterUp + size.y + 6) continue;
        return (int)i;
    }
    return -1;
}

}  // namespace

int main(int argc, char** argv) {
    Scene scene;
    uint32_t rock = scene.AddMaterial(Pbr("CaveRock", "CaveRock", 6.0f, 0.8f));
    uint32_t wood = scene.AddMaterial(Pbr("RampWood", "RampWood", 6.0f));
    uint32_t iron = scene.AddMaterial(Pbr("Iron", "Iron", 1.5f, 0.45f));
    uint32_t glow = scene.AddMaterial(Glowing("Finish", {0.6f, 4.0f, 1.6f}));

    std::vector<Stretch> path = BuildPath();
    Shape tunnelShape = Shape::Load(ContentPath("examples/surf/shapes/cave_tunnel.slang"));
    for (size_t i = 0; i < path.size(); ++i) {
        const Stretch& s = path[i];
        ShapeParams params = {{"origin", s.start}, {"yaw", s.yaw}, {"length", s.length}, {"turn", s.turn},
                              {"grade", s.grade}, {"size0", s.size0}, {"size1", s.size1},
                              {"capStart", i == 0 ? 1u : 0u}, {"capEnd", i + 1 == path.size() ? 1u : 0u}};
        // At the stretch's start, so that its shape is evaluated near its own origin, where floats are precise.
        scene.Add(Object("Tunnel", {tunnelShape, params}, {rock}).At(s.start));
    }

    // As many ramps as fit, but at most kMaxRamps: longer ones until they do.
    std::vector<Ramp> ramps;
    for (float minLength = 18;; minLength += 1) {
        ramps = LayRamps(path, minLength);
        if (ramps.size() <= kMaxRamps) break;
    }
    Shape rampShape = Shape::Load(ContentPath("examples/surf/shapes/surf_ramp.slang"));
    for (const Ramp& r : ramps) {
        const Stretch& s = path[r.stretch];
        float2 widest = {std::max(s.Size(r.from).x, s.Size(r.to).x), std::max(s.Size(r.from).y, s.Size(r.to).y)};
        float nearest = std::min(r.inner, r.inner + r.drift * (r.to - r.from));
        ShapeParams params = {{"yaw", s.yaw}, {"length", s.length}, {"turn", s.turn},
                              {"grade", s.grade}, {"from", r.from}, {"to", r.to}, {"across", r.Across(r.from)},
                              {"drift", r.side * r.drift}, {"side", r.side}, {"run", r.run}, {"rise", 0.0f},
                              {"slope", r.slope}, {"legDepth", widest.y - kCenterUp + kNoiseAmplitude + 1},
                              {"wall", widest.x + kNoiseAmplitude + 1 - nearest}};
        Object ramp("Ramp", {rampShape, params}, {wood, iron});
        ramp.colliders = RampColliders(s, r);
        scene.Add(ramp.At(s.start));
    }

    // The start platform and the finish deck: wooden blocks standing on the floor.
    auto block = [&](const Stretch& s, float from, float to, float top, float margin) {
        float2 size = s.Size((from + to) * 0.5f);
        float bottom = kCenterUp - size.y - 4.5f;
        float3 extent = {2 * (size.x - margin), top - bottom, to - from};
        Object deck("Deck", Primitives::Box(extent), {wood});
        deck.colliders = {Collider::Box(extent)};
        scene.Add(deck.At(s.Place(0, (top + bottom) * 0.5f, (from + to) * 0.5f), s.yaw));
    };
    const Stretch& first = path.front();
    const Stretch& last = path.back();
    block(first, kPlatformStart, kPlatformEnd, kPlatformTop, 3 * kScale);
    block(last, kDeckStart, last.length - 3, -6 * kScale, 2.5f * kScale);

    // The finish: a glowing ring standing on the deck, across the tunnel.
    constexpr float kRingRadius = 7.5f * kScale;
    float3 ringCenter = last.Place(0, -6 * kScale + kRingRadius + 0.5f, kDeckStart + 6);
    Object ring("FinishRing", Primitives::Torus(kRingRadius, 0.3f * kScale), {glow});
    ring.local.position = ringCenter;
    float3 acrossAxis = {std::cos(Radians(last.yaw)), 0, -std::sin(Radians(last.yaw))};
    ring.local.rotation = AxisAngle(acrossAxis, kPi * 0.5f);  // its plane across the tunnel
    scene.Add(ring);
    scene.AddPointLight(ringCenter, {6, 30, 12}, 30 * kScale, 0.45f);

    // Hanging lamps down the whole cave, from one side of the ceiling and then the other, low over the ramps, on
    // cords long enough to reach into the highest ceiling.
    constexpr float kLampPitch = 42.0f * kScale;
    constexpr float kBulbUp = 7.0f;  // above the path, where the ramps' high edges are
    constexpr float kCord = kCenterUp + 12.5f * kScale + kNoiseAmplitude + 1.5f - kBulbUp;
    Object lamp = Objects::HangingLamp(scene, kCord, {32.0f, 25.6f, 16.8f});
    int lamps = 0;
    for (const Stretch& s : path) {
        for (float along = kLampPitch * 0.5f; along < s.length; along += kLampPitch, ++lamps) {
            float2 size = s.Size(along);
            float3 bulb = s.Place((lamps % 2 == 0 ? 0.45f : -0.45f) * size.x, kBulbUp, along);
            scene.Add(lamp.At(bulb));
            scene.AddPointLight(bulb, {192, 144, 92}, 128, Objects::kHangingLampBulbRadius);
        }
    }
    std::printf("Surf: %zu tunnel sections, %zu ramps, %d lamps\n", path.size(), ramps.size(), lamps);

    // No sky reaches the cave: a faint ambient light in its place.
    scene.environment.sky = "";
    scene.environment.ambient = {0.15f, 0.147f, 0.142f};
    scene.environment.fogDensity = 0.0001f;

    // At the platform's edge, looking down at the first ramp.
    float3 eyes = first.Place(0, 0, kPlatformEnd - 0.8f);
    eyes.y = first.Place(0, kPlatformTop, (kPlatformStart + kPlatformEnd) * 0.5f).y + 0.9f + kEyes;
    scene.AddCamera(eyes, first.Place(0, -4, 70));

    enum class Run { Waiting, Running, Finished };
    Run run = Run::Waiting;
    float started = 0, time = 0, best = 0;
    float startYaw = 0;
    int stage = 0;

    AppSettings settings{.title = "Surf", .maxSteps = 256, .maxDistance = 200.0f, .exposure = 0.5f, .haze = 0.0005f,
                         .hazeColor = {0.08f, 0.065f, 0.05f}};  // a dark, warm haze, as the cave's air
    PlayerController player(scene.Add(PlayerAvatar(scene)), Collider::Capsule(0.3f, 1.8f));
    // The map goes down from the origin: only below the finish's floor is out of it. Falling off a ramp is caught
    // sooner, below the tunnel's floor (StretchAt).
    player.respawnHeight = last.Place(0, 0, last.length).y - 40;
    return RunApp(argc, argv, scene, settings, [&](Frame& frame) {
        if (frame.sceneStarted) startYaw = frame.camera.yaw;
        player.Update(frame);
        if (frame.scripted || player.Mode() == PlayerMode::FreeFly) return;

        float3 body = frame.BodyPosition(kPlayerBody);
        int at = StretchAt(path, body);
        if (at < 0) {
            // Fell off: back to the start.
            frame.TeleportBody(kPlayerBody, eyes - float3{0, kEyes, 0});
            frame.camera.yaw = startYaw;
            frame.camera.pitch = 0;
            run = Run::Waiting;
            stage = 0;
            return;
        }
        stage = at;
        float3 a = path[at].Locate(body);
        if (run == Run::Waiting && (at > 0 || a.z > kPlatformEnd)) {
            run = Run::Running;
            started = frame.time;
        }
        if (run == Run::Running) {
            time = frame.time - started;
            if (at + 1 == (int)path.size() && a.z > kDeckStart + 6) {
                run = Run::Finished;
                if (best == 0 || time < best) best = time;
            }
        }

        ImGui::SetNextWindowPos({ImGui::GetIO().DisplaySize.x - 10, 10}, ImGuiCond_Always, {1, 0});
        ImGui::Begin("Surf", nullptr, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoInputs);
        ImGui::Text("Section %d / %zu   %d:%05.2f", stage + 1, path.size(), (int)time / 60, std::fmod(time, 60.0f));
        if (run == Run::Finished) ImGui::Text("Finished!");
        if (best > 0) ImGui::Text("Best %d:%05.2f", (int)best / 60, std::fmod(best, 60.0f));
        ImGui::End();
    });
}
