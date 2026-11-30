// Kinematic Objects: 33 balls dropped into a bowl, a half sphere hollowed out of a block sunk level with the floor,
// where they roll around and knock into each other. Jolt does not simulate them: update moves them (gravity, rolling
// on the bowl's inside, bouncing off each other), and their colliders, kinematic bodies, follow and push the player.
// Jump into the bowl and let the balls run into you; its sides are too steep to climb, so F3 flies out. R drops the
// balls again; F1 to F3 choose how to move.

#include "Engine.h"

#include <algorithm>
#include <cmath>

namespace {

// The bowl: a half sphere kRadius across, its center level with the floor, in a block kMargin bigger all around.
constexpr float kRadius = 4.0f;
constexpr float kMargin = 0.5f;
constexpr float kHalf = kRadius + kMargin;  // half the block's width
constexpr float kFloorSize = 30.0f;

constexpr float kBallRadius = 0.3f;
constexpr float kGravity = 9.81f;
constexpr float kRestitution = 0.25f;     // of the speed into the bowl, when a ball lands
constexpr float kBallRestitution = 0.6f;  // of the speed between two balls that meet
constexpr float kRollingDrag = 0.05f;     // per second

// The bowl as flat boxes: rings of them tangent to the inside, from the bottom up to the rim, about 0.8 m wide with
// their top faces on the inside; and strips 0.1 m deep over the block's top where the hollow is not.
std::vector<Collider> BowlColliders() {
    std::vector<Collider> colliders;
    const float thick = 0.2f;
    const int rings = 12;
    const float step = 0.5f * kPi / rings;
    for (int ring = 0; ring < rings; ++ring) {
        float tilt = (ring + 0.5f) * step;  // from straight down
        float around = 2 * kPi * kRadius * std::sin(tilt + step * 0.5f);
        int count = std::max(6, (int)std::ceil(around / 0.8f));
        for (int i = 0; i < count; ++i) {
            // Tilted up the bowl's side about Z, then turned about Y to its place in the ring.
            quat rotation = AxisAngle({0, 1, 0}, 2 * kPi * i / count) * AxisAngle({0, 0, 1}, tilt);
            float3 center = Rotate(rotation, {0, -(kRadius + thick * 0.5f), 0});
            colliders.push_back(Collider::Box({kRadius * step + 0.05f, thick, around / count + 0.05f}, center, rotation));
        }
    }
    const float row = 0.1f;
    for (float z0 = -kHalf; z0 < kHalf - 1e-3f; z0 += row) {
        float z1 = z0 + row;
        float nearest = z0 <= 0 && z1 >= 0 ? 0 : std::min(std::abs(z0), std::abs(z1));
        float z = (z0 + z1) * 0.5f;
        if (nearest >= kRadius) {
            colliders.push_back(Collider::Box({2 * kHalf, thick, row}, {0, -thick * 0.5f, z}));
            continue;
        }
        // Outside the hollow all along the row: past where its nearest edge meets the circle.
        float inner = std::sqrt(kRadius * kRadius - nearest * nearest);
        if (inner >= kHalf) continue;
        for (float side : {-1.0f, 1.0f})
            colliders.push_back(Collider::Box({kHalf - inner, thick, row}, {side * (kHalf + inner) * 0.5f, -thick * 0.5f, z}));
    }
    return colliders;
}

// A ball, moved by hand: it falls, lands in the bowl and rolls on its inside without slipping. Outside the bowl, the
// floor holds it up.
struct Ball {
    float3 position;
    float3 velocity;
    float3 spin;  // radians per second, about its axis
    quat rotation;

