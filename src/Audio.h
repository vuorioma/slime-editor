#pragma once

// Sound, through XAudio2: the Objects' sounds (Object::sounds), sounds the update function plays once, and music.
// The listener is the camera. A sound on an Object follows it, panned by where it is from the camera (X3DAudio) and
// turned down with its distance (SoundGain in core/Sound.h); walls do not muffle it yet. Music is the program's, not
// the scene's: it streams on a thread of its own, so it plays on through the loading screen and the scene changing.
//
// Without an audio device (or with --mute) every call does nothing. Plain C++: no Windows types.

#include "core/Camera.h"
#include "core/Sound.h"
#include "core/Transform.h"

#include <memory>
#include <string>
#include <vector>

class Scene;

class Audio {
public:
    Audio();
    ~Audio();
    Audio(const Audio&) = delete;
    Audio& operator=(const Audio&) = delete;

    // Plays sound once (sound.loop is ignored) from the Object of that index, following it until it ends. A sound out
    // of range of the camera is not started, and neither is one past the 64 already playing.
    void Play(const Sound& sound, uint32_t object);
    // Plays sound once from a fixed point in the world.
    void PlayAt(const Sound& sound, float3 position);

    // Streams an .ogg file of the program's sounds (Sound::file) as music, over what plays now, which fades out
    // while it fades in over fadeSeconds. Looping unless told not to.
    void PlayMusic(const std::string& file, float volume = 1.0f, float fadeSeconds = 1.0f, bool loop = true);
    void StopMusic(float fadeSeconds = 1.0f);

    // Every sound and the music, from 0 (silent) to 1.
    void SetVolume(float volume);
    // There is a device to play to.
    bool Enabled() const;

    // RunApp calls these: Init opens the default device, Start begins the scene's Objects' own sounds, Update places
    // the listener at the camera and every sound where its Object is now (world: the Objects' world transforms).
    // StopSounds stops every sound but the music, before another scene starts.
    void Init();
    void Start(const Scene& scene, const Camera& camera);
    void Update(const Camera& camera, const std::vector<Transform>& world);
    void StopSounds();
    void Shutdown();

private:
    struct Impl;
    std::unique_ptr<Impl> m_impl;
};
