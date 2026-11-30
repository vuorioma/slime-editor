#include "core/Primitives.h"
#include "core/Scene.h"
#include "core/Sound.h"

#include <doctest/doctest.h>

TEST_CASE("a sound is full within its reference, halves at each doubling past it, and is silent at its range") {
    CHECK(SoundGain(0.0f, 2, 100) == doctest::Approx(1));
    CHECK(SoundGain(1.5f, 2, 100) == doctest::Approx(1).epsilon(0.01));
    // Far inside the range, the fade barely counts: the inverse distance rules.
    CHECK(SoundGain(4.0f, 2, 1000) == doctest::Approx(0.5).epsilon(0.01));
    CHECK(SoundGain(8.0f, 2, 1000) == doctest::Approx(0.25).epsilon(0.01));
    CHECK(SoundGain(100.0f, 2, 100) == 0);
    CHECK(SoundGain(150.0f, 2, 100) == 0);
    // It falls all the way out.
    float previous = 2;
    for (float d = 0; d < 100; d += 0.5f) {
        float gain = SoundGain(d, 2, 100);
        CHECK(gain <= previous);
        previous = gain;
    }
    CHECK(SoundGain(99.0f, 2, 100) < 0.001f);
}

TEST_CASE("validation finds sounds without a file or with a bad range or pitch") {
    Scene scene;
    scene.AddMaterial({});
    Object object("Torch", Primitives::Box(1, 1, 1), {0});
    object.sounds = {{.file = "fire.ogg", .loop = true}};
    scene.Add(object);
    CHECK(scene.Validate().empty());
    object.sounds = {{.file = ""}, {.file = "a.ogg", .reference = 5, .range = 5}, {.file = "b.ogg", .pitch = 0}};
    scene.Add(object);
    CHECK(scene.Validate().size() == 3);
}
