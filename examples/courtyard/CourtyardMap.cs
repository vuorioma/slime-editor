using System;
using System.Collections.Generic;
using System.Linq;
using System.Numerics;
using Mandelbox.Template.SdfEngine;
using Mandelbox.Template.ShapeLibrary;

namespace Mandelbox.Template.Maps;

/// <summary>
/// A castle courtyard on a sunny day (after <c>ref.jpg</c> here, made symmetric): a
/// 40 x 40 m garden closed in by four sandstone wings, 12 m to the eaves under clay-tile
/// gable roofs, with a pointed-arch arcade on the ground floor opening into three rooms per wing,
/// and a row of gothic windows above. A gabled gatehouse stands in the middle of the north and south
/// wings: a grand flight of steps between urns up to its doorway, a hall inside and steps down
/// into the wing. A round tower with battlements, a conical roof and a waving flag at each corner.
/// Inside: four lawns edged by leafy hedges, with bushy trees and shrubs, between a sandy cobblestone
/// cross path and border along the buildings; a two-tier marble fountain with rippling water and a
/// plinth on top, on a round plaza at the crossing. The north gatehouse's doorway, up its steps, is filled with
/// swirling void: a portal to the Hall. The player starts on the plaza, facing it.
/// Battlements run along the wings' eaves, with dormer windows in the roofs between them.
/// It is alive: the clouds drift (the sky turns slowly), the trees sway in the wind, the flags
/// wave, the water trembles, small black birds pass low over the roofs and others sit on them,
/// behind the north wing's open upper windows a dark hooded figure paces a corridor with a
/// flickering torch, and more hooded figures walk circles in the rooms behind the arcade.
/// The floor, the wings and the gatehouses
/// collide, the buildings through plain box colliders (<see cref="SdfObject.Collider"/>, ramps on the
/// stairs), which build at once: meshes of the carved shapes would take about 27 s.
/// </summary>
public static class CourtyardMap
{
    public const string Name = "Courtyard";

    private const string Folder = "scenes/maps/courtyard";

    /// <summary>This map's textures (see <c>CREDITS.md</c> there), relative to the project root.</summary>
    private const string Textures = $"{Folder}/textures";

    private static readonly SdfMaterial Sandstone = SdfMaterial.Textured("Sandstone", $"{Textures}/WhiteSandstoneBricks03_Albedo.jpg", 2);
    private static readonly SdfMaterial RoofTiles = SdfMaterial.Textured("RoofTiles", $"{Textures}/ClayRoofTiles02_Albedo.jpg", 2.5f);
    private static readonly SdfMaterial Grass = SdfMaterial.Textured("Grass", $"{Textures}/Grass005_Albedo.jpg", 2);
    private static readonly SdfMaterial Cobblestone = SdfMaterial.Textured("Cobblestone", $"{Textures}/CobblestoneFloor01_Albedo.jpg", 2);
    private static readonly SdfMaterial Marble = SdfMaterial.Textured("Marble", $"{Textures}/MarbleWhite006_Albedo.jpg", 2);
    private static readonly SdfMaterial Hedge = SdfMaterial.Textured("Hedge", $"{Textures}/Hedge001_Albedo.jpg", 1);
    private static readonly SdfMaterial Foliage = SdfMaterial.Textured("Foliage", $"{Textures}/Hedge001_Albedo.jpg", 1.5f, tint: 1.25f);
    private static readonly SdfMaterial Bark = SdfMaterial.Textured("Bark", $"{Textures}/BarkPine002_Albedo.jpg", 1.5f);
    private static readonly SdfMaterial FlagCloth = SdfMaterial.Plain("FlagCloth", 0.55f, 0.04f, 0.05f);
    private static readonly SdfMaterial UrnStone = SdfMaterial.Plain("UrnStone", 0.62f, 0.58f, 0.5f);
    private static readonly SdfMaterial Feathers = SdfMaterial.Plain("Feathers", 0.02f, 0.02f, 0.025f);
    private static readonly SdfMaterial Cloak = SdfMaterial.Plain("Cloak", 0.025f, 0.022f, 0.03f);
    private static readonly SdfMaterial TorchWood = SdfMaterial.Plain("TorchWood", 0.15f, 0.09f, 0.05f);
    private static readonly SdfMaterial Flame = SdfMaterial.Glowing("Flame", 4, 1.7f, 0.45f);
    private static readonly SdfMaterial Flowers = SdfMaterial.Plain("Flowers", 0.8f, 0.2f, 0.35f);
    /// <summary>Mirrors the sky only: no ray through the scene for every window pixel.</summary>
    private static readonly SdfMaterial WindowGlass = SdfMaterial.Reflective("WindowGlass", 0.08f, 0.09f, 0.1f, 0.35f) with { SkyOnly = true };
    /// <summary>Mirrors the sky only (seen from above it mostly would anyway): no second march through the scene.</summary>
    private static readonly SdfMaterial Water = SdfMaterial.Reflective("Water", 0.12f, 0.42f, 0.55f, 0.35f) with { SkyOnly = true };

    /// <summary>
    /// Kloofendal Partly Cloudy, sun 48 degrees up, turned to light the north wing from behind the spawn
    /// point, drifting 1.8 degrees a minute so the clouds move (the light stays put).
    /// </summary>
    private static readonly SdfEnvironment Sky = SdfEnvironment.FromHdri(
        new SdfHdriSky($"{Folder}/kloofendal_48d_partly_cloudy_puresky_2k.hdr", RotationDegrees: 112, DriftDegreesPerSecond: 0.03f)) with { Exposure = 0.55f };

