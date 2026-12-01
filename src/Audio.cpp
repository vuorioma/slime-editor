#include "Audio.h"
#include "Common.h"
#include "core/Paths.h"
#include "core/Scene.h"

#include <x3daudio.h>
#include <xaudio2.h>

#define STB_VORBIS_HEADER_ONLY
#pragma warning(push, 0)
#include <stb_vorbis.c>
#pragma warning(pop)

#include <algorithm>
#include <chrono>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <mutex>
#include <thread>
#include <unordered_map>

// The folder of this program's sounds, in src/entry/SoundDir.cpp.
extern const char* const kSoundDir;

namespace {

constexpr uint32_t kMaxOneShots = 64;
constexpr float kMaxPitch = 4.0f;
// The Objects' sounds change volume and panning together, once a frame.
constexpr UINT32 kFrameChanges = 1;
// Music streams in buffers of this many frames (about 0.19 s at 44.1 kHz), this many queued at a time.
constexpr uint32_t kStreamFrames = 8192;
constexpr uint32_t kStreamBuffers = 4;

// A sound decoded whole, mixed down to mono.
struct SoundClip {
    std::vector<float> samples;
    uint32_t sampleRate = 0;
};

// The file of a Sound: the program's sounds, else the object library's (<object>/<file>).
std::string SoundPath(const std::string& file) {
    std::error_code error;
    std::string path = SoundDir(kSoundDir) + "/" + file;
    if (std::filesystem::exists(path, error)) return path;
    size_t slash = file.find('/');
    if (slash != std::string::npos) {
        std::string object = ContentPath("content/objects/" + file.substr(0, slash) + "/sounds/" + file.substr(slash + 1));
        if (std::filesystem::exists(object, error)) return object;
    }
    Fatal("Sound %s not found in %s or the object library", file.c_str(), SoundDir(kSoundDir).c_str());
}

std::string Extension(const std::string& path) {
    std::string extension = std::filesystem::path(path).extension().string();
    std::transform(extension.begin(), extension.end(), extension.begin(), [](char c) { return (char)tolower(c); });
    return extension;
}

// The mean of each frame's channels.
std::vector<float> MixDown(const float* interleaved, size_t frames, uint32_t channels) {
    std::vector<float> mono(frames);
    for (size_t i = 0; i < frames; ++i) {
        float sum = 0;
        for (uint32_t c = 0; c < channels; ++c) sum += interleaved[i * channels + c];
        mono[i] = sum / (float)channels;
    }
    return mono;
}

SoundClip LoadOgg(const std::string& path) {
    int channels = 0, rate = 0;
    short* decoded = nullptr;
    int frames = stb_vorbis_decode_filename(path.c_str(), &channels, &rate, &decoded);
    if (frames < 0 || channels <= 0) Fatal("Cannot decode %s", path.c_str());
    std::vector<float> interleaved((size_t)frames * channels);
    for (size_t i = 0; i < interleaved.size(); ++i) interleaved[i] = decoded[i] / 32768.0f;
    free(decoded);
    return {MixDown(interleaved.data(), frames, channels), (uint32_t)rate};
}

// PCM WAV of 8, 16, 24 or 32 bit integers, or 32 bit floats.
SoundClip LoadWav(const std::string& path) {
    std::ifstream in(path, std::ios::binary);
    std::vector<uint8_t> bytes((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
    auto u16 = [&](size_t at) { return (uint32_t)(bytes[at] | bytes[at + 1] << 8); };
    auto u32 = [&](size_t at) { return u16(at) | u16(at + 2) << 16; };
    if (bytes.size() < 12 || memcmp(bytes.data(), "RIFF", 4) != 0 || memcmp(bytes.data() + 8, "WAVE", 4) != 0)
        Fatal("%s is not a WAV file", path.c_str());
    uint32_t format = 0, channels = 0, rate = 0, bits = 0;
    size_t data = 0, dataSize = 0;
    for (size_t at = 12; at + 8 <= bytes.size();) {
        uint32_t size = u32(at + 4);
        size_t body = at + 8;
        if (body + size > bytes.size()) size = (uint32_t)(bytes.size() - body);
        if (memcmp(&bytes[at], "fmt ", 4) == 0 && size >= 16) {
            format = u16(body);
            channels = u16(body + 2);
            rate = u32(body + 4);
            bits = u16(body + 14);
            if (format == 0xFFFE && size >= 26) format = u16(body + 24);  // WAVE_FORMAT_EXTENSIBLE: its subformat
        } else if (memcmp(&bytes[at], "data", 4) == 0) {
            data = body;
            dataSize = size;
        }
        at = body + size + (size & 1);
    }
    bool pcm = format == 1 && (bits == 8 || bits == 16 || bits == 24 || bits == 32);
    bool floats = format == 3 && bits == 32;
    if (!data || !channels || !rate || !(pcm || floats)) Fatal("%s: unsupported WAV format %u, %u bits", path.c_str(), format, bits);
    uint32_t bytesPerSample = bits / 8;
    size_t count = dataSize / bytesPerSample / channels * channels;
    std::vector<float> interleaved(count);
    for (size_t i = 0; i < count; ++i) {
        const uint8_t* p = &bytes[data + i * bytesPerSample];
        float value;
        if (floats) memcpy(&value, p, 4);
        else if (bits == 8) value = (p[0] - 128) / 128.0f;
        else if (bits == 16) value = (int16_t)(p[0] | p[1] << 8) / 32768.0f;
        else if (bits == 24) value = (int32_t)((uint32_t)(p[0] << 8 | p[1] << 16 | p[2] << 24)) / 2147483648.0f;
        else value = (int32_t)(p[0] | p[1] << 8 | p[2] << 16 | (uint32_t)p[3] << 24) / 2147483648.0f;
        interleaved[i] = value;
    }
    return {MixDown(interleaved.data(), count / channels, channels), rate};
}

WAVEFORMATEX FloatFormat(uint32_t channels, uint32_t sampleRate) {
    WAVEFORMATEX format = {};
    format.wFormatTag = WAVE_FORMAT_IEEE_FLOAT;
    format.nChannels = (WORD)channels;
    format.nSamplesPerSec = sampleRate;
    format.wBitsPerSample = 32;
    format.nBlockAlign = (WORD)(4 * channels);
    format.nAvgBytesPerSec = sampleRate * format.nBlockAlign;
    return format;
}

// X3DAudio is left-handed; the engine is right-handed (core/Math.h), so z turns around.
X3DAUDIO_VECTOR LeftHanded(float3 v) { return {v.x, v.y, -v.z}; }

// Wakes the music thread whenever a streamed buffer has played, to queue the next.
class StreamCallback : public IXAudio2VoiceCallback {
public:
    HANDLE wake = nullptr;
    void STDMETHODCALLTYPE OnBufferEnd(void*) override { SetEvent(wake); }
    void STDMETHODCALLTYPE OnVoiceProcessingPassStart(UINT32) override {}
    void STDMETHODCALLTYPE OnVoiceProcessingPassEnd() override {}
    void STDMETHODCALLTYPE OnStreamEnd() override {}
    void STDMETHODCALLTYPE OnBufferStart(void*) override {}
    void STDMETHODCALLTYPE OnLoopEnd(void*) override {}
    void STDMETHODCALLTYPE OnVoiceError(void*, HRESULT) override {}
};

}  // namespace

struct Audio::Impl {
    // A mono voice playing a SoundClip from an Object (object >= 0) or a point.
    struct Voice {
        IXAudio2SourceVoice* voice = nullptr;
        uint32_t sampleRate = 0;
        Sound sound;
        int32_t object = -1;
        float3 position;
        bool oneShot = true;
    };
    // A music file, decoded as it plays.
    struct Stream {
        stb_vorbis* vorbis = nullptr;
        IXAudio2SourceVoice* voice = nullptr;
        uint32_t channels = 0;
        std::vector<float> buffers[kStreamBuffers];
        uint32_t next = 0;  // the buffer to fill next: the oldest, once it has played
        float volume = 0, target = 0, fadeRate = 0;  // fadeRate: volume per second
        bool loop = true;
        bool ended = false;  // all of it is queued
    };

    IXAudio2* xaudio = nullptr;
    IXAudio2MasteringVoice* master = nullptr;
    uint32_t outputChannels = 0;
    X3DAUDIO_HANDLE x3d = {};

    std::unordered_map<std::string, std::unique_ptr<SoundClip>> clips;
    std::vector<Voice> playing;
    std::vector<Voice> idle;  // stopped one-shot voices, to play again at their sample rate
    uint32_t oneShots = 0;
    std::vector<Transform> world;  // the Objects, where the last Update had them
    float3 listener;

    std::mutex musicMutex;  // the streams, shared with the music thread
    std::vector<std::unique_ptr<Stream>> streams;
    StreamCallback callback;
    std::thread musicThread;
    bool quit = false;

    const SoundClip& ClipOf(const std::string& file) {
        std::unique_ptr<SoundClip>& clip = clips[file];
        if (!clip) {
            std::string path = SoundPath(file);
            clip = std::make_unique<SoundClip>(Extension(path) == ".wav" ? LoadWav(path) : LoadOgg(path));
            if (clip->samples.empty()) Fatal("Sound %s is empty", path.c_str());
        }
        return *clip;
    }

    // Starts sound on a voice of the clip's rate; phase is where in the clip a loop starts, so copies drift apart.
    void Start(const Sound& sound, int32_t object, float3 position, bool oneShot, uint32_t phase) {
        const SoundClip& clip = ClipOf(sound.file);
        Voice voice;
        auto spare = std::find_if(idle.begin(), idle.end(), [&](const Voice& v) { return v.sampleRate == clip.sampleRate; });
        if (oneShot && spare != idle.end()) {
            voice = *spare;
            idle.erase(spare);
        } else {
            WAVEFORMATEX format = FloatFormat(1, clip.sampleRate);
            CHECK_HR(xaudio->CreateSourceVoice(&voice.voice, &format, 0, kMaxPitch));
            voice.sampleRate = clip.sampleRate;
        }
        voice.sound = sound;
        voice.object = object;
        voice.position = position;
        voice.oneShot = oneShot;

        XAUDIO2_BUFFER buffer = {};
        buffer.AudioBytes = (UINT32)(clip.samples.size() * sizeof(float));
        buffer.pAudioData = (const BYTE*)clip.samples.data();
        buffer.Flags = XAUDIO2_END_OF_STREAM;
        if (!oneShot) {
            buffer.LoopCount = XAUDIO2_LOOP_INFINITE;
            buffer.PlayBegin = phase % (UINT32)clip.samples.size();
        }
        if (FAILED(voice.voice->SubmitSourceBuffer(&buffer))) {
            buffer.PlayBegin = 0;
            CHECK_HR(voice.voice->SubmitSourceBuffer(&buffer));
        }
        voice.voice->SetFrequencyRatio(std::clamp(sound.pitch, 1.0f / 1024, kMaxPitch));
        Place(voice);
        CHECK_HR(xaudio->CommitChanges(kFrameChanges));
        voice.voice->Start();
        if (oneShot) ++oneShots;
        playing.push_back(voice);
    }

    float3 Where(const Voice& voice) const {
        if (voice.object < 0) return voice.position;
        const Transform& at = world[std::min((size_t)voice.object, world.size() - 1)];
        return at.Apply(voice.sound.offset);
    }

    // Its volume for the distance from the listener and its panning for the direction, applied at the next commit.
    void Place(const Voice& voice) {
        float3 position = Where(voice);
        float gain = SoundGain(Length(position - listener), voice.sound.reference, voice.sound.range);

        // The distance is in the gain, so X3DAudio only pans: a flat curve.
        static X3DAUDIO_DISTANCE_CURVE_POINT flatPoints[2] = {{0.0f, 1.0f}, {1.0f, 1.0f}};
        static X3DAUDIO_DISTANCE_CURVE flat = {flatPoints, 2};
        X3DAUDIO_EMITTER emitter = {};
        emitter.OrientFront = {0, 0, 1};
        emitter.OrientTop = {0, 1, 0};
        emitter.Position = LeftHanded(position);
        emitter.ChannelCount = 1;
        emitter.CurveDistanceScaler = 1.0f;
        emitter.pVolumeCurve = &flat;
        float matrix[XAUDIO2_MAX_AUDIO_CHANNELS] = {};
        X3DAUDIO_DSP_SETTINGS dsp = {};
        dsp.SrcChannelCount = 1;
        dsp.DstChannelCount = outputChannels;
        dsp.pMatrixCoefficients = matrix;
        X3DAudioCalculate(x3d, &listenerState, &emitter, X3DAUDIO_CALCULATE_MATRIX, &dsp);
        voice.voice->SetOutputMatrix(master, 1, outputChannels, matrix, kFrameChanges);
        voice.voice->SetVolume(gain * voice.sound.volume, kFrameChanges);
    }

    X3DAUDIO_LISTENER listenerState = {};

    void SetListener(const Camera& camera) {
        listener = camera.position;
        listenerState.Position = LeftHanded(camera.position);
        listenerState.OrientFront = LeftHanded(camera.Forward());
        listenerState.OrientTop = LeftHanded(camera.Up());
    }

    void MusicLoop() {
        auto last = std::chrono::steady_clock::now();
        for (;;) {
            // A buffer ending wakes it; fades step at least every 20 ms.
            WaitForSingleObject(callback.wake, 20);
            std::lock_guard lock(musicMutex);
            if (quit) return;
            auto now = std::chrono::steady_clock::now();
            float dt = std::chrono::duration<float>(now - last).count();
            last = now;
            for (size_t i = 0; i < streams.size();) {
                Stream& stream = *streams[i];
                float step = stream.fadeRate * dt;
                stream.volume = stream.volume < stream.target ? std::min(stream.target, stream.volume + step)
                                                              : std::max(stream.target, stream.volume - step);
                stream.voice->SetVolume(stream.volume);
                Refill(stream);
                XAUDIO2_VOICE_STATE state;
                stream.voice->GetState(&state, XAUDIO2_VOICE_NOSAMPLESPLAYED);
                bool faded = stream.target == 0 && stream.volume == 0;
                if (faded || (stream.ended && state.BuffersQueued == 0)) {
                    Close(stream);
                    streams.erase(streams.begin() + i);
                } else {
                    ++i;
                }
            }
        }
    }

    // Decodes into every buffer that has played, and queues it.
    void Refill(Stream& stream) {
        while (!stream.ended) {
            XAUDIO2_VOICE_STATE state;
            stream.voice->GetState(&state, XAUDIO2_VOICE_NOSAMPLESPLAYED);
            if (state.BuffersQueued >= kStreamBuffers) return;
            std::vector<float>& buffer = stream.buffers[stream.next];
            buffer.resize((size_t)kStreamFrames * stream.channels);
            int capacity = (int)buffer.size();
            int frames = stb_vorbis_get_samples_float_interleaved(stream.vorbis, (int)stream.channels, buffer.data(), capacity);
            if (frames == 0 && stream.loop) {
                stb_vorbis_seek_start(stream.vorbis);
                frames = stb_vorbis_get_samples_float_interleaved(stream.vorbis, (int)stream.channels, buffer.data(), capacity);
            }
            if (frames == 0) {
                stream.ended = true;
                return;
            }
            XAUDIO2_BUFFER submit = {};
            submit.AudioBytes = (UINT32)(frames * stream.channels * sizeof(float));
            submit.pAudioData = (const BYTE*)buffer.data();
            CHECK_HR(stream.voice->SubmitSourceBuffer(&submit));
            stream.next = (stream.next + 1) % kStreamBuffers;
        }
    }

    static void Close(Stream& stream) {
        stream.voice->DestroyVoice();
        stb_vorbis_close(stream.vorbis);
    }
};

Audio::Audio() = default;
Audio::~Audio() { Shutdown(); }

bool Audio::Enabled() const { return m_impl != nullptr; }

void Audio::Init() {
    if (m_impl) return;
    CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    auto impl = std::make_unique<Impl>();
    if (FAILED(XAudio2Create(&impl->xaudio, 0, XAUDIO2_DEFAULT_PROCESSOR))) {
        fprintf(stderr, "No audio: XAudio2 failed to start\n");
        return;
    }
    if (FAILED(impl->xaudio->CreateMasteringVoice(&impl->master))) {
        fprintf(stderr, "No audio: no output device\n");
        impl->xaudio->Release();
        return;
    }
    XAUDIO2_VOICE_DETAILS details;
    impl->master->GetVoiceDetails(&details);
    impl->outputChannels = details.InputChannels;
    DWORD channelMask = 0;
    impl->master->GetChannelMask(&channelMask);
    CHECK_HR(X3DAudioInitialize(channelMask, X3DAUDIO_SPEED_OF_SOUND, impl->x3d));
    impl->listenerState.OrientFront = {0, 0, 1};
    impl->listenerState.OrientTop = {0, 1, 0};
    impl->callback.wake = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    m_impl = std::move(impl);
    m_impl->musicThread = std::thread([impl = m_impl.get()] { impl->MusicLoop(); });
}

void Audio::Start(const Scene& scene, const Camera& camera) {
    if (!m_impl) return;
    m_impl->world = scene.WorldTransforms();
    m_impl->SetListener(camera);
    for (uint32_t i = 0; i < scene.objects.size(); ++i) {
        const std::vector<Sound>& sounds = scene.objects[i].sounds;
        for (uint32_t s = 0; s < sounds.size(); ++s)
            m_impl->Start(sounds[s], (int32_t)i, {}, !sounds[s].loop, (i * 2654435761u) ^ (s * 40503u));
    }
}

void Audio::Update(const Camera& camera, const std::vector<Transform>& world) {
    if (!m_impl) return;
    Impl& impl = *m_impl;
    impl.world = world;
    impl.SetListener(camera);
    for (size_t i = 0; i < impl.playing.size();) {
        Impl::Voice& voice = impl.playing[i];
        if (voice.oneShot) {
            XAUDIO2_VOICE_STATE state;
            voice.voice->GetState(&state, XAUDIO2_VOICE_NOSAMPLESPLAYED);
            if (state.BuffersQueued == 0) {
                voice.voice->Stop();
                impl.idle.push_back(voice);
                --impl.oneShots;
                impl.playing.erase(impl.playing.begin() + i);
                continue;
            }
        }
        impl.Place(voice);
        ++i;
    }
    CHECK_HR(impl.xaudio->CommitChanges(kFrameChanges));
}

void Audio::StopSounds() {
    if (!m_impl) return;
    Impl& impl = *m_impl;
    for (Impl::Voice& voice : impl.playing) voice.voice->DestroyVoice();
    impl.playing.clear();
    impl.oneShots = 0;
    impl.world.clear();
}

void Audio::Play(const Sound& sound, uint32_t object) {
    if (!m_impl || object >= m_impl->world.size() || m_impl->oneShots >= kMaxOneShots) return;
    float3 position = m_impl->world[object].Apply(sound.offset);
    if (Length(position - m_impl->listener) >= sound.range) return;
    m_impl->Start(sound, (int32_t)object, {}, true, 0);
}

void Audio::PlayAt(const Sound& sound, float3 position) {
    if (!m_impl || m_impl->oneShots >= kMaxOneShots || Length(position - m_impl->listener) >= sound.range) return;
    m_impl->Start(sound, -1, position, true, 0);
}

void Audio::PlayMusic(const std::string& file, float volume, float fadeSeconds, bool loop) {
    if (!m_impl) return;
    std::string path = SoundPath(file);
    int error = 0;
    stb_vorbis* vorbis = stb_vorbis_open_filename(path.c_str(), &error, nullptr);
    if (!vorbis) Fatal("Cannot open %s as Ogg Vorbis music (error %d)", path.c_str(), error);
    stb_vorbis_info info = stb_vorbis_get_info(vorbis);

    auto stream = std::make_unique<Impl::Stream>();
    stream->vorbis = vorbis;
    stream->channels = (uint32_t)info.channels;
    stream->loop = loop;
    stream->target = volume;
    stream->fadeRate = fadeSeconds > 0 ? std::max(volume, 0.01f) / fadeSeconds : 1e9f;
    stream->volume = fadeSeconds > 0 ? 0.0f : volume;
    WAVEFORMATEX format = FloatFormat(stream->channels, info.sample_rate);
    CHECK_HR(m_impl->xaudio->CreateSourceVoice(&stream->voice, &format, 0, XAUDIO2_DEFAULT_FREQ_RATIO, &m_impl->callback));
    stream->voice->SetVolume(stream->volume);

    std::lock_guard lock(m_impl->musicMutex);
    for (auto& old : m_impl->streams) {
        old->fadeRate = fadeSeconds > 0 ? std::max(old->volume, 0.01f) / fadeSeconds : 1e9f;
        old->target = 0;
    }
    m_impl->Refill(*stream);
    stream->voice->Start();
    m_impl->streams.push_back(std::move(stream));
    SetEvent(m_impl->callback.wake);
}

void Audio::StopMusic(float fadeSeconds) {
    if (!m_impl) return;
    std::lock_guard lock(m_impl->musicMutex);
    for (auto& stream : m_impl->streams) {
        stream->fadeRate = fadeSeconds > 0 ? std::max(stream->volume, 0.01f) / fadeSeconds : 1e9f;
        stream->target = 0;
    }
    SetEvent(m_impl->callback.wake);
}

void Audio::SetVolume(float volume) {
    if (m_impl) m_impl->master->SetVolume(std::max(volume, 0.0f));
}

void Audio::Shutdown() {
    if (!m_impl) return;
    Impl& impl = *m_impl;
    {
        std::lock_guard lock(impl.musicMutex);
        impl.quit = true;
    }
    SetEvent(impl.callback.wake);
    impl.musicThread.join();
    for (auto& stream : impl.streams) Impl::Close(*stream);
    for (Impl::Voice& voice : impl.playing) voice.voice->DestroyVoice();
    for (Impl::Voice& voice : impl.idle) voice.voice->DestroyVoice();
    impl.master->DestroyVoice();
    impl.xaudio->Release();
    CloseHandle(impl.callback.wake);
    m_impl.reset();
}
