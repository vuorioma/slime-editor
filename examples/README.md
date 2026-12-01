# Examples

Programs built on the engine. Each folder has a `main.cpp` that builds a `Scene` and hands it to
`RunApp` (`src/Engine.h`), which opens a window and runs the game loop.

- `hello`: a few shapes, materials and a lamp, with an update function that orbits the camera.
- `hall`: the reference scene built in `Hall.cpp`.
- `courtyard`: a castle courtyard in the sun, built in `Courtyard.cpp`.
- `wall`: a 200 m curtain wall with six towers, built in `Wall.cpp` to load the engine with Objects: a column of 32 rigged knights marching along its walkway, among 44 lit torches, sentries, banners, weapon racks, barrels and crates, some 220 Objects in all. The torches crackle and the knights' steps sound at their feet.
- `wall2`: the wall example's curtain wall with its column of 32 knights standing still, each playing a clip of the walking knight's rig picked at random (all but the run), and another when it ends.
- `rig`: a mannequin whose parts follow the bones of a glTF rig (`Armature.glb`), playing its clip on two Objects.
- `gallery`: every primitive, modifier, operation and profile (extrusions and revolutions), each on its own station on a concrete floor.
- `kinematic`: 33 kinematic balls, simulated by Jolt, rolling around a bowl hollowed out of a block and pushing the player out of their way. Its textures come from several examples (`add_example` takes more than one texture folder).
- `spawner`: random primitives spawned at run time (`Frame::Spawn`), five a second, over a floor. Each one is kinematic with a box collider around it, so Jolt drops it onto the floor and the pile, and it is despawned after 20 s.
- `city`: a downtown of box buildings, all one shape with a side, a height and a kind.
- `materials`: a grid of cubes, one per texture set and variant.
- `lookdev`: a look-development scene for judging reflections, transmission and the overall image by eye: a black mirror pool with orbiting balls and turning mirror panels, a material chart (eight materials by seven roughnesses, 0 a mirror), a glass gallery (clear, tinted by thickness, jelly, frosted, milky, stained), a mirror hall with rigged knights and sliding glass doors, every texture on a sphere and a cube, the library's props, the gallery's stations and some 260 random primitives, a few dozen of them moving with colliders that push the player. 1 to 7 jump to each area, Tab orbits.
- `portal`: scene switching. Two worlds, a sunny plaza and a hall at night, each with a portal; walking through it loads the other world (`Frame::SwitchScene`), as does Tab. `RunApp` takes both scenes, and the program's own state (a trips counter) carries over.
- `viewer`: one object of the library (`content/objects`), named on the command line (`viewer yellow_sports_car`), on a checkered floor with the camera orbiting it. Only that object's shape is compiled; the dropdown restarts the viewer with another.

## Adding one

1. Make a folder here, such as `examples/garden/`, with a `main.cpp`:

   ```cpp
   #include "Engine.h"

   int main(int argc, char** argv) {
       Scene scene;
       uint32_t grass = scene.AddMaterial({.name = "Grass", .baseColor = {0.2f, 0.5f, 0.1f}});
       Object ground("Ground", Primitives::Box({20, 1, 20}), {grass});
       ground.colliders = {Collider::Box({20, 1, 20})};
       scene.Add(ground.At({0, -0.5f, 0}));
       scene.AddCamera({0, 1.6f, 5}, {0, 0, 0});
       // The player: an avatar to draw, a capsule to collide as, and a controller to move them (src/PlayerController.h).
       PlayerController player(scene.Add(PlayerAvatar(scene)), Collider::Capsule(0.3f, 1.8f));
       return RunApp(argc, argv, scene, {.title = "Garden"}, [&](Frame& frame) {
           // Runs once per frame: the player first, which places the camera, then the program's own logic.
           player.Update(frame);
           if (frame.KeyPressed(ScanCode::R)) frame.camera.yaw += Radians(90);
       });
   }
   ```

2. Add `add_example(garden)` to `examples/CMakeLists.txt`.
3. Build with `scripts\build.cmd release garden` and run `build\release\bin\garden.exe`.

An example's own shapes are `.slang` files in a `shapes/` folder beside its `main.cpp`, loaded with
`Shape::Load(ContentPath("examples/garden/shapes/pond.slang"))`; see the main README for what such a file holds, and reuse `Objects::` from `content/objects` where one fits.

Every example takes the same command-line options (`--size`, `--vsync`, `--frames`, ...), listed
in `src/Engine.h`.