    /// <summary>Half the courtyard's width: the buildings' courtyard faces are this far from the center.</summary>
    private const float Half = 20;

    private const float WingDepth = 8;
    private const float EavesHeight = 12;

    /// <summary>Where the wings' and towers' centers are: the middle of the wings' depth.</summary>
    private const float Ring = Half + WingDepth / 2;

    public static SdfScene Build()
    {
        var objects = new List<SdfObject>
        {
            // Cobblestones everywhere, under raised lawns: the cross path, the plaza and the border are what the lawns leave.
            new(Sdf.Box(2 * Half, 1, 2 * Half).Move(0, -0.5f, 0), Cobblestone) { Name = "Cobblestones" },
            new(Lawn(), Grass) { Name = "Lawns", Collides = false },
            new(Hedges(), Hedge) { Name = "Hedges", Collides = false },
            new(Trees(), Bark, Foliage) { Name = "Trees", Collides = false },
        };
        AddFountain(objects);

        // The wings, each modeled along X with its courtyard face toward -Z, turned to face the center
        // (yaw is counter-clockwise from above: 180 turns -Z to +Z, 90 turns it to -X).
        var (wing, wingCollider) = (Wing(), WingCollider());
        var (gatehouse, gatehouseCollider) = (Gatehouse(), GatehouseCollider());
        var sides = new[] { ("north", new Vector3(0, 0, -Ring), 180f), ("south", new Vector3(0, 0, Ring), 0f), ("east", new Vector3(Ring, 0, 0), 90f), ("west", new Vector3(-Ring, 0, 0), -90f) };
        foreach (var (side, at, yaw) in sides)
        {
            // The north wing, which faces the spawn point, has the corridor and open windows the figure is seen through.
            var shape = side == "north" ? Wing(gallery: true) : wing;
            objects.Add(new(shape.Place(at, yaw), Sandstone, RoofTiles, WindowGlass, Feathers) { Name = $"Wing {side}", Collider = wingCollider.Place(at, yaw) });
        }
        // The figures are indoors, out of the sun: no shadow rays for them.
        // A portal to the Hall: the north gatehouse's doorway filled with swirling void, a rippling membrane in its
        // pointed outline in the middle of the wall (its front is 16 m north of the middle, the wall 0.8 m thick).
        // The doorway is its frame: no pillars. Walking up the steps into it, above the landing, sends you through.
        var doorway = new Vector3(0, 0, -(Half - WingDepth / 2) - Wall / 2);
        objects.Add(new(PointedArch.Create(3.6f, 3.4f, 0.05f).Displace(0.02f, 3, 2).Move(doorway), PortalVoid.Materials[0])
        {
            Name = "Portal to the Hall",
            PortalTo = HallMap.Name,
            Collides = false,
            CastsShadow = false,
            PortalArea = Sdf.Box(3.6f, 3.4f, 1).Move(doorway + new Vector3(0, Threshold + 1.7f, 0)),
        });
        objects.Add(new(Figure(), Cloak, TorchWood, Flame) { Name = "Figure", Collides = false, CastsShadow = false });
        // Hooded figures walking slow circles in the rooms behind the arcade: (wing, the room's middle along it, torch, start).
        foreach (var (side, along, torch, start) in new[] { ("east", -4f, false, 0f), ("south", 14.6f, false, 120f), ("west", 4f, true, 240f) })
        {
            var (_, at, yaw) = sides.First(w => w.Item1 == side);
            objects.Add(new(RoomFigure(along, torch, start).Place(at, yaw), Cloak, TorchWood, Flame) { Name = $"Figure {side}", Collides = false, CastsShadow = false });
        }
        // Flocks passing low over the roofs (just above their 17 m ridges), clear of the towers and gatehouses.
        objects.Add(new(Birds(new[] { new Vector3(0, 0, 0), new Vector3(-0.9f, 0.3f, -0.8f), new Vector3(1, -0.2f, -1.1f) },
            new Vector3(-30, 18.5f, 8), new Vector3(30, 18, -6), 24, 0), Feathers) { Name = "Birds west", Collides = false, CastsShadow = false });
        objects.Add(new(Birds(new[] { new Vector3(0, 0, 0), new Vector3(0.8f, 0.4f, -0.9f) },
            new Vector3(12, 19, 30), new Vector3(-9, 18.5f, -30), 30, 0.5f), Feathers) { Name = "Birds south", Collides = false, CastsShadow = false });
        objects.Add(new(Birds(new[] { new Vector3(0, 0, 0), new Vector3(-0.7f, -0.3f, -0.9f), new Vector3(0.9f, 0.2f, -1.4f) },
            new Vector3(30, 17.8f, 14), new Vector3(-30, 18.6f, -2), 20, 0.3f), Feathers) { Name = "Birds east", Collides = false, CastsShadow = false });
        foreach (var (side, z, yaw) in new[] { ("north", -Ring, 180f), ("south", Ring, 0f) })
        {
            var at = new Vector3(0, 0, z);
            objects.Add(new(gatehouse.Place(at, yaw), Sandstone, RoofTiles, WindowGlass, UrnStone, Foliage, Flowers)
                { Name = $"Gatehouse {side}", Collider = gatehouseCollider.Place(at, yaw) });
        }

        var tower = Tower();
        foreach (var (corner, x, z) in new[] { ("northeast", 1, -1), ("northwest", -1, -1), ("southeast", 1, 1), ("southwest", -1, 1) })
        {
            objects.Add(new(tower.Move(x * Ring, 0, z * Ring), Sandstone, RoofTiles, FlagCloth, Feathers) { Name = $"Tower {corner}", Collides = false });
        }

        return new SdfScene(Name, objects, Array.Empty<SdfLight>(), Sky, spawn: new Vector3(0, 0.05f, 5.5f), spawnYawDegrees: 0);
    }

