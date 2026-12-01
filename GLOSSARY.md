# Glossary

**Scene** (`src/core/Scene.h`): the Objects, materials, lights and cameras a program hands to `RunApp`, with its
sky, ambient light and fog (`Environment`).

**Object**: a shape placed in the world: its transform (under an optional parent Object), values for the shape's
Params, and a material ID per material slot of the shape. Copies made with `At` share the shape. An Object may also
be dynamic, follow a rig, or collide as boxes and balls (`colliders`): a static body, one that follows a dynamic
Object as update moves it, or for a kinematic Object one that Jolt simulates. One without a shape only collides.

**Dynamic**: an Object that may move. It is left out of the bakes (sun and point light visibility), so its shadow is
traced live. Update moves it, unless it is kinematic; its colliders follow it and push what they meet.

**Kinematic**: a dynamic Object simulated by Jolt. Its colliders are a body that falls, bounces and tumbles, collides
with the static bodies, the player and the other kinematic Objects, and the engine places the Object where Jolt puts
the body each frame.

**Shape**: a signed distance function: a built-in primitive (`Primitives::`) or a `.slang` file whose struct
implements `IShape` (`bounds`, `eval`) or `IShapeParts`. It says what is where and which material slot paints it,
never which material. One shape is compiled once, however many Objects show it.

**Params**: the fields of a shape that each Object gives a value (`object.params["radius"]`). Changing one shows
the next frame, without a compile. `Bone` fields follow the joints of the Object's rig.

**Part**: how a shape in parts (`IShapeParts`) divides itself for culling, each with its own box (`partBounds`) and
distance (`evalPart`); the shape is their hard union. A shape without parts is one part. Parts belong to the shape
file: C++ never names one. See `ACCEL.md`.

**Entry**: what the GPU draws: one `GpuObject` per part of each Object, sharing the Object's transform, values and
materials. The BVH, tile lists and ray lists cull entries.

**Material** (`Material`): how a surface looks: glTF-style base color, metallic, roughness and emission, with
optional base color, ORM and normal textures, projected triplanar or by the primitive's own UV. Made with the
builders of `src/core/MaterialBuilders.h`; `Scene::AddMaterial` gives its **material ID** (up to 256).

**Material slot**: a number a shape paints its surface with (the last argument of `sdfBox<R>` and the other
leaves). The Object maps each slot to a material ID, so two Objects of one shape can look different. Where a smooth
blend joins two slots, their materials blend.

**Light** (`Light`): a point light (position, color, range, bulb radius) or a directional one, the sun (direction,
color). Either may cast shadows. Without a directional light, the sky's brightest texels become the sun.

**Camera** (`Camera`): a perspective view from a position, turned by yaw then pitch, with a vertical field of view
and a near plane (the far plane is infinite). The Scene's first camera is where the program starts; the free-fly
controller moves it (WASD, Q/E, mouse).
