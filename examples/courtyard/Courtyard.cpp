#include "Courtyard.h"

#include "core/MaterialBuilders.h"
#include "shapes/Shapes.h"

namespace {

// Half the courtyard's width: the buildings' courtyard faces are this far from the center.
constexpr float kHalf = 20;
constexpr float kWingDepth = 8;
constexpr float kEavesHeight = 12;
// Where the wings' and towers' centers are: the middle of the wings' depth.
constexpr float kRing = kHalf + kWingDepth / 2;

// --- The garden: four lawns, each its own Objects ------------------------------------------------
//
// Each lawn and its hedges are modeled in place in the +Z half, on the sx side of X (1 or -1), and
// turned 180 degrees about the center for the opposite lawn in the -Z half (AddWithOpposite). Every
// part is its own compact Object: one spanning the garden would be marched across all of it.

// Where a lawn starts from the center (the cross path is twice this wide) and ends (the border is the rest).
constexpr float kLawnFrom = 2;
constexpr float kLawnTo = kHalf - 2.5f;
constexpr float kLawnSize = kLawnTo - kLawnFrom;
constexpr float kLawnCenter = (kLawnFrom + kLawnTo) / 2;

// The round plaza in the middle, cut out of the lawns' inner corners.
constexpr float kPlazaRadius = 7;

// The room the gatehouse's stairs take out of a lawn and its hedges: up to 5.6 m off the middle,
// from 12.4 m out.
Shape StairsRoom(float sx) { return Sdf::Box(5.6f, 4, 7.6f).Move(sx * 2.8f, 0, 16.2f); }

// Adds shape, modeled in place, as an Object with its origin at the shape's center, and a copy
// turned 180 degrees about the courtyard's center.
void AddWithOpposite(Scene& scene, const char* name, const Shape& shape, std::vector<uint32_t> materials) {
    float3 center = shape.Bounds().Center();
    Object object(name, shape.Move(-center.x, -center.y, -center.z), std::move(materials));
    scene.Add(object.At(center));
    scene.Add(object.At({-center.x, center.y, -center.z}, 180));
}

Shape Lawn(float sx) {
    return Sdf::Box(kLawnSize, 0.1f, kLawnSize).Move(sx * kLawnCenter, 0, kLawnCenter).Subtract(Sdf::Cylinder(kPlazaRadius, 1).Union(StairsRoom(sx)));
}

// The hedge around a lawn, 1.1 m tall and 0.9 m thick, in parts: its four sides, then its curve
// along the plaza in two halves, which overlap so that each half's box stays small.
std::vector<Shape> Hedges(float sx) {
    constexpr float height = 1.1f;
    constexpr float thickness = 0.9f;
    constexpr float rounding = 0.3f;
    // Bumpy, like clipped leaves.
    auto finish = [](const Shape& part) { return part.Displace(0.04f, 11); };
    Shape cutters = Sdf::Cylinder(kPlazaRadius, 3).Union(StairsRoom(sx));
    // A side from (x0, z0) to (x1, z1) (x on the +X side), cut where it runs into the plaza or the
    // stairs. The boxes stop a little past those cuts: a cut does not shrink a shape's bounds.
    auto side = [&](float x0, float z0, float x1, float z1) {
        return finish(Sdf::Box(x1 - x0, height, z1 - z0, rounding).Move(sx * (x0 + x1) / 2, height / 2, (z0 + z1) / 2).Subtract(cutters));
    };
    // The plaza cuts the near sides from about 6.4 m out, the stairs the west and south ones at 12.4
    // and 5.6 m. The sides overlap at the corners.
    constexpr float nearSide = kLawnFrom + thickness;
    constexpr float farSide = kLawnTo - thickness;
    std::vector<Shape> parts = {
        side(kLawnFrom, 6.0f, nearSide, 12.6f),           // along the cross path's north-south arm
        side(farSide, kLawnFrom, kLawnTo, kLawnTo),       // along the border, by the east or west wing
        side(6.0f, kLawnFrom, kLawnTo, nearSide),         // along the cross path's east-west arm
        side(5.4f, farSide, kLawnTo, kLawnTo),            // along the border, by the gatehouse's wing
    };
    Shape curve = Sdf::Cylinder(kPlazaRadius + thickness, height, rounding).Subtract(Sdf::Cylinder(kPlazaRadius, 2)).Move(0, height / 2, 0);
    // Every point of the curve has x or z under 5.6 m, so these two boxes take it all between them.
    parts.push_back(finish(curve.Intersect(Sdf::Box(3.6f, 2, 3.6f).Move(sx * 3.8f, 0, 6.2f))));
    parts.push_back(finish(curve.Intersect(Sdf::Box(3.6f, 2, 3.6f).Move(sx * 6.2f, 0, 3.8f))));
    return parts;
}

// Two shrubs at a tree's foot.
Shape Shrubs() {
    return Sdf::SmoothUnion(0.25f, {
                                       Sdf::Sphere(0.8f).Move(1.05f, 0.15f, 0.4f),
                                       Sdf::Sphere(0.68f).Move(-0.8f, 0.1f, -0.85f),
                                   });
}

// A small tree: a tapering trunk with two twigs under a lumpy crown of five blended clumps.
// Bark slot 0, leaves slot 1.
Shape SmallTree() {
    Shape trunk = Sdf::Union({
        Sdf::Cone(2.8f, 0.24f, 0.13f).Move(0, 1.4f, 0),
        Sdf::Cone(0.4f, 0.4f, 0.22f).Move(0, 0.2f, 0),
        Sdf::Cone(1.3f, 0.09f, 0.04f).RotateZ(-45).Move(0.45f, 2.3f, 0),
        Sdf::Cone(1.1f, 0.08f, 0.04f).RotateX(40).Move(0, 2.1f, 0.35f),
    });
    Shape crown = Sdf::SmoothUnion(0.4f, {
                                             Sdf::Sphere(1.3f).Move(0, 3.4f, 0),
                                             Sdf::Sphere(0.85f).Move(0.95f, 3.0f, 0.4f),
                                             Sdf::Sphere(0.8f).Move(-0.8f, 3.15f, 0.65f),
                                             Sdf::Sphere(0.85f).Move(-0.25f, 3.6f, -0.85f),
                                             Sdf::Sphere(0.72f).Move(0.3f, 4.25f, 0.2f),
                                         });
    return trunk.Union(crown.Union(Shrubs()).Displace(0.07f, 7).Slot(1));
}

// A big tree, about 7.5 m tall before scaling: the trunk forks into two great limbs, with a third
// lower down, each carrying its own clump of leaves, so the limbs show between them.
Shape BigTree() {
    // The limbs are cones turned off the vertical, their bases on the trunk; each ends in a clump.
    Shape trunk = Sdf::Union({
        Sdf::Cone(3.4f, 0.34f, 0.2f).Move(0, 1.7f, 0),
        Sdf::Cone(0.5f, 0.55f, 0.3f).Move(0, 0.25f, 0),
        Sdf::Cone(2.6f, 0.17f, 0.07f).RotateZ(-38).Move(0.8f, 4.3f, 0),
        Sdf::Cone(2.4f, 0.16f, 0.07f).RotateZ(34).Move(-0.67f, 4.2f, 0),
        Sdf::Cone(1.6f, 0.1f, 0.04f).RotateX(-50).Move(0, 2.91f, -0.61f),
    });
    Shape clumps = Sdf::Union({
        Sdf::SmoothUnion(0.35f, {Sdf::Sphere(1.3f).Move(1.9f, 5.9f, 0.2f), Sdf::Sphere(0.9f).Move(2.6f, 5.4f, -0.6f), Sdf::Sphere(0.85f).Move(1.3f, 6.6f, -0.3f)}),
        Sdf::SmoothUnion(0.35f, {Sdf::Sphere(1.2f).Move(-1.6f, 5.8f, 0.1f), Sdf::Sphere(0.9f).Move(-2.3f, 5.3f, 0.7f), Sdf::Sphere(0.8f).Move(-1, 6.5f, 0.5f)}),
        Sdf::SmoothUnion(0.3f, {Sdf::Sphere(0.8f).Move(0.1f, 3.8f, -1.6f), Sdf::Sphere(0.6f).Move(0.5f, 4.1f, -2.1f)}),
        Sdf::Sphere(1).Move(0.2f, 6.8f, 0),
    });
    return trunk.Union(clumps.Union(Shrubs()).Displace(0.08f, 6).Slot(1));
}

// Two trees per lawn, each its own Object, the east half's four mirrored into the west half. Bark
// slot 0, leaves slot 1. The two kinds of tree are two shapes: where each stands, how it leans and
// turns and how big it is are the Objects' own.
void AddTrees(Scene& scene, std::vector<uint32_t> materials) {
    struct Spot {
        bool big;
        float x, z, size, lean, yaw;  // lean about Z, then turn about Y, degrees
    };
    const Spot spots[] = {
        {true, 13.5f, 7, 1.35f, 3, 30},
        {false, 7.5f, 13, 0.75f, -7, 115},
        {false, 13.5f, -7, 1, 5, 200},
        {true, 7.5f, -13, 1.15f, -4, 290},
    };
    Object small("Tree", SmallTree(), materials);
    Object big("Tree", BigTree(), materials);
    for (const Spot& spot : spots) {
        // The west copy leans and turns the other way, like a mirror image (the tree itself is not mirrored).
        for (float sx : {1.0f, -1.0f}) {
            Object tree = (spot.big ? big : small).At({sx * spot.x, 0, spot.z});
            tree.local.rotation = AxisAngle({0, 1, 0}, Radians(sx * spot.yaw)) * AxisAngle({0, 0, 1}, Radians(sx * spot.lean));
            tree.local.scale = spot.size;
            scene.Add(tree);
        }
    }
}

// --- The fountain -------------------------------------------------------------------------------

// The top of the plinth rising out of the fountain's bowl.
constexpr float kPlinthTop = 2.95f;

// A two-tier marble fountain: a wide basin with a rounded rim on a step, and a bowl on a fluted
// pedestal, with a plinth rising out of the bowl.
Shape Fountain() {
    Shape step = Sdf::Cylinder(3.6f, 0.15f, 0.04f).Move(0, 0.075f, 0);
    Shape basin = Sdf::Cylinder(3.2f, 0.7f).Move(0, 0.35f, 0).Subtract(Sdf::Cylinder(2.9f, 1).Move(0, 0.85f, 0));
    Shape rim = Sdf::Torus(3.05f, 0.18f).Move(0, 0.7f, 0);
    Shape pedestal = Shapes::FlutedColumn(0.35f, 2.1f, 12);
    Shape bowl = Sdf::Cone(0.5f, 0.35f, 1.3f).Move(0, 2.3f, 0).Subtract(Sdf::Cylinder(1.15f, 0.5f).Move(0, 2.6f, 0));
    Shape bowlRim = Sdf::Torus(1.22f, 0.08f).Move(0, 2.55f, 0);
    Shape plinth = Sdf::Union({
        Sdf::Cylinder(0.45f, kPlinthTop - 2.1f).Move(0, (kPlinthTop + 2.1f) / 2, 0),
        Sdf::Cylinder(0.85f, 0.2f, 0.04f).Move(0, kPlinthTop - 0.1f, 0),
    });
    return Sdf::Union({step, basin, rim, pedestal, bowl, bowlRim, plinth});
}

// --- The buildings, modeled at the origin with their courtyard face toward -Z --------------------

// How high the wings' ground-floor rooms are inside: the upper floor starts here.
constexpr float kCeiling = 5.3f;
// Where a wing's rooms end along it (both ways): short of the corner towers.
constexpr float kRoomsEnd = 19;
// Where a wing's two partitions stand along it (both ways), between the arcade's second and third bays.
constexpr float kPartition = 10;
// The walls' thickness.
constexpr float kWall = 0.8f;

// The north wing's upper corridor, behind its open windows: its floor, its ceiling, and how deep it is.
constexpr float kGalleryFloor = 5.85f;
constexpr float kGalleryTop = 11.3f;
constexpr float kGalleryDepth = 2.4f;

// Eight bays 5 m apart across a wing's courtyard face, 2.5 m off the middle, so none is half hidden:
// the two middle ones are behind the gatehouse, and the outer ones end 1 m short of the corners.
Shape Bays(const Shape& shape) {
    return Sdf::Union({shape.Move(2.5f, 0, 0), shape.Move(7.5f, 0, 0), shape.Move(12.5f, 0, 0), shape.Move(17.5f, 0, 0)}).Mirror(true);
}

// A wing 48 m long (corner tower center to corner tower center): stone (slot 0) with an arcade of
// eight pointed arches on the ground floor and a row of gothic windows (glass, slot 2) above them,
// a cornice, a gable roof (slot 1) and two chimneys. Behind the arcade, the ground floor is three
// rooms, kCeiling high and 6.4 m deep, out to kRoomsEnd: two partitions with pointed doorways divide
// them. The building stands on a 0.5 m slab, their floor. Battlements run along both eaves, and four
// dormers stand in the roof's courtyard side. With gallery, the upper floor has a corridor behind
// the windows, which are open into it.
Shape Wing(bool gallery = false) {
    constexpr float length = 2 * kRing;
    constexpr float face = -kWingDepth / 2;
    Shape body = Sdf::Box(length, kEavesHeight + 0.5f, kWingDepth).Move(0, (kEavesHeight - 0.5f) / 2, 0);
    Shape rooms = Sdf::Box(2 * kRoomsEnd, kCeiling, kWingDepth - 2 * kWall).Move(0, kCeiling / 2, 0);
    Shape partitions = Sdf::Box(0.6f, kCeiling, kWingDepth - 2 * kWall)
                           .Move(kPartition, kCeiling / 2, 0)
                           .Subtract(Shapes::PointedArch(1.6f, 2, 1).RotateY(90).Move(kPartition, 0, 0))
                           .Mirror(true);

    // The arches reach 2.6 + 2.6 = 5.2 m; the windows (2.45 m tall) sit a little below the middle of
    // the upper floor (5.7 to 11.6 m).
    Shape arcade = Bays(Shapes::PointedArch(3, 2.6f, 3).Move(0, 0, face));
    constexpr float sill = 6.9f;
    // With a gallery, the windows go through the wall into it, unglazed. (Reaching well into the
    // gallery: cuts that only just meet leave a false surface along their seam.)
    Shape windows = Bays(Shapes::PointedArch(1.1f, 1.5f, gallery ? 2 * kWall + 1 : 0.8f).Move(0, sill, face));
    std::vector<Shape> cuts = {rooms, arcade, windows};
    std::vector<Shape> parts = {partitions};
    if (gallery) {
        cuts.push_back(Sdf::Box(2 * kRoomsEnd, kGalleryTop - kGalleryFloor, kGalleryDepth)
                           .Move(0, (kGalleryTop + kGalleryFloor) / 2, face + kWall + kGalleryDepth / 2));
    } else {
        parts.push_back(Bays(Shapes::PointedArch(1.1f, 1.5f, 0.1f).Move(0, sill, face + 0.35f)).Slot(2));
    }

    Shape trim = Sdf::Box(length, 0.45f, kWingDepth + 0.6f).Move(0, kEavesHeight - 0.2f, 0);
    Shape roof = Shapes::Prism(kWingDepth + 1, 5, length).RotateY(90).Move(0, kEavesHeight + 2.5f, 0).Slot(1);
    Shape chimneys = Sdf::Box(1, 3.5f, 1.2f).Move(12, kEavesHeight + 3.5f, 1.5f).Mirror(true);

    // Battlements along both eaves: a parapet with merlons every 1.8 m.
    Shape merlons = Sdf::Box(0.9f, 0.8f, 0.45f).Move(0, kEavesHeight + 1, 0).Repeat({1.8f, 0, 0}, {13, 0, 0});
    Shape parapet = Sdf::Box(length, 0.6f, 0.45f).Move(0, kEavesHeight + 0.3f, 0);
    Shape battlements = parapet.Union(merlons).Move(0, 0, face - 0.075f).Mirror(false, false, true);
    // Four gabled dormers on the courtyard side of the roof, each with a small pointed window.
    Shape dormer = Sdf::Union({
        Sdf::Box(1.6f, 1.8f, 2.4f).Move(0, 13.9f, -2.2f).Subtract(Shapes::PointedArch(0.8f, 0.7f, 0.6f).Move(0, 13.2f, -3.4f)),
        Shapes::PointedArch(0.8f, 0.7f, 0.05f).Move(0, 13.2f, -3.25f).Slot(2),
        Shapes::Prism(1.9f, 0.8f, 2.6f).Move(0, 15.2f, -2.2f).Slot(1),
    });
    Shape dormers = dormer.Move(7.5f, 0, 0).Union(dormer.Move(17.5f, 0, 0)).Mirror(true);

    parts.insert(parts.begin(), body.Subtract(Sdf::Union(cuts)));
    parts.insert(parts.end(), {trim, roof, chimneys, battlements, dormers});
    return Sdf::Union(parts);
}

// The gatehouse's measures: its height, its front, the height of its doorway's floor, and its steps.
constexpr float kGateHeight = 17;
constexpr float kGateFront = -kWingDepth / 2 - 4;
constexpr float kThreshold = 1.2f;
constexpr float kRise = 0.15f;
constexpr int kSteps = 7;
constexpr float kTread = 0.45f;
constexpr float kInnerTread = 0.25f;

// How wide the ith step down from the doorway is (1 the top one): they fan out.
float StepWidth(int i) { return 6 + 0.3f * i; }

// A gatehouse 10 m wide and 17 m tall, standing 4 m out of its wing's courtyard face: an open
// pointed-arch doorway under a tall gothic window (slot 2), a gable roof (slot 1) facing the
// courtyard, and a pinnacle at each front corner. The doorway is 1.2 m up a grand flight of seven
// steps fanning out to 8.1 m wide, flanked at the bottom by two urns of flowers on plinths (urn
// slot 3, bush slot 4, flowers slot 5). Inside, a hall 7.6 x 3.3 m and 7 m high: a landing, then
// seven steps down to the wing, whose two middle arches open into its rooms. Behind its face the
// gatehouse only rises above the wing's rooms.
Shape Gatehouse() {
    constexpr float front = kGateFront;
    constexpr float face = -kWingDepth / 2;
    Shape body = Sdf::Union({
        Sdf::Box(10, kGateHeight, 4).Move(0, kGateHeight / 2, front + 2),
        Sdf::Box(10, kGateHeight - kCeiling, 4).Move(0, (kGateHeight + kCeiling) / 2, face + 2),
    });
    Shape hall = Sdf::Box(7.6f, 7, 3.3f).Move(0, 3.5f, front + kWall + 1.65f);
    Shape doorway = Shapes::PointedArch(3.6f, 3.4f, 3).Move(0, 0, front);
    Shape window = Shapes::PointedArch(2.4f, 3.2f, 1).Move(0, 8, front);
    Shape glass = Shapes::PointedArch(2.4f, 3.2f, 0.1f).Move(0, 8, front + 0.45f).Slot(2);
    Shape roof = Shapes::Prism(10.6f, 5, 4.6f).Move(0, kGateHeight + 2.5f, front + 2).Slot(1);
    Shape pinnacle = Sdf::Box(0.9f, kGateHeight + 1.5f, 0.9f).Move(0, (kGateHeight + 1.5f) / 2, 0).Union(Sdf::Cone(2.5f, 0.5f).Move(0, kGateHeight + 2.75f, 0));
    Shape pinnacles = pinnacle.Move(5, 0, front).Mirror(true);

    // Outside, each step runs back under the ones above it; inside, a landing and seven steps down.
    std::vector<Shape> steps, innerSteps;
    for (int i = 1; i <= kSteps; ++i) {
        float height = kThreshold - i * kRise;
        steps.push_back(Sdf::Box(StepWidth(i), height, i * kTread).Move(0, height / 2, front - i * kTread / 2));
        innerSteps.push_back(Sdf::Box(7.6f, height, kInnerTread).Move(0, height / 2, front + 2 + (i - 0.5f) * kInnerTread));
    }
    Shape landing = Sdf::Box(7.6f, kThreshold, 2).Move(0, kThreshold / 2, front + 1);
    float bottom = front - kSteps * kTread;
    Shape urn = Sdf::Box(1, 0.6f, 1, 0.04f).Move(0, 0.3f, 0).Slot(3).Union(Shapes::Urn(3).Scale(0.8f).Move(0, 0.6f, 0));
    Shape urns = urn.Move(StepWidth(kSteps) / 2 + 0.6f, 0, bottom + 0.5f).Mirror(true);
    return Sdf::Union({body.Subtract(Sdf::Union({hall, doorway, window})), glass, roof, pinnacles, Sdf::Union(steps), landing,
                       Sdf::Union(innerSteps), urns});
}

// A round corner tower 10 m across and 20 m to its battlements: arrow slits on two levels, a
// corbelled crown with 16 merlons, and a conical roof (slot 1) rising from inside them, with a
// flagpole on its tip.
Shape Tower() {
    constexpr float radius = 5;
    constexpr float height = 20;
    Shape shaft = Sdf::Cylinder(radius, height).Move(0, height / 2, 0);
    Shape slit = Sdf::Box(1.2f, 1.6f, 0.3f).Move(radius, 0, 0);
    Shape slits = slit.Move(0, 8, 0).Union(slit.Move(0, 14, 0)).RepeatPolar(6);
    Shape crown = Sdf::Cylinder(radius + 0.6f, 1.2f).Move(0, height + 0.6f, 0);
    Shape merlons = Sdf::Box(0.9f, 1.2f, 1.1f).Move(radius + 0.15f, height + 1.8f, 0).RepeatPolar(16);
    Shape roof = Sdf::Cone(10, radius - 0.2f).Move(0, height + 1.2f + 5, 0).Slot(1);
    constexpr float tip = height + 1.2f + 10;
    Shape pole = Sdf::Cylinder(0.06f, 4).Move(0, tip + 1.5f, 0).Union(Sdf::Sphere(0.12f).Move(0, tip + 3.55f, 0));
    return Sdf::Union({shaft.Subtract(slits), crown, merlons, roof, pole});
}

}  // namespace

