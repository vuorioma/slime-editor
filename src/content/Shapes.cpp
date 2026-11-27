#include "content/Shapes.h"

#include <random>

namespace Shapes {

SdfShape Table() {
    return Sdf::Union({
        Sdf::Box(1.6f, 0.08f, 1.0f, 0.02f).Move(0, 0.74f, 0),
        // One leg, mirrored into all four corners.
        Sdf::Cylinder(0.04f, 0.7f).Move(0.7f, 0.35f, 0.4f).Mirror(true, false, true),
    });
}

SdfShape Chair() {
    return Sdf::Union({
        Sdf::Box(0.44f, 0.08f, 0.44f, 0.01f).Move(0, 0.45f, 0),
        Sdf::Box(0.44f, 0.56f, 0.06f, 0.01f).Move(0, 0.75f, 0.19f),
        Sdf::Cylinder(0.03f, 0.42f).Move(0.18f, 0.21f, 0.18f).Mirror(true, false, true),
    });
}

SdfShape Bookshelf(uint32_t seed) {
    SdfShape frame = Sdf::Union({
        Sdf::Box(0.05f, 2, 1.6f).Move(-0.15f, 1, 0),
        Sdf::Box(0.35f, 2, 0.04f, 0.005f).Move(0, 1, 0.78f).Mirror(false, false, true),
        // Five shelves, 0.49 m apart, from 0.02 to 1.98 m.
        Sdf::Box(0.35f, 0.04f, 1.52f, 0.005f).Move(0, 1, 0).Repeat({0, 0.49f, 0}, {0, 2, 0}),
    });

    std::mt19937 random(seed);
    std::uniform_real_distribution<float> unit(0.0f, 1.0f);
    std::uniform_int_distribution<uint32_t> cover(1, kBookSlots);
    std::vector<SdfShape> books;
    for (float shelfTop : {0.04f, 0.53f, 1.02f, 1.51f}) {
        float z = -0.74f + unit(random) * 0.2f;
        for (int i = 0; i < 6; ++i) {
            float width = 0.04f + unit(random) * 0.04f;
            float height = 0.24f + unit(random) * 0.14f;
            if (z + width > 0.74f) break;
            books.push_back(Sdf::Box(0.22f, height, width, 0.004f).Move(0.02f, shelfTop + height / 2, z + width / 2).Slot(cover(random)));
            z += width + 0.005f + (i == 2 ? 0.3f : 0.0f);
        }
    }
    return frame.Union(Sdf::Union(books));
}

SdfShape FlutedColumn(float radius, float height, uint32_t flutes) {
    const float plinth = 0.12f;
    float shaftHeight = height - 2 * plinth;
    SdfShape groove = Sdf::Cylinder(radius * 0.12f, shaftHeight - 0.1f).Move(radius * 1.02f, 0, 0);
    SdfShape shaft = Sdf::Cylinder(radius, shaftHeight).Subtract(groove.RepeatPolar(flutes), 0.01f).Move(0, plinth + shaftHeight / 2, 0);
    SdfShape block = Sdf::Box(radius * 2.6f, plinth, radius * 2.6f, 0.015f);
    return Sdf::Union({
        shaft,
        block.Move(0, plinth / 2, 0),
        block.Move(0, height - plinth / 2, 0),
        Sdf::Torus(radius * 1.02f, 0.035f).Move(0, plinth + 0.03f, 0),
        Sdf::Torus(radius * 1.02f, 0.035f).Move(0, height - plinth - 0.03f, 0),
    });
}

SdfShape WallWithDoorway(float length, float height, float thickness, float doorWidth, float doorHeight, bool arched) {
    SdfShape wall = Sdf::Box(thickness, height, length).Move(0, height / 2, 0);
    // The cutter is a little thicker than the wall so it cuts cleanly through both faces.
    SdfShape opening = arched ? Sdf::Union({
                                    Sdf::Box(thickness + 0.1f, doorHeight - doorWidth / 2, doorWidth).Move(0, (doorHeight - doorWidth / 2) / 2 - 0.01f, 0),
                                    Sdf::Cylinder(doorWidth / 2, thickness + 0.1f).RotateZ(90).Move(0, doorHeight - doorWidth / 2, 0),
                                })
                              : Sdf::Box(thickness + 0.1f, doorHeight, doorWidth).Move(0, doorHeight / 2 - 0.01f, 0);
    return wall.Subtract(opening);
}

SdfShape Crate(float size) {
    float half = size / 2;
    // Thin slabs a little bigger than the crate, repeated every quarter of its size, carve the seams.
    SdfShape seamsAlongY = Sdf::Box(size + 0.02f, 0.012f, size + 0.02f).Repeat({0, size / 4, 0}, {0, 1, 0});
    SdfShape seamsAlongX = Sdf::Box(0.012f, size + 0.02f, size + 0.02f).Repeat({size / 4, 0, 0}, {1, 0, 0});
    SdfShape inner = Sdf::Box(size - 0.016f, size - 0.016f, size - 0.016f);
    return Sdf::Box(size, size, size, 0.02f)
        .Subtract(seamsAlongY.Subtract(inner))
        .Subtract(seamsAlongX.Intersect(Sdf::Box(size + 0.02f, 0.02f, size + 0.02f).Move(0, half, 0)).Subtract(inner));
}

SdfShape Barrel() {
    SdfShape body = Sdf::Cylinder(0.36f, 0.9f).Intersect(Sdf::Ellipsoid(0.42f, 0.62f, 0.42f), 0.02f);
    // Hoops sit on the surface: the body is 0.36 m in radius from y = -0.3 to 0.3.
    SdfShape hoop = Sdf::Torus(0.355f, 0.018f).Move(0, 0.3f, 0).Mirror(false, true, false);
    SdfShape middleHoop = Sdf::Torus(0.362f, 0.018f);
    return Sdf::Union({body, Sdf::Union({hoop, middleHoop}).Slot(1)}).Move(0, 0.45f, 0);
}

SdfShape HangingLamp(float cordLength) {
    return Sdf::Union({
        Sdf::Cylinder(0.012f, cordLength).Move(0, kHangingLampBulbRadius + cordLength / 2 - 0.02f, 0),
        Sdf::Sphere(kHangingLampBulbRadius).Slot(1),
    });
}

SdfShape LampPost() {
    return Sdf::Union({
        Sdf::Box(0.4f, 0.1f, 0.4f, 0.01f).Move(0, 0.05f, 0),
        Sdf::Cylinder(0.05f, 2.4f).Move(0, 1.25f, 0),
        Sdf::Torus(0.07f, 0.025f).Move(0, 2.42f, 0),
        Sdf::Sphere(kLampPostBulbRadius).Move(0, kLampPostBulbHeight, 0).Slot(1),
    });
}

SdfShape WallLight() {
    return Sdf::Union({
        Sdf::Box(0.18f, 0.05f, 0.05f, 0.005f).Move(0.09f, 0, 0),
        Sdf::Sphere(kWallLightBulbRadius).Move(kWallLightBulbOffset, 0, 0).Slot(1),
    });
}

}  // namespace Shapes