    // The garden, modeled in the +X +Z quarter and mirrored into the other three.

    /// <summary>Where a lawn starts from the center (the cross path is twice this wide) and ends (the border is the rest).</summary>
    private const float LawnFrom = 2;
    private const float LawnTo = Half - 2.5f;

    private static SdfShape Quarter(SdfShape shape) => shape.Mirror(x: true, z: true);

    /// <summary>The room the gatehouses' stairs take out of the lawns and hedges (in the quarter): up to 5.6 m off the middle, from 12.4 m out.</summary>
    private static readonly SdfShape StairsRoom = Sdf.Box(5.6f, 4, 7.6f).Move(2.8f, 0, 16.2f);

    private static SdfShape Lawn()
    {
        const float size = LawnTo - LawnFrom;
        const float center = (LawnFrom + LawnTo) / 2;
        // The plaza: a round of cobblestones cut out of the lawns' inner corners.
        return Quarter(Sdf.Box(size, 0.1f, size).Move(center, 0, center).Subtract(Sdf.Cylinder(7, 1), StairsRoom));
    }

    /// <summary>A hedge, 1.1 m tall and 0.9 m thick, around each lawn's edge.</summary>
    private static SdfShape Hedges()
    {
        const float size = LawnTo - LawnFrom;
        const float center = (LawnFrom + LawnTo) / 2;
        const float height = 1.1f;
        const float thickness = 0.9f;
        var ring = Sdf.Box(size, height, size, rounding: 0.3f).Subtract(Sdf.Box(size - 2 * thickness, 2, size - 2 * thickness)).Move(center, height / 2, center);
        var plaza = Sdf.Cylinder(7 + thickness, height, rounding: 0.3f).Subtract(Sdf.Cylinder(7, 2)).Move(0, height / 2, 0)
            .Intersect(Sdf.Box(LawnTo, 2, LawnTo).Move(LawnTo / 2 + LawnFrom, 0, LawnTo / 2 + LawnFrom));
        // Bumpy, like clipped leaves.
        return Quarter(ring.Subtract(Sdf.Cylinder(7, 3)).Union(plaza).Subtract(StairsRoom)).Displace(0.04f, 11);
    }

    /// <summary>
    /// Two trees per lawn, of four kinds mirrored east to west: two small ones (a leaning, tapering
    /// trunk with two twigs under a lumpy crown of five blended clumps) and two big ones, about 10 m
    /// tall, whose trunk forks into two great limbs, with a third lower down, each carrying its own
    /// clump of leaves, so the limbs show between them. Bark is slot 0, leaves slot 1, with two shrubs
    /// at each foot. Each sways slowly about its foot, both ways at different rates, so it wanders.
    /// </summary>
    private static SdfShape Trees()
    {
        SdfShape Small()
        {
            var trunk = Sdf.Union(
                Sdf.Cone(2.8f, 0.24f, 0.13f).Move(0, 1.4f, 0),
                Sdf.Cone(0.4f, 0.4f, 0.22f).Move(0, 0.2f, 0),
                Sdf.Cone(1.3f, 0.09f, 0.04f).RotateZ(-45).Move(0.45f, 2.3f, 0),
                Sdf.Cone(1.1f, 0.08f, 0.04f).RotateX(40).Move(0, 2.1f, 0.35f));
            var crown = Sdf.SmoothUnion(0.4f,
                Sdf.Sphere(1.3f).Move(0, 3.4f, 0),
                Sdf.Sphere(0.85f).Move(0.95f, 3.0f, 0.4f),
                Sdf.Sphere(0.8f).Move(-0.8f, 3.15f, 0.65f),
                Sdf.Sphere(0.85f).Move(-0.25f, 3.6f, -0.85f),
                Sdf.Sphere(0.72f).Move(0.3f, 4.25f, 0.2f));
            return Sdf.Union(trunk, Sdf.Union(crown, Shrubs()).Displace(0.07f, 7).Slot(1));
        }

        SdfShape Big()
        {
            // The limbs are cones turned off the vertical, their bases on the trunk; each ends in a clump.
            var trunk = Sdf.Union(
                Sdf.Cone(3.4f, 0.34f, 0.2f).Move(0, 1.7f, 0),
                Sdf.Cone(0.5f, 0.55f, 0.3f).Move(0, 0.25f, 0),
                Sdf.Cone(2.6f, 0.17f, 0.07f).RotateZ(-38).Move(0.8f, 4.3f, 0),
                Sdf.Cone(2.4f, 0.16f, 0.07f).RotateZ(34).Move(-0.67f, 4.2f, 0),
                Sdf.Cone(1.6f, 0.1f, 0.04f).RotateX(-50).Move(0, 2.91f, -0.61f));
            var clumps = Sdf.Union(
                Sdf.SmoothUnion(0.35f, Sdf.Sphere(1.3f).Move(1.9f, 5.9f, 0.2f), Sdf.Sphere(0.9f).Move(2.6f, 5.4f, -0.6f), Sdf.Sphere(0.85f).Move(1.3f, 6.6f, -0.3f)),
                Sdf.SmoothUnion(0.35f, Sdf.Sphere(1.2f).Move(-1.6f, 5.8f, 0.1f), Sdf.Sphere(0.9f).Move(-2.3f, 5.3f, 0.7f), Sdf.Sphere(0.8f).Move(-1, 6.5f, 0.5f)),
                Sdf.SmoothUnion(0.3f, Sdf.Sphere(0.8f).Move(0.1f, 3.8f, -1.6f), Sdf.Sphere(0.6f).Move(0.5f, 4.1f, -2.1f)),
                Sdf.Sphere(1).Move(0.2f, 6.8f, 0));
            return Sdf.Union(trunk, Sdf.Union(clumps, Shrubs()).Displace(0.08f, 6).Slot(1));
        }

        SdfShape Shrubs() => Sdf.SmoothUnion(0.25f,
            Sdf.Sphere(0.8f).Move(1.05f, 0.15f, 0.4f),
            Sdf.Sphere(0.68f).Move(-0.8f, 0.1f, -0.85f));

        SdfShape Tree(SdfShape tree, float x, float z, float size, float lean, float yaw, float phase) =>
            tree.RotateZ(lean).Sway(Vector3.UnitX, 1.1f, 0.23f, phase).Sway(Vector3.UnitZ, 0.8f, 0.31f, phase + 0.4f)
                .RotateY(yaw).Scale(size).Move(x, 0, z);

        var (small, big) = (Small(), Big());
        return Sdf.Union(
            Tree(big, 13.5f, 7, 1.35f, 3, 30, 0),
            Tree(small, 7.5f, 13, 0.75f, -7, 115, 0.35f),
            Tree(small, 13.5f, -7, 1, 5, 200, 0.6f),
            Tree(big, 7.5f, -13, 1.15f, -4, 290, 0.15f)).Mirror(x: true);
    }

