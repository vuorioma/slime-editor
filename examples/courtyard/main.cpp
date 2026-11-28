// A castle courtyard in the sun, built in Courtyard.cpp.
// F1 to F3 choose how to move; Escape frees the mouse.

#include "Courtyard.h"
#include "Engine.h"

int main(int argc, char** argv) {
    Scene scene = BuildCourtyard();
    // An invisible floor under the whole courtyard: an Object with a collider and no shape.
    Object ground;
    ground.name = "Ground";
    ground.colliders = {Collider::Box({200, 1, 200}, {0, -0.5f, 0})};
    scene.Add(ground);
    return RunApp(argc, argv, scene, {.title = "Courtyard"});
}
