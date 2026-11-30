# Roadmap to game development

What the engine needs before a game can be built on it and shipped to players. It renders well already: the wall
example holds 160 fps top-down with 32 rigged knights, 220 Objects and 44 torches (RTX 4070, DLSS Performance). What
it lacks is the rest of a game: things that move and collide, sound, a way to ship without the source tree, and the
tools to make content quickly. Each step ends with what shows it is done.

## 1. Ship a build that runs on another machine

Today a program reads its shape files from the source tree (`ENGINE_ROOT_DIR`), compiles every shader on first launch
(about 30 s for the wall) and bakes the sun and point light visibility on the player's machine (about 50 s).

1. **Precompile shaders at build time.** A build step runs the scene module generation and Slang/DXC for each game
   scene and writes the DXIL the shader cache already stores. The program reads it, and compiles only when a shape
   file changed (development).
2. **Bake at build time.** The same step bakes sun and point light visibility into the cache files the engine reads
   today (`sun_*.vis`), and the build packages them.
3. **A package layout.** Executable, DLLs, DDS textures, skies, shaders, bakes and shape files in one folder,
   found relative to the executable instead of `ENGINE_ROOT_DIR`.
4. **A release flag** that turns off file watching, the stats window and the debug views.

*Done when:* the wall example, copied to a clean Windows machine without the build tools, starts in a few seconds
and shows the same picture.

## 2. Things that move and collide

Collision is static boxes (`Object::colliders`) plus the player's capsule; a movable Object cannot collide.

1. **Dynamic and kinematic bodies.** A movable Object gets a Jolt body: kinematic (moved by the game, pushes the
   player) or dynamic (simulated, its transform written back each step). `Scene::Validate` stops rejecting
   movable + collision.
2. **Collision shapes beyond boxes**: spheres, capsules, and convex hulls, still declared in C++.
3. **Queries and events**: raycasts and shape casts against every body, with the Object hit; triggers (overlap
   volumes) and contact callbacks reaching the update function.
4. **Characters**: a capsule character controller for non-player characters, sharing the player's.
5. **Colliders that follow bones** for rigged Objects (hit boxes on limbs), from the same Bone fields the shape uses.

*Done when:* a game can throw crates that tumble and stack, the knights block the player, and a sword swing reports
which knight it hit.

## 3. Animation for characters

A rig plays one clip at a time (`Rig::clip`, `Rig::time`).

1. **Clip blending** (cross-fade between two clips) and a small state machine: idle, walk, run, attack, with
   transitions.
2. **Root motion**: the hips' travel in a clip moves the Object, so feet do not slide.
3. **Per-instance pose offsets** so a crowd does not move in lockstep, without a cost per knight.
4. **Simplified far characters**: past a distance, a rigged Object draws its shadow shape (capsules) instead of its
   parts. The shadow shape needs material slots and a gradient first (`IShadowShape::shadow` returns a plain float
   today).

*Done when:* a knight walks, stops, turns and attacks under game control with no visible pops, and 64 of them hold
the performance budget.

## 4. Sound

There is no audio.

1. **An audio backend** (XAudio2, or a library such as miniaudio): play, stop, loop and volume, streamed music.
2. **3D sound**: sources on Objects, attenuated and panned from the camera, with a listener on the camera.
3. **Simple occlusion** from the physics raycast (step 2), muffling a source behind a wall.

*Done when:* torches crackle where they are, footsteps follow the knights, and music plays across scenes.

## 5. Game structure

A program is one `Scene` built in C++ and one update function.

1. **Scene switching**: unload one scene and load another (menu, levels) without restarting, with the loading
   screen the engine already has.
2. **Adding and removing Objects at run time**, from Objects built ahead (spawn pools), since a new shape needs a
   compile. `HideObject` exists; spawning into reserved entries is the missing half.
3. **Game time**: a fixed-step update for gameplay and physics, separate from the frame's variable step.
4. **Input**: gamepad (XInput), and actions bound to keys and buttons instead of scan codes in game code.
5. **Saving**: a game's own state written and read; the engine needs only a place for it (a user folder) and the
   time and scene to restore.

*Done when:* a small game goes from a menu to two levels and back, saves between them, and plays with a gamepad.

## 6. Interface

Dear ImGui is the only UI: fine for tools, not for players.

1. **Game UI**: text with a real font, images and buttons, scaled to the window, drawn over the frame
   (health bars, menus, subtitles).
2. **World-space markers**: a point in the scene projected to the screen, for names and prompts above Objects.

*Done when:* the menu and the in-game interface of step 5's game are drawn without ImGui.

## 7. Content at speed

The engine is authored in Slang and C++; most of a game's time goes into content.

1. **A shape preview loop** for any shape file, not only library objects: `viewer` with a path, sliders for its
   `Params` from reflection, and a part-box overlay.
2. **Faster shape compiles**: a distance-only scene module for the passes that need no materials or gradients,
   and finite-difference normals in a preview mode. Today a large scene's march shader takes about 30 s.
3. **Level layout in a file**: where Objects stand, read at startup and on change, so placing props does not need
   a rebuild. Shapes stay per object and materials stay in C++.
4. **Colliders authored with the shape**: a box or capsule list beside each library object, used by default.

*Done when:* adding a new prop to a level takes minutes, and moving it takes seconds without restarting.

## 8. Robustness

1. **Lights that move**: today point lights are fixed (their shadows are baked). A light flagged movable is
   traced live and left out of the bake.
2. **Scene limits checked up front**: materials (256), physics bodies, list sizes and bake memory reported at load
   with what to change, instead of failing or slowing down silently.
3. **GPU compatibility**: run on a non-NVIDIA GPU (FSR path) and an 8 GB card; the bake budget scales to the
   memory available.
4. **A crash log** with the scene, settings and GPU, written next to the save data.

*Done when:* the step 5 game runs on an AMD GPU and an 8 GB NVIDIA GPU, and a forced error leaves a useful log.

## Not on this list

Rendering features a game can do without at first, for when one needs them: bounce light and reflections, glass,
a moving sun, and a baked distance representation for large static worlds.

## Order

1 and 2 first: without them no game ships, and nothing can be hit. 3 and 5 next, as the first game needs them;
4 and 6 alongside. 7 pays off from the first content onwards and can start any time; 8 before a release.