    /// <summary>The top of the plinth rising out of the fountain's bowl.</summary>
    private const float PlinthTop = 2.95f;

    /// <summary>
    /// A two-tier marble fountain on the plaza: a wide basin with a rounded rim on a step, and a bowl
    /// on a fluted pedestal, both holding rippling water, with a plinth rising out of the bowl.
    /// </summary>
    private static void AddFountain(List<SdfObject> objects)
    {
        var step = Sdf.Cylinder(3.6f, 0.15f, rounding: 0.04f).Move(0, 0.075f, 0);
        var basin = Sdf.Cylinder(3.2f, 0.7f).Move(0, 0.35f, 0).Subtract(Sdf.Cylinder(2.9f, 1).Move(0, 0.85f, 0));
        var rim = Sdf.Torus(3.05f, 0.18f).Move(0, 0.7f, 0);
        var pedestal = FlutedColumn.Create(0.35f, 2.1f, 12);
        var bowl = Sdf.Cone(0.5f, 0.35f, 1.3f).Move(0, 2.3f, 0).Subtract(Sdf.Cylinder(1.15f, 0.5f).Move(0, 2.6f, 0));
        var bowlRim = Sdf.Torus(1.22f, 0.08f).Move(0, 2.55f, 0);
        var plinth = Sdf.Union(
            Sdf.Cylinder(0.45f, PlinthTop - 2.1f).Move(0, (PlinthTop + 2.1f) / 2, 0),
            Sdf.Cylinder(0.85f, 0.2f, rounding: 0.04f).Move(0, PlinthTop - 0.1f, 0));
        objects.Add(new(Sdf.Union(step, basin, rim, pedestal, bowl, bowlRim, plinth), Marble) { Name = "Fountain", Collides = false });
        // The water trembles: small ripples crawling over it.
        objects.Add(new(Sdf.Cylinder(2.9f, 0.04f).Move(0, 0.55f, 0).Displace(0.012f, 9, 4), Water) { Name = "Fountain water", Collides = false });
        objects.Add(new(Sdf.Cylinder(1.15f, 0.03f).Move(0, 2.45f, 0).Displace(0.009f, 12, 5), Water) { Name = "Fountain bowl water", Collides = false });
    }

    // The buildings, modeled at the origin with their courtyard face toward -Z.

    /// <summary>How high the wings' ground-floor rooms are inside: the upper floor starts here.</summary>
    private const float Ceiling = 5.3f;

    /// <summary>Where a wing's rooms end along it (both ways): short of the corner towers.</summary>
    private const float RoomsEnd = 19;

    /// <summary>Where a wing's two partitions stand along it (both ways), between the arcade's second and third bays.</summary>
    private const float Partition = 10;

    /// <summary>The walls' thickness.</summary>
    private const float Wall = 0.8f;