    void Step(float dt) {
        float distance = Length(position);  // from the half sphere's center
        float reach = kRadius - kBallRadius;  // the ball's center on the inside
        bool overBowl = Length(float3{position.x, 0, position.z}) < kRadius;
        if (overBowl && position.y <= 0 && distance >= reach) {
            // On the inside: held to it, the speed into it lost to a small bounce, and pulled along it by gravity. A
            // rolling ball gets 5/7 of it; the rest spins the ball up.
            float3 out = position * (1.0f / distance);
            position = out * reach;
            float into = Dot(velocity, out);
            if (into > 0) velocity = velocity - out * (into * (1 + kRestitution));
            float3 gravity = {0, -kGravity, 0};
            velocity = velocity + (gravity - out * Dot(gravity, out)) * (5.0f / 7.0f * dt);
            velocity = velocity * std::exp(-kRollingDrag * dt);
            // Rolling: the point touching the bowl, out of the center by the radius, stands still.
            spin = Cross(velocity, out) * (1.0f / kBallRadius);
        } else if (!overBowl && position.y <= kBallRadius) {
            position.y = kBallRadius;
            velocity.y = std::max(velocity.y, 0.0f);
            velocity = velocity * std::exp(-kRollingDrag * dt);
            spin = Cross(velocity, {0, -1, 0}) * (1.0f / kBallRadius);
        } else {
            velocity.y -= kGravity * dt;
        }
        position = position + velocity * dt;
        float turn = Length(spin) * dt;
        if (turn > 0) rotation = Normalize(AxisAngle(spin, turn) * rotation);
    }
};

// Balls that overlap are pushed apart, half each, and bounce off each other: they weigh the same.
void Collide(std::vector<Ball>& balls) {
    for (size_t i = 0; i < balls.size(); ++i) {
        for (size_t j = i + 1; j < balls.size(); ++j) {
            Ball& a = balls[i];
            Ball& b = balls[j];
            float3 between = b.position - a.position;
            float distance = Length(between);
            if (distance >= 2 * kBallRadius || distance < 1e-6f) continue;
            float3 normal = between * (1.0f / distance);
            float push = (2 * kBallRadius - distance) * 0.5f;
            a.position = a.position - normal * push;
            b.position = b.position + normal * push;
            float closing = Dot(b.velocity - a.velocity, normal);
            if (closing >= 0) continue;
            float impulse = -(1 + kBallRestitution) * closing * 0.5f;
            a.velocity = a.velocity - normal * impulse;
            b.velocity = b.velocity + normal * impulse;
        }
    }
}

// The balls start on a spiral over the bowl, at four heights, swirling around it.
void Drop(std::vector<Ball>& balls) {
    for (size_t i = 0; i < balls.size(); ++i) {
        float angle = 2.4f * (float)i;
        float out = 0.5f * std::sqrt((float)i + 0.5f);
        float3 along = {std::cos(angle), 0, std::sin(angle)};
        balls[i].position = along * out + float3{0, 1.0f + 0.8f * (float)(i % 4), 0};
        balls[i].velocity = Cross({0, 1, 0}, along) * 1.5f;
        balls[i].spin = {};
    }
}

// Each ball's material: every color texture at hand, from the gallery, hall, materials, courtyard and city examples
// (see CMakeLists.txt) and the object library.
std::vector<uint32_t> BallMaterials(Scene& scene) {
    struct Texture {
        const char* stem;
        bool pbr;  // with _ORM and _Normal maps
    };
    const Texture textures[] = {
        {"Checker", false}, {"Concrete", false}, {"BeamWood", false}, {"FloorTiles", false}, {"Marble", false},
        {"MetalPlates", false}, {"Plaster", false}, {"Bark", true}, {"Brick", true}, {"MossRock", true},
        {"Parquet", true}, {"RustyMetal", true}, {"BarkPine002", false}, {"ClayRoofTiles02", false},
        {"CobblestoneFloor01", false}, {"Grass005", false}, {"Hedge001", false}, {"MarbleWhite006", false},
        {"WhiteSandstoneBricks03", false}, {"Asphalt02", false}, {"BricksTerracotta003", false}, {"Concrete016", false},
        {"ConcreteBlocks004", false}, {"ConcreteTileFacade", false}, {"ExteriorWallCladding03", false},
        {"WhiteStuccoWall01", false}, {"crate/CrateWood", false}, {"chair/DarkWood", false},
        {"dining_table/TableWood", false}, {"knight/Cloth", false}, {"knight/Leather", false}, {"knight/Steel", false},
        {"wall_with_doorway/Brick", false},
    };
    std::vector<uint32_t> materials;
    for (const Texture& texture : textures)
        materials.push_back(scene.AddMaterial(texture.pbr ? Pbr(texture.stem, texture.stem, 0.5f) : Textured(texture.stem, texture.stem, 0.5f, 0.6f)));
    return materials;
}

}  // namespace

int main(int argc, char** argv) {
    Scene scene;
    uint32_t concrete = scene.AddMaterial(Textured("Concrete", "Concrete", 2, 0.85f));
    uint32_t glaze = scene.AddMaterial(Plain("Glaze", {0.75f, 0.8f, 0.85f}, 0.35f));

    // The floor around the bowl's block: four slabs, top at y = 0, leaving the block's square open.
    float side = (kFloorSize - 2 * kHalf) * 0.5f;
    float offset = kHalf + side * 0.5f;
    for (float sign : {-1.0f, 1.0f}) {
        Object northSouth("Floor", Primitives::Box({kFloorSize, 1, side}), {concrete});
        northSouth.colliders = {Collider::Box({kFloorSize, 1, side})};
        scene.Add(northSouth.At({0, -0.5f, sign * offset}));
        Object eastWest("Floor", Primitives::Box({side, 1, 2 * kHalf}), {concrete});
        eastWest.colliders = {Collider::Box({side, 1, 2 * kHalf})};
        scene.Add(eastWest.At({sign * offset, -0.5f, 0}));
    }

    ShapeParams bowlParams = {{"radius", kRadius}, {"margin", kMargin}};
    Object bowl("Bowl", {Shape::Load(ContentPath("examples/kinematic/shapes/bowl.slang")), bowlParams}, {glaze});
    bowl.colliders = BowlColliders();
    scene.Add(bowl);

    // The balls: dynamic, as they move, and kinematic, so their colliders move with them.
    std::vector<uint32_t> materials = BallMaterials(scene);
    std::vector<Ball> balls(materials.size());
    Drop(balls);
    std::vector<uint32_t> ballObjects;
    for (size_t i = 0; i < balls.size(); ++i) {
        Object ball("Ball", Primitives::Sphere(kBallRadius), {materials[i]});
        ball.dynamic = true;
        ball.kinematic = true;
        ball.colliders = {Collider::Box({2 * kBallRadius, 2 * kBallRadius, 2 * kBallRadius})};
        ballObjects.push_back(scene.Add(ball.At(balls[i].position)));
    }

    scene.AddCamera({0, 2.5f, 9}, {0, -1.5f, 0});

    return RunApp(argc, argv, scene, {.title = "Kinematic"}, [&](Frame& frame) {
        if (frame.KeyPressed(ScanCode::R)) Drop(balls);
        // Small steps, so the landings, the rolling and the knocks stay smooth at any frame rate; a long frame
        // (loading) is cut short, as the physics step is.
        float dt = std::min(frame.dt, 1.0f / 20.0f);
        int steps = std::max(1, (int)std::ceil(dt / 0.002f));
        for (int i = 0; i < steps; ++i) {
            for (Ball& ball : balls) ball.Step(dt / steps);
            Collide(balls);
        }
        for (size_t i = 0; i < balls.size(); ++i) {
            Object& object = frame.scene.objects[ballObjects[i]];
            object.local.position = balls[i].position;
            object.local.rotation = balls[i].rotation;
        }
    });
}
