#pragma once

// A sound an Object plays (Object::sounds), or that the update function plays once (Audio::Play). The listener is the
// camera: a sound is panned by where it is from the camera and turned down with its distance (SoundGain). Nothing
// between them muffles it.

#include "core/Math.h"

#include <string>

struct Sound {
    // An .ogg or .wav file in the program's sounds/ folder (examples/<name>/sounds/), or <object>/<file> for one of
    // the object library's (content/objects/<object>/sounds/). Played mono: a stereo file is mixed down.
    std::string file;
    float volume = 1.0f;
    float pitch = 1.0f;  // playback speed: 2 is an octave up, at most 4
    bool loop = false;
    float3 offset;  // where it sounds from, in the Object's space
    // Full volume within reference meters, half as loud at each doubling of the distance past it, and faded to
    // nothing at range.
    float reference = 1.0f;
    float range = 40.0f;
};

// How loud a sound is at distance meters, from 1 down to 0: reference / distance past reference, times a fade that
// takes it smoothly to 0 at range.
inline float SoundGain(float distance, float reference, float range) {
    if (distance >= range) return 0.0f;
    float inverse = distance > reference ? reference / distance : 1.0f;
    float t = distance / range;
    float fade = (1 - t * t) * (1 - t * t);
    return inverse * fade;
}
