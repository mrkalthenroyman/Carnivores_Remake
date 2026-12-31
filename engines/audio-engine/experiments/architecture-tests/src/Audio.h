#pragma once

#include <cstddef>
#include <cstdint>
#include <memory>
#include <vector>

namespace audio {
constexpr std::uint32_t kDefaultSourceSampleRate = 22050;
constexpr std::uint32_t kDefaultOutputSampleRate = 48000;
constexpr std::uint32_t kMaxSourceSampleRate = 384000;
constexpr std::size_t kOutputChannels = 2;
constexpr std::size_t kMaxVoices = 64;
constexpr std::size_t kMaxAmbientFadeOuts = 3;
constexpr float kMinRadius = 512.0f;
constexpr float kFadeStartDistance = 6000.0f;
constexpr float kFadeRange = 4000.0f;
constexpr float kAttenuationRef = 1224.0f;
constexpr float kLegacy3DGainScale = 200.0f / 256.0f;
constexpr float kLegacy2DGainScale = 180.0f / 256.0f;

enum class ResampleQuality : std::uint8_t { Linear, CubicHermite, Bandlimited };
enum class SpatialMode : std::uint8_t { LegacySymmetric, TrueForwardBack };
struct Vec3 { float x = 0, y = 0, z = 0; };
struct ListenerState {
    Vec3 position{};
    float yawRadians = 0, cosYaw = 1, sinYaw = 0;
};
struct VoiceHandle {
    std::uint32_t id = 0;
    explicit operator bool() const noexcept { return id != 0; }
};

// View overloads copy PCM on the calling thread before returning.
struct SoundBufferView {
    const std::int16_t* samples = nullptr;
    std::size_t sampleCount = 0;
    std::uint32_t sampleRate = kDefaultSourceSampleRate;
    static SoundBufferView fromPcm16Bytes(const std::int16_t* p, int bytes,
                                         std::uint32_t rate = kDefaultSourceSampleRate) noexcept {
        if (!p || bytes <= 0 || (bytes & 1)) return {};
        return {p, static_cast<std::size_t>(bytes / 2), rate};
    }
    bool valid() const noexcept { return samples && sampleCount && sampleRate && sampleRate <= kMaxSourceSampleRate; }
};
struct SoundBuffer {
    std::vector<std::int16_t> samples;
    std::uint32_t sampleRate = kDefaultSourceSampleRate;
    SoundBufferView view() const noexcept { return {samples.data(), samples.size(), sampleRate}; }
    bool valid() const noexcept { return !samples.empty() && sampleRate != 0 && sampleRate <= kMaxSourceSampleRate; }
    static std::shared_ptr<const SoundBuffer> create(const std::int16_t*, std::size_t,
        std::uint32_t rate = kDefaultSourceSampleRate);
};
using SoundBufferPtr = std::shared_ptr<const SoundBuffer>;
struct AudioConfig {
    std::uint32_t outputSampleRate = kDefaultOutputSampleRate;
    std::size_t maxVoices = kMaxVoices;
    float masterVolume = 1;
    bool softLimiter = true;
    ResampleQuality resampleQuality = ResampleQuality::CubicHermite;
    SpatialMode spatialMode = SpatialMode::LegacySymmetric;
    bool useOsBackend = true;
};
struct EngineStats {
    std::size_t activeVoices = 0, stolenVoices = 0, pendingReclaims = 0;
    std::uint64_t renderedFrames = 0;
    std::uint32_t outputSampleRate = kDefaultOutputSampleRate, deviceRecoveries = 0;
    bool initialized = false, backendRunning = false;
    std::uint64_t droppedCommands = 0;
};

enum class BackendStage : std::uint8_t {
    None, Configuration, Resource, Unavailable, Thread, ComInit, Enumerator, Device,
    Activate, MixFormat, UnsupportedFormat, Event, Initialize, SetEvent,
    BufferSize, RenderService, Prime, Start, Wait, Padding, GetBuffer, ReleaseBuffer
};
struct BackendError {
    BackendStage stage = BackendStage::None;
    std::int32_t nativeCode = 0;
    std::uint64_t occurrences = 0;
};

// Lifecycle operations must be externally serialized with all other calls.
// One render caller at a time. With an OS backend, do not call renderFrames*.
class Engine {
public:
    Engine();
    ~Engine();
    Engine(const Engine&) = delete;
    Engine& operator=(const Engine&) = delete;
    bool initialize(const AudioConfig& = {});
    void shutdown();
    bool isInitialized() const noexcept;
    void stopAll(bool immediate = false);
    void setMasterVolume(float);
    float getMasterVolume() const noexcept;
    void setResampleQuality(ResampleQuality);
    void setSpatialMode(SpatialMode);
    // Call regularly on a game/control thread. Owners are released here.
    std::size_t collectGarbage();
    // Listener and voice updates retain only the latest value per render block.
    void setListener(float x, float y, float z, float yawRadians);
    VoiceHandle play2D(const SoundBufferView&, float volume = 1, float pitch = 1, bool loop = false);
    VoiceHandle play3D(const SoundBufferView&, const Vec3&, float volume = 1, float pitch = 1, bool loop = false);
    VoiceHandle play2D(const SoundBufferPtr&, float volume = 1, float pitch = 1, bool loop = false);
    VoiceHandle play3D(const SoundBufferPtr&, const Vec3&, float volume = 1, float pitch = 1, bool loop = false);
    void stopVoice(VoiceHandle, bool immediate = false);
    // Returns whether the handle was live when the stop was requested.
    bool tryStopVoice(VoiceHandle, bool immediate = false) noexcept;
    // Returns false if the handle is no longer live or the values are invalid.
    bool updateVoice(VoiceHandle, const Vec3&, float volume, float pitch = 1);
    // Register immutable PCM once after loading. Unregister before freeing or reusing its address.
    bool registerSound(const SoundBufferView&);
    void unregisterSound(const SoundBufferView&);
    void clearSounds();
    BackendError getBackendError() const noexcept;
    void setAmbient2D(const SoundBufferView&, float targetVolume = 1);
    void setAmbient2D(const SoundBufferPtr&, float targetVolume = 1);
    void clearAmbient2D();
    void setAmbient3D(const SoundBufferView&, const Vec3&, float volume = 1);
    void setAmbient3D(const SoundBufferPtr&, const Vec3&, float volume = 1);
    void clearAmbient3D();
    void renderFramesFloat(float* interleavedStereo, std::size_t frames);
    void renderFramesInt16(std::int16_t* interleavedStereo, std::size_t frames);
    EngineStats getStats() const noexcept;
    static Engine& instance();
private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
};
void computeSpatialGains(const ListenerState&, const Vec3&, float, bool,
                         float& left, float& right, SpatialMode = SpatialMode::LegacySymmetric) noexcept;
float softLimitSample(float) noexcept;
} // namespace audio