    /// <summary>
    /// A ramp for colliding: a box <paramref name="width"/> wide whose top runs (along Z, in the
    /// middle of X) from height <paramref name="y0"/> at <paramref name="z0"/> to <paramref name="y1"/>
    /// at <paramref name="z1"/>. On stairs it is what the player walks on: the steps are too tall to climb.
    /// </summary>
    private static SdfShape Ramp(float width, float z0, float y0, float z1, float y1)
    {
        const float thickness = 0.4f;
        if (z1 < z0)
        {
            (z0, y0, z1, y1) = (z1, y1, z0, y0);
        }
        var (dz, dy) = (z1 - z0, y1 - y0);
        var length = MathF.Sqrt(dz * dz + dy * dy);
        // Turning about X by angle a takes +Z to (0, -sin a, cos a) and +Y, the top's normal, to (0, cos a, sin a).
        var angle = MathF.Atan2(-dy, dz);
        var normal = new Vector3(0, MathF.Cos(angle), MathF.Sin(angle));
        var center = new Vector3(0, (y0 + y1) / 2, (z0 + z1) / 2) - normal * thickness / 2;
        return Sdf.Box(width, thickness, length).RotateX(angle * 180 / MathF.PI).Move(center);
    }

    /// <summary>
    /// A wing 48 m long (corner tower center to corner tower center): stone (slot 0) with an
    /// arcade of eight pointed arches on the ground floor and a row of gothic windows (glass, slot 2)
    /// above them, on the upper floor, facing the courtyard, a cornice, a gable roof (slot 1) and two
    /// chimneys. Behind the arcade, the ground floor is
    /// three rooms, <see cref="Ceiling"/> high and 6.4 m deep, out to <see cref="RoomsEnd"/>: two
    /// partitions with pointed doorways divide them. The building stands on a 0.5 m slab, their floor.
    /// Battlements run along both eaves, four dormers stand in the roof's courtyard side, and two birds
    /// (slot 3) sit on the ridge and a chimney.
    /// </summary>
    private static SdfShape Wing(bool gallery = false)
    {
        const float length = 2 * Ring;
        const float face = -WingDepth / 2;
        var body = Sdf.Box(length, EavesHeight + 0.5f, WingDepth).Move(0, (EavesHeight - 0.5f) / 2, 0);
        var rooms = Sdf.Box(2 * RoomsEnd, Ceiling, WingDepth - 2 * Wall).Move(0, Ceiling / 2, 0);
        var partitions = Sdf.Box(0.6f, Ceiling, WingDepth - 2 * Wall).Move(Partition, Ceiling / 2, 0)
            .Subtract(PointedArch.Create(1.6f, 2, 1).RotateY(90).Move(Partition, 0, 0)).Mirror(x: true);

        // Eight bays 5 m apart across the courtyard face, 2.5 m off the middle, so none is half hidden: the two
        // middle ones are behind the gatehouse, and the outer ones end 1 m short of the corners.
        SdfShape Bays(SdfShape shape) => Sdf.Union(shape.Move(2.5f, 0, 0), shape.Move(7.5f, 0, 0), shape.Move(12.5f, 0, 0), shape.Move(17.5f, 0, 0)).Mirror(x: true);
        // The arches reach 2.6 + 2.6 = 5.2 m; the windows (2.45 m tall) sit a little below the middle of the
        // upper floor (5.7 to 11.6 m).
        var arcade = Bays(PointedArch.Create(3, 2.6f, 3).Move(0, 0, face));
        const float sill = 6.9f;
        // With a gallery, the windows go through the wall into it, unglazed.
        // (Reaching well into the gallery: cuts that only just meet leave a false surface along their seam.)
        var windows = Bays(PointedArch.Create(1.1f, 1.5f, gallery ? 2 * Wall + 1 : 0.8f).Move(0, sill, face));
        var cuts = new List<SdfShape> { rooms, arcade, windows };
        var parts = new List<SdfShape> { partitions };
        if (gallery)
        {
            cuts.Add(Sdf.Box(2 * RoomsEnd, GalleryTop - GalleryFloor, GalleryDepth).Move(0, (GalleryTop + GalleryFloor) / 2, face + Wall + GalleryDepth / 2));
        }
        else
        {
            parts.Add(Bays(PointedArch.Create(1.1f, 1.5f, 0.1f).Move(0, sill, face + 0.35f)).Slot(2));
        }

        var trim = Sdf.Box(length, 0.45f, WingDepth + 0.6f).Move(0, EavesHeight - 0.2f, 0);
        var roof = Sdf.Prism(WingDepth + 1, 5, length).RotateY(90).Move(0, EavesHeight + 2.5f, 0).Slot(1);
        var chimneys = Sdf.Box(1, 3.5f, 1.2f).Move(12, EavesHeight + 3.5f, 1.5f).Mirror(x: true);

        // Battlements along both eaves: a parapet with merlons every 1.8 m.
        var merlons = Sdf.Box(0.9f, 0.8f, 0.45f).Move(0, EavesHeight + 1, 0).Repeat(new Vector3(1.8f, 0, 0), new Vector3(13, 0, 0));
        var parapet = Sdf.Box(length, 0.6f, 0.45f).Move(0, EavesHeight + 0.3f, 0);
        var battlements = Sdf.Union(parapet, merlons).Move(0, 0, face - 0.075f).Mirror(x: false, z: true);
        // Four gabled dormers on the courtyard side of the roof, each with a small pointed window.
        var dormer = Sdf.Union(
            Sdf.Box(1.6f, 1.8f, 2.4f).Move(0, 13.9f, -2.2f)
                .Subtract(PointedArch.Create(0.8f, 0.7f, 0.6f).Move(0, 13.2f, -3.4f)),
            PointedArch.Create(0.8f, 0.7f, 0.05f).Move(0, 13.2f, -3.25f).Slot(2),
            Sdf.Prism(1.9f, 0.8f, 2.6f).Move(0, 15.2f, -2.2f).Slot(1));
        var dormers = Sdf.Union(dormer.Move(7.5f, 0, 0), dormer.Move(17.5f, 0, 0)).Mirror(x: true);
        // Two birds sitting up there (slot 3): on the ridge and on a chimney.
        var birds = Sdf.Union(PerchedBird().RotateY(90).Move(-6, 17, 0), PerchedBird().RotateY(-30).Move(12, 17.25f, 1.5f)).Slot(3);
        parts.AddRange(new[] { trim, roof, chimneys, battlements, dormers, birds });
        return Sdf.Union(parts.Prepend(body.Subtract(cuts.ToArray())).ToArray());
    }

