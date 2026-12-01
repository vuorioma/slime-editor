// The reference scene: a 24 x 24 m hall with two wings, built in Hall.cpp.
// F1 to F3 choose how to move; Escape frees the mouse.

#include "Engine.h"
#include "Hall.h"

int main(int argc, char** argv) {
    Scene scene = BuildHall();
    PlayerController player(scene.Add(PlayerAvatar(scene)), Collider::Capsule(0.3f, 1.8f));
    return RunApp(argc, argv, scene, {.title = "Hall"}, [&](Frame& frame) { player.Update(frame); });
}