Scene BuildCourtyard() {
    Scene scene;
    // Albedo textures from the shared texture library (textures/, see CREDITS.md there). The demo had
    // color only, so roughness values here are picked by eye.
    uint32_t sandstone = scene.AddMaterial(Textured("Sandstone", "WhiteSandstoneBricks03", 2, 0.85f));
    uint32_t roofTiles = scene.AddMaterial(Textured("RoofTiles", "ClayRoofTiles02", 2.5f, 0.75f));
    uint32_t grass = scene.AddMaterial(Textured("Grass", "Grass005", 2, 0.95f));
    uint32_t cobblestone = scene.AddMaterial(Textured("Cobblestone", "CobblestoneFloor01", 2, 0.9f));
    uint32_t marble = scene.AddMaterial(Textured("Marble", "MarbleWhite006", 2, 0.3f));
    uint32_t hedge = scene.AddMaterial(Textured("Hedge", "Hedge001", 1, 0.9f));
    uint32_t foliage = scene.AddMaterial(Textured("Foliage", "Hedge001", 1.5f, 0.9f, 1.25f));
    uint32_t bark = scene.AddMaterial(Textured("Bark", "BarkPine002", 1.5f, 0.9f));
    uint32_t urnStone = scene.AddMaterial(Plain("UrnStone", {0.62f, 0.58f, 0.5f}, 0.8f));
    uint32_t flowers = scene.AddMaterial(Plain("Flowers", {0.8f, 0.2f, 0.35f}, 0.7f));
    // The demo mirrored the sky in these; here they are only dark and glossy.
    uint32_t windowGlass = scene.AddMaterial(Plain("WindowGlass", {0.08f, 0.09f, 0.1f}, 0.2f));
    uint32_t water = scene.AddMaterial(Plain("Water", {0.12f, 0.42f, 0.55f}, 0.15f));

    // Cobblestones everywhere, under raised lawns: the cross path, the plaza and the border are what the lawns leave.
    Object cobblestones("Cobblestones", Sdf::Box(2 * kHalf, 1, 2 * kHalf), {cobblestone});
    scene.Add(cobblestones.At({0, -0.5f, 0}));
    for (float sx : {1.0f, -1.0f}) {
        AddWithOpposite(scene, "Lawn", Lawn(sx), {grass});
        for (const Shape& part : Hedges(sx)) AddWithOpposite(scene, "Hedge", part, {hedge});
    }
    AddTrees(scene, {bark, foliage});

    scene.Add(Object("Fountain", Fountain(), {marble}));
    // Still water in the basin and the bowl, with a few ripples.
    scene.Add(Object("Fountain water", Sdf::Cylinder(2.9f, 0.04f).Move(0, 0.55f, 0).Displace(0.012f, 9), {water}));
    scene.Add(Object("Fountain bowl water", Sdf::Cylinder(1.15f, 0.03f).Move(0, 2.45f, 0).Displace(0.009f, 12), {water}));

    // The wings, each modeled along X with its courtyard face toward -Z, turned to face the center
    // (yaw is counter-clockwise from above: 180 turns -Z to +Z, 90 turns it to -X). The north wing,
    // which faces the camera, has the corridor behind open windows.
    std::vector<uint32_t> wingMaterials = {sandstone, roofTiles, windowGlass};
    Object wing("Wing", Wing(), wingMaterials);
    scene.Add(Object("Wing", Wing(true), wingMaterials).At({0, 0, -kRing}, 180));
    scene.Add(wing.At({0, 0, kRing}, 0));
    scene.Add(wing.At({kRing, 0, 0}, 90));
    scene.Add(wing.At({-kRing, 0, 0}, -90));

    Object gatehouse("Gatehouse", Gatehouse(), {sandstone, roofTiles, windowGlass, urnStone, foliage, flowers});
    scene.Add(gatehouse.At({0, 0, -kRing}, 180));
    scene.Add(gatehouse.At({0, 0, kRing}, 0));

    Object tower("Tower", Tower(), {sandstone, roofTiles});
    for (float x : {-kRing, kRing}) {
        for (float z : {-kRing, kRing}) scene.Add(tower.At({x, 0, z}));
    }

    // The sky is the Hall's for now: the demo's Kloofendal HDRI is not here.
    scene.environment = Environment{};

    // The demo's spawn point on the plaza, at eye height, facing the north gatehouse.
    scene.AddCamera({0, 1.65f, 5.5f}, {0, 1.65f, 4.5f});
    return scene;
}