    // The north wing's upper corridor, behind its windows: its floor, its ceiling, and how deep it is.
    private const float GalleryFloor = 5.85f;
    private const float GalleryTop = 11.3f;
    private const float GalleryDepth = 2.4f;

    /// <summary>
    /// A dark hooded figure (the library's robed figure, slot 0) holding up a torch (its stick slot 1, a
    /// flickering flame slot 2), facing the courtyard from the north wing's upper corridor and pacing it
    /// slowly, from 6.5 m to 18.5 m west of the middle and back, every 40 s: east of that the gatehouse fills
    /// the corridor. Seen from below through the open windows: head, shoulders and the flame.
    /// </summary>
    private static SdfShape Figure()
    {
        // In the wing's coordinates (courtyard toward -Z), then placed like the north wing.
        var figure = Hooded(torch: true).RotateY(180)
            .Move(12.5f, GalleryFloor, -WingDepth / 2 + Wall + 0.9f)
            .Place(new Vector3(0, 0, -Ring), 180);
        return figure.Bob(new Vector3(6, 0, 0), 1 / 40f);
    }

    /// <summary>
    /// A hooded figure in a dark robe (the library's robed figure without its folds, which nobody sees in the dark
    /// and which slow every ray near it; slot 0), facing +Z, origin at its feet;
    /// with <paramref name="torch"/>, holding up a torch (its stick slot 1, a flickering flame slot 2).
    /// </summary>
    private static SdfShape Hooded(bool torch)
    {
        if (!torch)
        {
            return RobedStatue.Create(folds: false);
        }
        return Sdf.Union(RobedStatue.Create(folds: false),
            Sdf.Cylinder(0.025f, 0.7f).RotateZ(-15).Move(0.38f, 1.55f, 0.2f).Slot(1),
            Sdf.Cone(0.28f, 0.09f).Move(0.47f, 1.98f, 0.2f).Displace(0.02f, 30, 14).Slot(2));
    }

    /// <summary>
    /// A hooded figure walking a slow circle 2.2 m across in a wing's ground-floor room (in the wing's
    /// coordinates), around the room's middle at <paramref name="along"/> the wing, a lap every 18 s,
    /// starting <paramref name="startDegrees"/> around; it faces the way it walks.
    /// </summary>
    private static SdfShape RoomFigure(float along, bool torch, float startDegrees)
    {
        // Turning +20 degrees a second about Y takes a point on +X toward -Z: the figure faces -Z there.
        return Hooded(torch).RotateY(180).Move(2.2f, 0, 0).Spin(Vector3.UnitY, 20, startDegrees).Move(along, 0, 0);
    }

    /// <summary>A small black bird sitting, 0.4 m long, facing +Z, its feet at the origin: body tilted up, head, tail.</summary>
    private static SdfShape PerchedBird() => Sdf.Union(
        Sdf.Capsule(0.05f, 0.24f).RotateX(60).Move(0, 0.1f, 0),
        Sdf.Sphere(0.042f).Move(0, 0.2f, 0.06f),
        Sdf.Box(0.06f, 0.006f, 0.1f).RotateX(-30).Move(0, 0.05f, -0.1f)).Scale(1.3f);

    /// <summary>
    /// A small black bird flying toward +Z, 0.6 m across the wings: a slim body, a head and a tail,
    /// and two wings flapping 3.5 times a second, <paramref name="phase"/> (0..1) into the beat.
    /// </summary>
    private static SdfShape Bird(float phase)
    {
        var body = Sdf.Capsule(0.045f, 0.26f).RotateX(90);
        var head = Sdf.Sphere(0.04f).Move(0, 0.015f, 0.13f);
        var tail = Sdf.Box(0.08f, 0.008f, 0.08f).Move(0, 0, -0.15f);
        var wings = Sdf.Box(0.28f, 0.01f, 0.1f).Move(0.15f, 0, 0.01f).Sway(Vector3.UnitZ, 35, 3.5f, phase).Mirror(x: true);
        return Sdf.Union(body, head, tail, wings);
    }

    /// <summary>
    /// A few birds (one at each of <paramref name="offsets"/>, in the flock's frame: flying toward +Z)
    /// passing from <paramref name="from"/> to <paramref name="to"/> every <paramref name="seconds"/>,
    /// <paramref name="phase"/> into the trip, appearing and vanishing at its ends.
    /// </summary>
    private static SdfShape Birds(Vector3[] offsets, Vector3 from, Vector3 to, float seconds, float phase)
    {
        var flock = Sdf.Union(offsets.Select((offset, i) => Bird(0.3f * i).Move(offset)).ToArray());
        var travel = to - from;
        var heading = MathF.Atan2(travel.X, travel.Z) * 180 / MathF.PI;
        return flock.RotateY(heading).LoopFade(seconds, phase).Move(from).Glide(travel, seconds, phase);
    }

    /// <summary>
    /// What the player bumps into in a wing (<see cref="Wing"/>'s coordinates): boxes for its floor,
    /// back wall, end walls and the piers between the arches (the openings square, 2.6 m high), the
    /// partitions around their doorways (1.6 x 3.4 m), and everything above the rooms.
    /// </summary>
    private static SdfShape WingCollider()
    {
        const float length = 2 * Ring;
        const float front = -WingDepth / 2 + Wall / 2;
        const float spring = 2.6f;
        const float doorway = 1.6f;
        const float doorTop = 3.4f;
        const float inside = WingDepth - 2 * Wall;
        var piers = Sdf.Union(
            Sdf.Box(2, spring, Wall).Move(0, spring / 2, front),
            Sdf.Box(2, spring, Wall).Move(5, spring / 2, front),
            Sdf.Box(2, spring, Wall).Move(10, spring / 2, front),
            Sdf.Box(2, spring, Wall).Move(15, spring / 2, front)).Mirror(x: true);
        var partition = Sdf.Union(
            Sdf.Box(0.6f, Ceiling, (inside - doorway) / 2).Move(Partition, Ceiling / 2, (inside + doorway) / 4),
            Sdf.Box(0.6f, Ceiling, (inside - doorway) / 2).Move(Partition, Ceiling / 2, -(inside + doorway) / 4),
            Sdf.Box(0.6f, Ceiling - doorTop, doorway).Move(Partition, (Ceiling + doorTop) / 2, 0)).Mirror(x: true);
        return Sdf.Union(
            Sdf.Box(length, 0.5f, WingDepth).Move(0, -0.25f, 0),
            Sdf.Box(length, EavesHeight - Ceiling, WingDepth).Move(0, (EavesHeight + Ceiling) / 2, 0),
            Sdf.Box(length, Ceiling - spring, Wall).Move(0, (Ceiling + spring) / 2, front),
            Sdf.Box(length, Ceiling, Wall).Move(0, Ceiling / 2, WingDepth / 2 - Wall / 2),
            Sdf.Box(Ring - RoomsEnd, Ceiling, WingDepth).Move((Ring + RoomsEnd) / 2, Ceiling / 2, 0).Mirror(x: true),
            piers, partition);
    }

    // The gatehouse's measures: its height, its front, the height of its doorway's floor, and its steps.
    private const float GateHeight = 17;
    private const float GateFront = -WingDepth / 2 - 4;
    private const float Threshold = 1.2f;
    private const float Rise = 0.15f;
    private const int Steps = 7;
    private const float Tread = 0.45f;
    private const float InnerTread = 0.25f;

    /// <summary>How wide the <paramref name="i"/>th step down from the doorway is (1 the top one): they fan out.</summary>
    private static float StepWidth(int i) => 6 + 0.3f * i;

    /// <summary>
    /// A gatehouse 10 m wide and 17 m tall, standing 4 m out of its wing's courtyard face: an open
    /// pointed-arch doorway under a tall gothic window (slot 2), a gable roof (slot 1) facing the
    /// courtyard, and a pinnacle at each front corner. The doorway is 1.2 m up a grand flight of
    /// seven steps fanning out to 8.1 m wide, flanked at the bottom by two urns of flowers on plinths
    /// (urn slot 3, bush slot 4, flowers slot 5). Inside, a hall 7.6 x 3.3 m and 7 m high: a landing,
    /// then seven steps down to the wing, whose two middle arches open into its rooms. Behind its face
    /// the gatehouse only rises above the wing's rooms.
    /// </summary>
    private static SdfShape Gatehouse()
    {
        const float front = GateFront;
        const float face = -WingDepth / 2;
        var body = Sdf.Union(
            Sdf.Box(10, GateHeight, 4).Move(0, GateHeight / 2, front + 2),
            Sdf.Box(10, GateHeight - Ceiling, 4).Move(0, (GateHeight + Ceiling) / 2, face + 2));
        var hall = Sdf.Box(7.6f, 7, 3.3f).Move(0, 3.5f, front + Wall + 1.65f);
        var doorway = PointedArch.Create(3.6f, 3.4f, 3).Move(0, 0, front);
        var window = PointedArch.Create(2.4f, 3.2f, 1).Move(0, 8, front);
        var glass = PointedArch.Create(2.4f, 3.2f, 0.1f).Move(0, 8, front + 0.45f).Slot(2);
        var roof = Sdf.Prism(10.6f, 5, 4.6f).Move(0, GateHeight + 2.5f, front + 2).Slot(1);
        var pinnacle = Sdf.Union(
            Sdf.Box(0.9f, GateHeight + 1.5f, 0.9f).Move(0, (GateHeight + 1.5f) / 2, 0),
            Sdf.Cone(2.5f, 0.5f).Move(0, GateHeight + 2.75f, 0));
        var pinnacles = pinnacle.Move(5, 0, front).Mirror(x: true);

        // Outside, each step runs back under the ones above it; inside, a landing and seven steps down.
        var steps = Sdf.Union(Enumerable.Range(1, Steps).Select(i =>
            Sdf.Box(StepWidth(i), Threshold - i * Rise, i * Tread).Move(0, (Threshold - i * Rise) / 2, front - i * Tread / 2)).ToArray());
        var landing = Sdf.Box(7.6f, Threshold, 2).Move(0, Threshold / 2, front + 1);
        var innerSteps = Sdf.Union(Enumerable.Range(1, Steps).Select(i =>
            Sdf.Box(7.6f, Threshold - i * Rise, InnerTread).Move(0, (Threshold - i * Rise) / 2, front + 2 + (i - 0.5f) * InnerTread)).ToArray());
        var bottom = front - Steps * Tread;
        var urn = Sdf.Union(
            Sdf.Box(1, 0.6f, 1, rounding: 0.04f).Move(0, 0.3f, 0).Slot(3),
            Urn.Create().Scale(0.8f).Move(0, 0.6f, 0).RemapSlots(3, 4, 5, 3));
        var urns = urn.Move(StepWidth(Steps) / 2 + 0.6f, 0, bottom + 0.5f).Mirror(x: true);
        return Sdf.Union(body.Subtract(hall, doorway, window), glass, roof, pinnacles, steps, landing, innerSteps, urns);
    }

    /// <summary>
    /// What the player bumps into in a gatehouse (<see cref="Gatehouse"/>'s coordinates): boxes for its
    /// walls around the doorway (square, 3.6 m wide, up to its point), the hall's side walls and the mass
    /// above it, the pinnacles, the landing and the urns' plinths, and a ramp on each flight of steps.
    /// </summary>
    private static SdfShape GatehouseCollider()
    {
        const float front = GateFront;
        const float face = -WingDepth / 2;
        const float doorTop = 6.5f;
        var bottom = front - Steps * Tread;
        return Sdf.Union(
            Sdf.Box(1.2f, GateHeight, 4).Move(4.4f, GateHeight / 2, front + 2).Mirror(x: true),
            Sdf.Box(2, GateHeight, Wall).Move(2.8f, GateHeight / 2, front + Wall / 2).Mirror(x: true),
            Sdf.Box(3.6f, GateHeight - doorTop, Wall).Move(0, (GateHeight + doorTop) / 2, front + Wall / 2),
            Sdf.Box(7.6f, GateHeight - 7, 4).Move(0, (GateHeight + 7) / 2, front + 2),
            Sdf.Box(0.9f, GateHeight + 1.5f, 0.9f).Move(5, (GateHeight + 1.5f) / 2, front).Mirror(x: true),
            Sdf.Box(7.6f, Threshold, 2).Move(0, Threshold / 2, front + 1),
            Sdf.Box(1, 1.6f, 1).Move(StepWidth(Steps) / 2 + 0.6f, 0.8f, bottom + 0.5f).Mirror(x: true),
            Ramp(StepWidth(1), front, Threshold, bottom, 0),
            Ramp(7.6f, front + 2, Threshold, face, 0));
    }

    /// <summary>
    /// A round corner tower 10 m across and 20 m to its battlements: arrow slits on two levels,
    /// a corbelled crown with 16 merlons, and a conical roof (slot 1) rising from inside them, with a
    /// flagpole on its tip flying a red flag (slot 2), 2 x 1.2 m, waving in the wind toward +X, and a
    /// bird (slot 3) sitting on a merlon.
    /// </summary>
    private static SdfShape Tower()
    {
        const float radius = 5;
        const float height = 20;
        var shaft = Sdf.Cylinder(radius, height).Move(0, height / 2, 0);
        var slit = Sdf.Box(1.2f, 1.6f, 0.3f).Move(radius, 0, 0);
        var slits = Sdf.Union(slit.Move(0, 8, 0), slit.Move(0, 14, 0)).RepeatPolar(6);
        var crown = Sdf.Cylinder(radius + 0.6f, 1.2f).Move(0, height + 0.6f, 0);
        var merlons = Sdf.Box(0.9f, 1.2f, 1.1f).Move(radius + 0.15f, height + 1.8f, 0).RepeatPolar(16);
        var roof = Sdf.Cone(10, radius - 0.2f).Move(0, height + 1.2f + 5, 0).Slot(1);
        const float tip = height + 1.2f + 10;
        var pole = Sdf.Union(Sdf.Cylinder(0.06f, 4).Move(0, tip + 1.5f, 0), Sdf.Sphere(0.12f).Move(0, tip + 3.55f, 0));
        var flag = Sdf.Box(2, 1.2f, 0.04f).Move(1.06f, 0, 0).Flutter(0.22f, 1.6f, 0.8f, 2).Move(0, tip + 2.8f, 0).Slot(2);
        // A bird (slot 3) sitting on a merlon, looking out.
        var bird = PerchedBird().RotateY(90).Move(radius + 0.15f, height + 2.4f, 0).Slot(3);
        return Sdf.Union(shaft.Subtract(slits), crown, merlons, roof, pole, flag, bird);
    }
}
