#include "Audio.h"
#include <algorithm>
#include <array>
#include <atomic>
#include <cmath>
#include <condition_variable>
#include <cstring>
#include <exception>
#include <limits>
#include <mutex>
#include <new>
#include <thread>
#include <unordered_map>
#include <utility>

#if defined(_WIN32) && !defined(AUDIO_EXTERNAL_BACKEND)
#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <mmdeviceapi.h>
#include <audioclient.h>
#include <mmreg.h>
#endif

namespace audio {
namespace {
constexpr std::size_t kCommands = 1024, kOwners = 4096, kTails = 8;
constexpr std::size_t kRingSize = kOwners + 1;
constexpr float kPi = 3.14159265358979323846f;
constexpr int kSincBands = 41, kSincPhases = 256, kSincTaps = 32;
constexpr std::size_t kSincSize = std::size_t(kSincBands) * (kSincPhases + 1) * kSincTaps;
void buildSincTable(std::vector<float>& table) {
    if (!table.empty()) return;
    std::vector<float> built(kSincSize);
    constexpr double pi = 3.14159265358979323846;
    for (int band = 0; band < kSincBands; ++band) {
        const double cutoff = std::pow(2.0, -double(band) / 4.0);
        for (int phase = 0; phase <= kSincPhases; ++phase) {
            auto* dst = &built[(std::size_t(band) * (kSincPhases + 1) + phase) * kSincTaps];
            double sum = 0;
            for (int tap = 0; tap < kSincTaps; ++tap) {
                const double x = double(tap - 15) - double(phase) / kSincPhases;
                const double w = std::abs(x) >= 16 ? 0 :
                    0.42 + 0.5 * std::cos(pi*x/16) + 0.08 * std::cos(2*pi*x/16);
                const double y = cutoff * x;
                const double c = cutoff * (std::abs(y) < 1e-12 ? 1 : std::sin(pi*y)/(pi*y)) * w;
                dst[tap] = static_cast<float>(c); sum += c;
            }
            for (int tap = 0; tap < kSincTaps; ++tap) dst[tap] = static_cast<float>(dst[tap] / sum);
        }
    }
    table.swap(built);
}
float bounded(float x, float lo, float hi) noexcept {
    return std::isfinite(x) ? std::clamp(x, lo, hi) : 0.0f;
}
bool finite(const Vec3& p) noexcept {
    return std::isfinite(p.x) && std::isfinite(p.y) && std::isfinite(p.z);
}
float toFloat(std::int16_t s) noexcept { return static_cast<float>(s) / 32768.0f; }
std::int16_t toInt16(float x) noexcept {
    x = bounded(x, -1, 1);
    if (x <= -1) return -32768;
    return static_cast<std::int16_t>(std::lround(x * 32767.0f));
}
float sampleAt(const SoundBuffer& b, std::ptrdiff_t i, bool loop) noexcept {
    const auto n = static_cast<std::ptrdiff_t>(b.samples.size());
    if (loop) { i %= n; if (i < 0) i += n; }
    else i = std::clamp(i, std::ptrdiff_t(0), n - 1);
    return toFloat(b.samples[static_cast<std::size_t>(i)]);
}
float sample(const SoundBuffer& b, double p, bool loop, ResampleQuality quality) noexcept {
    const auto i = static_cast<std::ptrdiff_t>(p);
    const float t = static_cast<float>(p - static_cast<double>(i));
    const float a = sampleAt(b, i, loop), c = sampleAt(b, i + 1, loop);
    if (quality == ResampleQuality::Linear) return a + (c - a) * t;
    const float before = sampleAt(b, i - 1, loop), after = sampleAt(b, i + 2, loop);
    const float c1 = 0.5f * (c - before);
    const float c2 = before - 2.5f * a + 2.0f * c - 0.5f * after;
    const float c3 = 0.5f * (after - before) + 1.5f * (a - c);
    return ((c3 * t + c2) * t + c1) * t + a;
}
float sampleSinc(const SoundBuffer& b, double p, bool loop, const float* band) noexcept {
    const auto i = static_cast<std::ptrdiff_t>(p);
    const int phase = std::clamp(int((p - double(i)) * kSincPhases + 0.5), 0, kSincPhases);
    const float* kernel = band + phase * kSincTaps;
    float result = 0;
    if (i >= 15 && i + 16 < static_cast<std::ptrdiff_t>(b.samples.size())) {
        const auto* s = b.samples.data() + i - 15;
        for (int t = 0; t < kSincTaps; ++t) result += float(s[t]) * kernel[t];
    } else {
        for (int t = 0; t < kSincTaps; ++t) result += float(sampleAt(b, i + t - 15, loop)) * 32768.0f * kernel[t];
    }
    return result / 32768.0f;
}
enum class Type { Play, StopAll, Listener, Quality, Spatial, Ambient2, Ambient3, Clear2, Clear3 };
struct Command {
    Type type = Type::StopAll;
    SoundBufferPtr owner;
    Vec3 pos{};
    float volume = 1, pitch = 1, yaw = 0;
    std::uint32_t id = 0;
    std::uintptr_t identity = 0;
    bool spatial = false, loop = false, immediate = false;
    ResampleQuality quality = ResampleQuality::CubicHermite;
    SpatialMode mode = SpatialMode::LegacySymmetric;
};
struct Voice {
    SoundBufferPtr owner;
    Vec3 pos{};
    double cursor = 0;
    std::uint64_t sequence = 0;
    std::uint32_t id = 0;
    std::uintptr_t identity = 0;
    float volume = 1, pitch = 1, envelope = 0, target = 1;
    float fadeSeconds = 0.005f;
    float left = 0, right = 0;
    bool spatial = false, loop = false, active = false;
};
struct VoiceUpdate {
    std::uint32_t id = 0;
    Vec3 pos{};
    float volume = 1, pitch = 1;
};
struct UpdateBank {
    std::array<VoiceUpdate, kOwners> values{};
    std::array<std::uint16_t, kOwners> dirty{};
    std::size_t count = 0;
};
struct SoundKey {
    const std::int16_t* data;
    std::size_t count;
    std::uint32_t rate;
    bool operator==(const SoundKey& b) const noexcept {
        return data == b.data && count == b.count && rate == b.rate;
    }
};
struct SoundKeyHash {
    std::size_t operator()(const SoundKey& k) const noexcept {
        auto h = std::hash<const void*>{}(k.data);
        h ^= std::hash<std::size_t>{}(k.count) + (h << 6) + (h >> 2);
        return h ^ (std::hash<std::uint32_t>{}(k.rate) + (h << 6) + (h >> 2));
    }
};
SoundKey keyOf(const SoundBufferView& v) noexcept { return {v.samples, v.sampleCount, v.sampleRate}; }
}

SoundBufferPtr SoundBuffer::create(const std::int16_t* data, std::size_t count, std::uint32_t rate) {
    if (!data || !count || !rate || rate > kMaxSourceSampleRate ||
        count > static_cast<std::size_t>(PTRDIFF_MAX - 16)) return {};
    try {
        auto b = std::make_shared<SoundBuffer>();
        b->samples.assign(data, data + count);
        b->sampleRate = rate;
        return b;
    } catch (const std::bad_alloc&) {
        return {};
    }
}
float softLimitSample(float x) noexcept {
    if (!std::isfinite(x)) return 0;
    const float a = std::fabs(x);
    if (a <= 0.8f) return x;
    return std::copysign(0.8f + 0.2f * std::tanh((a - 0.8f) * 5.0f), x);
}
void computeSpatialGains(const ListenerState& l, const Vec3& p, float volume, bool spatial,
                         float& left, float& right, SpatialMode mode) noexcept {
    left = right = 0;
    const float v = bounded(volume, 0, 4);
    if (!spatial) { left = right = v * kLegacy2DGainScale; return; }
    if (!finite(p) || !finite(l.position) || !std::isfinite(l.cosYaw) || !std::isfinite(l.sinYaw)) return;
    const double dx = double(p.x) - l.position.x, dy = double(p.y) - l.position.y, dz = double(p.z) - l.position.z;
    const double x = dx * l.cosYaw + dz * l.sinYaw;
    const double z = dz * l.cosYaw - dx * l.sinYaw;
    const double distance = std::sqrt(x*x + dy*dy + z*z) - kMinRadius;
    double attenuation = distance > 0 ? kAttenuationRef / (kAttenuationRef + distance) : 1;
    if (distance > kFadeStartDistance)
        attenuation *= std::clamp(1.0 - (distance - kFadeStartDistance) / kFadeRange, 0.0, 1.0);
    if (mode == SpatialMode::TrueForwardBack && z < 0) {
        const double xz = std::hypot(x, z);
        if (xz > 1e-4) attenuation *= 1.0 - 0.22 * (-z / xz);
    }
    const double pan = std::atan2(std::fabs(x), std::fabs(z)) / (kPi * 0.5);
    const float nearGain = static_cast<float>(0.7 + 0.3 * pan);
    const float farGain = static_cast<float>(0.7 - 0.6 * pan);
    const float gain = static_cast<float>(v * kLegacy3DGainScale * attenuation);
    left = gain * (x > 0 ? farGain : nearGain);
    right = gain * (x > 0 ? nearGain : farGain);
}

struct Engine::Impl {
    // Producers share this mutex. The render thread only attempts it and skips
    // command delivery for a block if a producer is busy.
    std::mutex commandMutex;
    std::array<std::array<Command, kCommands>, 2> commands{};
    std::size_t writeBank = 0, commandCount = 0;
    // Latest-value mailboxes are independent of the bounded command queue.
    std::array<UpdateBank, 2> updates{};
    bool listenerPending = false;
    Vec3 pendingListenerPos{};
    float pendingListenerYaw = 0;
    int emergencyStop = 0; // Protected by commandMutex.
    unsigned emergencyClear = 0;
    // Low two bits encode live / fade requested / immediate requested.
    std::array<std::atomic<std::uint64_t>, kOwners> handles;
    Impl() { for (auto& h : handles) std::atomic_init(&h, std::uint64_t(0)); }
    // One render producer, serialized game-thread consumers. Each accepted
    // owning command reserves one retirement token until collected.
    std::array<SoundBufferPtr, kRingSize> retired{};
    std::atomic<std::size_t> readIndex{0}, writeIndex{0}, outstanding{0};
    std::mutex collectMutex;
    std::mutex assetMutex;
    std::unordered_map<SoundKey, SoundBufferPtr, SoundKeyHash> assets;
    std::atomic<bool> initialized{false}, running{false};
    std::atomic<float> master{1};
    std::atomic<std::uint32_t> nextId{1}, rate{kDefaultOutputSampleRate}, recoveries{0};
    std::atomic<std::size_t> active{0}, stolen{0};
    std::atomic<std::uint64_t> frames{0}, dropped{0};
    std::atomic<std::uint64_t> errorInfo{0}, errorCount{0};
    void recordError(BackendStage stage, std::int32_t code = 0) noexcept {
        const auto packed = (std::uint64_t(static_cast<std::uint32_t>(code)) << 8) |
                            static_cast<std::uint8_t>(stage);
        errorInfo.store(packed, std::memory_order_release);
        errorCount.fetch_add(1, std::memory_order_relaxed);
    }
    AudioConfig config{};
    ListenerState listener{};
    std::vector<Voice> voices;
    std::vector<float> sincTable;
    std::array<Voice, 4> ambient2{};
    std::array<Voice, 2> ambient3{};
    std::uint64_t sequence = 0;
    SoundBufferPtr resolve(const SoundBufferView& v) {
        if (!v.valid()) return {};
        {
            std::lock_guard<std::mutex> lock(assetMutex);
            const auto it = assets.find(keyOf(v));
            if (it != assets.end()) return it->second;
        }
        return SoundBuffer::create(v.samples, v.sampleCount, v.sampleRate);
    }

    std::uint64_t handleState(std::uint32_t id) const noexcept {
        return id ? handles[id % kOwners].load(std::memory_order_acquire) : 0;
    }
    bool publishUpdate(std::uint32_t id, const Vec3& pos, float volume, float pitch) {
        std::lock_guard<std::mutex> lock(commandMutex);
        if (!initialized.load(std::memory_order_acquire) ||
            handleState(id) != ((std::uint64_t(id) << 2) | 1u)) return false;
        auto& bank = updates[writeBank];
        const auto slot = id % kOwners;
        auto& value = bank.values[slot];
        if (!value.id) bank.dirty[bank.count++] = static_cast<std::uint16_t>(slot);
        value = VoiceUpdate{id, pos, volume, pitch};
        return true;
    }
    void publishListener(const Vec3& pos, float yaw) {
        if (!finite(pos) || !std::isfinite(yaw)) return;
        std::lock_guard<std::mutex> lock(commandMutex);
        if (!initialized.load(std::memory_order_acquire)) return;
        pendingListenerPos = pos; pendingListenerYaw = yaw; listenerPending = true;
    }
    void releaseHandle(std::uint32_t id) noexcept {
        if (!id) return;
        auto& slot = handles[id % kOwners];
        auto state = slot.load(std::memory_order_acquire);
        while ((state >> 2) == id &&
               !slot.compare_exchange_weak(state, 0, std::memory_order_acq_rel)) {}
    }
    bool requestStop(std::uint32_t id, bool immediate) noexcept {
        if (!id) return false;
        auto& slot = handles[id % kOwners];
        auto state = slot.load(std::memory_order_acquire);
        while ((state >> 2) == id) {
            const auto desired = (std::uint64_t(id) << 2) | (immediate ? 3u : 2u);
            if ((state & 3u) >= (desired & 3u) ||
                slot.compare_exchange_weak(state, desired, std::memory_order_acq_rel)) return true;
        }
        return false;
    }
    bool submit(Command c, std::uint32_t* assigned = nullptr) {
        // Also service reclamation for legacy callers that have no explicit
        // collection loop. This runs on the submitting control thread.
        if (outstanding.load(std::memory_order_acquire) >= 64 &&
            readIndex.load(std::memory_order_acquire) != writeIndex.load(std::memory_order_acquire)) collect();
        std::lock_guard<std::mutex> lock(commandMutex);
        if (!initialized.load(std::memory_order_acquire)) return false;
        if (commandCount == kCommands || (c.owner && outstanding.load(std::memory_order_acquire) >= kOwners)) {
            if (c.type == Type::StopAll) { emergencyStop = std::max(emergencyStop, c.immediate ? 2 : 1); return true; }
            if (c.type == Type::Clear2 || c.type == Type::Clear3) {
                emergencyClear |= c.type == Type::Clear2 ? 1u : 2u;
                return true;
            }
            dropped.fetch_add(1, std::memory_order_relaxed);
            return false;
        }
        if (c.type == Type::Play) {
            bool found = false;
            for (std::size_t i = 0; i < kOwners; ++i) {
                auto id = nextId.fetch_add(1, std::memory_order_relaxed);
                if (!id) continue;
                std::uint64_t empty = 0;
                if (handles[id % kOwners].compare_exchange_strong(empty, (std::uint64_t(id) << 2) | 1u,
                        std::memory_order_acq_rel)) {
                    c.id = id; if (assigned) *assigned = id; found = true; break;
                }
            }
            if (!found) { dropped.fetch_add(1, std::memory_order_relaxed); return false; }
        }
        if (c.owner) outstanding.fetch_add(1, std::memory_order_relaxed);
        commands[writeBank][commandCount++] = std::move(c);
        return true;
    }
    void retire(SoundBufferPtr& p) noexcept {
        if (!p) return;
        const auto w = writeIndex.load(std::memory_order_relaxed);
        // The acquire also observes the consumer clearing a reused slot.
        if ((w + 1) % kRingSize == readIndex.load(std::memory_order_acquire)) std::terminate();
        retired[w] = std::move(p);
        writeIndex.store((w + 1) % kRingSize, std::memory_order_release);
    }
    void reset(Voice& v) noexcept { releaseHandle(v.id); retire(v.owner); v = Voice{}; }
    std::size_t collect() {
        std::size_t count = 0;
        while (count < kOwners) {
            std::array<SoundBufferPtr, 64> batch{};
            std::size_t n = 0;
            {
                std::lock_guard<std::mutex> lock(collectMutex);
                auto r = readIndex.load(std::memory_order_relaxed);
                const auto w = writeIndex.load(std::memory_order_acquire);
                while (r != w && n < batch.size() && count + n < kOwners) {
                    batch[n++] = std::move(retired[r]);
                    r = (r + 1) % kRingSize;
                }
                readIndex.store(r, std::memory_order_release);
                if (n) outstanding.fetch_sub(n, std::memory_order_release);
            }
            // A caller-supplied deleter may re-enter the engine.
            // Drop the last references only after releasing collectMutex.
            for (std::size_t i = 0; i < n; ++i) batch[i].reset();
            count += n;
            if (!n) break;
        }
        return count;
    }
    void beginVoice(Voice& v, Command& c, bool loop, bool spatial) noexcept {
        v.owner = std::move(c.owner);
        v.pos = c.pos; v.id = c.id; v.volume = c.volume; v.pitch = c.pitch;
        v.loop = loop; v.spatial = spatial; v.active = true;
        v.identity = c.identity;
        v.sequence = ++sequence; v.target = 1;
    }
    template<std::size_t N>
    void setAmbient(std::array<Voice, N>& slots, Command& c, bool spatial) noexcept {
        for (auto& v : slots) {
            if (v.active && c.owner && v.identity == c.identity &&
                v.owner->samples.size() == c.owner->samples.size() && v.owner->sampleRate == c.owner->sampleRate) {
                v.pos = c.pos; v.volume = c.volume; v.target = 1;
                for (auto& other : slots) if (&other != &v && other.active) other.target = 0;
                retire(c.owner);
                return;
            }
        }
        std::size_t chosen = N;
        for (std::size_t i = 0; i < N; ++i) {
            if (!slots[i].active) { chosen = i; break; }
        }
        if (chosen == N) {
            chosen = 0;
            for (std::size_t i = 1; i < N; ++i)
                if (slots[i].envelope < slots[chosen].envelope) chosen = i;
        }
        for (auto& v : slots) if (v.active) v.target = 0;
        reset(slots[chosen]);
        if (c.owner) {
            beginVoice(slots[chosen], c, true, spatial);
            slots[chosen].fadeSeconds = 1.49f;
        }
    }
    void apply(Command& c) noexcept {
        switch (c.type) {
        case Type::Play: {
            if (handleState(c.id) != ((std::uint64_t(c.id) << 2) | 1u)) { releaseHandle(c.id); break; }
            const std::size_t n = config.maxVoices;
            std::size_t i = 0;
            while (i < n && voices[i].active) ++i;
            if (i == n) {
                i = 0;
                for (std::size_t j = 1; j < n; ++j) {
                    const auto& a = voices[j]; const auto& b = voices[i];
                    if ((a.target == 0 && b.target != 0) ||
                        (a.target == b.target && !a.loop && b.loop) ||
                        (a.target == b.target && a.loop == b.loop && a.sequence < b.sequence)) i = j;
                }
                std::size_t tail = n;
                while (tail < voices.size() && voices[tail].active) ++tail;
                if (tail == voices.size()) {
                    tail = n;
                    for (std::size_t j = n + 1; j < voices.size(); ++j)
                        if (voices[j].envelope < voices[tail].envelope) tail = j;
                    reset(voices[tail]);
                }
                voices[tail] = std::move(voices[i]);
                voices[tail].target = 0;
                voices[i] = Voice{};
                stolen.fetch_add(1, std::memory_order_relaxed);
            }
            beginVoice(voices[i], c, c.loop, c.spatial);
            break;
        }
        case Type::StopAll:
            for (auto& v : voices) if (v.active) { if (c.immediate) reset(v); else v.target = 0; }
            for (auto& v : ambient2) if (v.active) { if (c.immediate) reset(v); else v.target = 0; }
            for (auto& v : ambient3) if (v.active) { if (c.immediate) reset(v); else v.target = 0; }
            break;
        case Type::Listener:
            if (finite(c.pos) && std::isfinite(c.yaw)) {
                listener.position = c.pos; listener.yawRadians = c.yaw;
                listener.cosYaw = std::cos(c.yaw); listener.sinYaw = std::sin(c.yaw);
            }
            break;
        case Type::Quality: config.resampleQuality = c.quality; break;
        case Type::Spatial: config.spatialMode = c.mode; break;
        case Type::Ambient2: setAmbient(ambient2, c, false); break;
        case Type::Ambient3: setAmbient(ambient3, c, true); break;
        case Type::Clear2: for (auto& v : ambient2) if (v.active) v.target = 0; break;
        case Type::Clear3: for (auto& v : ambient3) if (v.active) v.target = 0; break;
        }
    }
    void drain() noexcept {
        std::size_t bank, count;
        int stop;
        unsigned clear;
        bool hasListener;
        Vec3 listenerPos{};
        float listenerYaw = 0;
        {
            std::unique_lock<std::mutex> lock(commandMutex, std::try_to_lock);
            if (!lock.owns_lock()) return;
            stop = emergencyStop; emergencyStop = 0;
            clear = emergencyClear; emergencyClear = 0;
            hasListener = listenerPending;
            if (hasListener) {
                listenerPos = pendingListenerPos; listenerYaw = pendingListenerYaw;
                listenerPending = false;
            }
            if (!commandCount && !stop && !clear && !hasListener && !updates[writeBank].count) return;
            bank = writeBank; count = commandCount;
            writeBank = 1 - writeBank; commandCount = 0;
        }
        for (std::size_t i = 0; i < count; ++i) {
            auto& c = commands[bank][i];
            apply(c); retire(c.owner);
            c = Command{};
        }
        if (stop) {
            Command c; c.type = Type::StopAll; c.immediate = stop == 2;
            apply(c);
        }
        if (clear & 1u) { Command c; c.type = Type::Clear2; apply(c); }
        if (clear & 2u) { Command c; c.type = Type::Clear3; apply(c); }
        if (hasListener) {
            Command c; c.type = Type::Listener; c.pos = listenerPos; c.yaw = listenerYaw; apply(c);
        }
        // Apply after queued plays/stops so a just-created voice can be updated.
        // Each live voice needs only one indexed lookup for the latest value.
        auto& pending = updates[bank];
        if (pending.count) {
            for (auto& v : voices) if (v.active && v.id && v.target != 0) {
                const auto& u = pending.values[v.id % kOwners];
                if (u.id == v.id && handleState(v.id) == ((std::uint64_t(v.id) << 2) | 1u)) {
                    v.pos = u.pos; v.volume = u.volume; v.pitch = u.pitch;
                }
            }
            for (std::size_t i = 0; i < pending.count; ++i) pending.values[pending.dirty[i]].id = 0;
            pending.count = 0;
        }
    }
    void mixVoice(Voice& v, float* out, std::size_t count, double hz) noexcept {
        if (!v.active) return;
        if (v.id) {
            const auto status = handleState(v.id) & 3u;
            if (status == 3u || !status) { reset(v); return; }
            if (status == 2u) v.target = 0;
        }
        const auto& b = *v.owner;
        float l, r;
        computeSpatialGains(listener, v.pos, v.volume, v.spatial, l, r, config.spatialMode);
        const double step = double(b.sampleRate) * v.pitch / hz;
        const double length = static_cast<double>(b.samples.size());
        const float* sincBand = nullptr;
        if (config.resampleQuality == ResampleQuality::Bandlimited) {
            const int band = std::clamp(int(std::ceil(std::log2(std::max(1.0, step)) * 4)), 0, kSincBands - 1);
            sincBand = sincTable.data() + std::size_t(band) * (kSincPhases + 1) * kSincTaps;
        }
        const float ramp = static_cast<float>(std::min(1.0, 1.0 / (hz * 0.005)));
        const float fade = static_cast<float>(std::min(1.0, 1.0 / (hz * v.fadeSeconds)));
        for (std::size_t i = 0; i < count; ++i) {
            if (v.cursor >= length) {
                if (!v.loop) { reset(v); break; }
                v.cursor = std::fmod(v.cursor, length);
            }
            if (v.envelope < v.target) v.envelope = std::min(v.target, v.envelope + fade);
            else if (v.envelope > v.target) v.envelope = std::max(v.target, v.envelope - fade);
            if (v.target == 0 && v.envelope <= 0) { reset(v); break; }
            // Smooth changes in position and level as well as start/stop.
            v.left += (l - v.left) * ramp; v.right += (r - v.right) * ramp;
            float end = 1;
            if (!v.loop) end = static_cast<float>(std::min(1.0, (length - v.cursor) / (step * hz * 0.005)));
            const float raw = sincBand ? sampleSinc(b, v.cursor, v.loop, sincBand)
                                       : sample(b, v.cursor, v.loop, config.resampleQuality);
            const float s = raw * v.envelope * end;
            out[2*i] += s * v.left; out[2*i+1] += s * v.right;
            v.cursor += step;
            if (v.loop && v.cursor >= length) v.cursor = std::fmod(v.cursor, length);
        }
    }
    void mix(float* out, std::size_t count) noexcept {
        std::fill_n(out, count * 2, 0.0f);
        if (!initialized.load(std::memory_order_acquire)) return;
        drain();
        const double hz = rate.load(std::memory_order_relaxed);
        for (auto& v : voices) mixVoice(v, out, count, hz);
        for (auto& v : ambient2) mixVoice(v, out, count, hz);
        for (auto& v : ambient3) mixVoice(v, out, count, hz);
        const float m = master.load(std::memory_order_relaxed);
        for (std::size_t i = 0; i < count * 2; ++i)
            out[i] = config.softLimiter ? softLimitSample(out[i] * m) : bounded(out[i] * m, -1, 1);
        std::size_t n = 0;
        for (const auto& v : voices) n += v.active;
        active.store(n, std::memory_order_relaxed);
        frames.fetch_add(count, std::memory_order_relaxed);
    }
    VoiceHandle play(const SoundBufferPtr& b, Vec3 pos, float volume, float pitch, bool spatial, bool loop) {
        if (!b || !b->valid() || !finite(pos) || !std::isfinite(volume) ||
            !std::isfinite(pitch) || pitch < 0.01f || pitch > 16 || (volume <= 0 && !loop)) return {};
        Command c; c.type = Type::Play; c.owner = b; c.pos = pos;
        c.volume = bounded(volume, 0, 4); c.pitch = pitch; c.spatial = spatial; c.loop = loop;
        std::uint32_t id = 0;
        return submit(std::move(c), &id) ? VoiceHandle{id} : VoiceHandle{};
    }
    void ambient(Type type, const SoundBufferPtr& b, Vec3 pos, float volume, const void* identity) {
        if (b && (!b->valid() || !finite(pos))) return;
        Command c; c.type = type; c.owner = b; c.pos = pos; c.volume = bounded(volume, 0, 4);
        c.identity = reinterpret_cast<std::uintptr_t>(identity);
        submit(std::move(c));
    }
#if defined(_WIN32) && !defined(AUDIO_EXTERNAL_BACKEND)
    std::thread backend;
    HANDLE stopEvent = nullptr;
    std::mutex startMutex;
    std::condition_variable startCv;
    bool startDone = false, startOk = false;
    void signalStart(bool ok);
    bool startBackend();
    void stopBackend();
    void backendMain();
#endif
};

Engine::Engine() : impl_(std::make_unique<Impl>()) {}
Engine::~Engine() { shutdown(); }
bool Engine::initialize(const AudioConfig& config) {
    shutdown();
    impl_->errorInfo.store(0); impl_->errorCount.store(0);
    if (config.outputSampleRate < 8000 || config.outputSampleRate > 192000 ||
        config.maxVoices < 1 || config.maxVoices > 256) {
        impl_->recordError(BackendStage::Configuration); return false;
    }
#if !defined(_WIN32) || defined(AUDIO_EXTERNAL_BACKEND)
    if (config.useOsBackend) { impl_->recordError(BackendStage::Unavailable); return false; }
#endif
    impl_->config = config;
    try {
        impl_->voices.assign(config.maxVoices + kTails, Voice{});
        buildSincTable(impl_->sincTable);
    } catch (const std::bad_alloc&) {
        impl_->recordError(BackendStage::Resource); return false;
    }
    impl_->listener = {};
    impl_->sequence = 0;
    impl_->rate.store(config.outputSampleRate);
    impl_->master.store(bounded(config.masterVolume, 0, 4));
    impl_->active.store(0); impl_->stolen.store(0); impl_->frames.store(0);
    impl_->dropped.store(0); impl_->recoveries.store(0);
    impl_->initialized.store(true, std::memory_order_release);
#if defined(_WIN32) && !defined(AUDIO_EXTERNAL_BACKEND)
    if (config.useOsBackend && !impl_->startBackend()) { shutdown(); return false; }
#endif
    return true;
}
void Engine::shutdown() {
    impl_->initialized.store(false, std::memory_order_release);
#if defined(_WIN32) && !defined(AUDIO_EXTERNAL_BACKEND)
    impl_->stopBackend();
#endif
    // Lifecycle is serialized by the caller. No render callback may be active.
    for (auto& bank : impl_->commands)
        for (auto& c : bank) { impl_->releaseHandle(c.id); impl_->retire(c.owner); c = Command{}; }
    impl_->commandCount = 0; impl_->writeBank = 0; impl_->emergencyStop = 0; impl_->emergencyClear = 0;
    impl_->listenerPending = false;
    for (auto& bank : impl_->updates) {
        for (std::size_t i = 0; i < bank.count; ++i) bank.values[bank.dirty[i]].id = 0;
        bank.count = 0;
    }
    for (auto& v : impl_->voices) impl_->reset(v);
    for (auto& v : impl_->ambient2) impl_->reset(v);
    for (auto& v : impl_->ambient3) impl_->reset(v);
    impl_->voices.clear();
    impl_->collect();
    clearSounds();
    impl_->active.store(0);
}
bool Engine::isInitialized() const noexcept { return impl_->initialized.load(std::memory_order_acquire); }
void Engine::stopAll(bool immediate) {
    Command c; c.type = Type::StopAll; c.immediate = immediate; impl_->submit(std::move(c));
}
void Engine::setMasterVolume(float v) { impl_->master.store(bounded(v, 0, 4)); }
float Engine::getMasterVolume() const noexcept { return impl_->master.load(); }
void Engine::setResampleQuality(ResampleQuality q) {
    Command c; c.type = Type::Quality; c.quality = q; impl_->submit(std::move(c));
}
void Engine::setSpatialMode(SpatialMode m) {
    Command c; c.type = Type::Spatial; c.mode = m; impl_->submit(std::move(c));
}
std::size_t Engine::collectGarbage() { return impl_->collect(); }
void Engine::setListener(float x, float y, float z, float yaw) {
    impl_->publishListener({x,y,z}, yaw);
}
VoiceHandle Engine::play2D(const SoundBufferView& b, float v, float p, bool loop) {
    return play2D(impl_->resolve(b), v, p, loop);
}
VoiceHandle Engine::play3D(const SoundBufferView& b, const Vec3& pos, float v, float p, bool loop) {
    return play3D(impl_->resolve(b), pos, v, p, loop);
}
VoiceHandle Engine::play2D(const SoundBufferPtr& b, float v, float p, bool loop) {
    return impl_->play(b, {}, v, p, false, loop);
}
VoiceHandle Engine::play3D(const SoundBufferPtr& b, const Vec3& pos, float v, float p, bool loop) {
    return impl_->play(b, pos, v, p, true, loop);
}
void Engine::stopVoice(VoiceHandle h, bool immediate) {
    impl_->requestStop(h.id, immediate);
}
bool Engine::tryStopVoice(VoiceHandle h, bool immediate) noexcept {
    return impl_->requestStop(h.id, immediate);
}
bool Engine::updateVoice(VoiceHandle h, const Vec3& pos, float volume, float pitch) {
    if (!h || !finite(pos) || !std::isfinite(volume) || !std::isfinite(pitch) || pitch < 0.01f || pitch > 16) return false;
    return impl_->publishUpdate(h.id, pos, bounded(volume, 0, 4), pitch);
}
bool Engine::registerSound(const SoundBufferView& v) {
    if (!v.valid()) return false;
    auto b = SoundBuffer::create(v.samples, v.sampleCount, v.sampleRate);
    if (!b) return false;
    std::lock_guard<std::mutex> lock(impl_->assetMutex);
    try {
        impl_->assets[keyOf(v)] = std::move(b);
        return true;
    } catch (const std::bad_alloc&) {
        return false;
    }
}
void Engine::unregisterSound(const SoundBufferView& v) {
    std::lock_guard<std::mutex> lock(impl_->assetMutex);
    impl_->assets.erase(keyOf(v));
}
void Engine::clearSounds() {
    std::lock_guard<std::mutex> lock(impl_->assetMutex);
    impl_->assets.clear();
}
void Engine::setAmbient2D(const SoundBufferView& b, float v) {
    if (!b.valid()) { clearAmbient2D(); return; }
    auto owner = impl_->resolve(b);
    impl_->ambient(Type::Ambient2, owner, {}, v, owner.get());
}
void Engine::setAmbient2D(const SoundBufferPtr& b, float v) {
    if (!b) { clearAmbient2D(); return; }
    impl_->ambient(Type::Ambient2, b, {}, v, b.get());
}
void Engine::clearAmbient2D() {
    Command c; c.type = Type::Clear2; impl_->submit(std::move(c));
}
void Engine::setAmbient3D(const SoundBufferView& b, const Vec3& pos, float v) {
    if (!b.valid()) { clearAmbient3D(); return; }
    auto owner = impl_->resolve(b);
    impl_->ambient(Type::Ambient3, owner, pos, v, owner.get());
}
void Engine::setAmbient3D(const SoundBufferPtr& b, const Vec3& pos, float v) {
    if (!b) { clearAmbient3D(); return; }
    impl_->ambient(Type::Ambient3, b, pos, v, b.get());
}
void Engine::clearAmbient3D() {
    Command c; c.type = Type::Clear3; impl_->submit(std::move(c));
}
void Engine::renderFramesFloat(float* out, std::size_t count) {
    if (!out || !count || count > SIZE_MAX / 2) return;
    impl_->mix(out, count);
}
void Engine::renderFramesInt16(std::int16_t* out, std::size_t count) {
    if (!out || !count || count > SIZE_MAX / 2) return;
    std::array<float, 1024> scratch{};
    while (count) {
        const auto n = std::min(count, scratch.size() / 2);
        impl_->mix(scratch.data(), n);
        for (std::size_t i = 0; i < n * 2; ++i) out[i] = toInt16(scratch[i]);
        out += n * 2; count -= n;
    }
}
EngineStats Engine::getStats() const noexcept {
    EngineStats s;
    s.activeVoices = impl_->active.load(); s.stolenVoices = impl_->stolen.load();
    const auto r = impl_->readIndex.load(), w = impl_->writeIndex.load();
    s.pendingReclaims = (w + kRingSize - r) % kRingSize;
    s.renderedFrames = impl_->frames.load(); s.outputSampleRate = impl_->rate.load();
    s.deviceRecoveries = impl_->recoveries.load(); s.initialized = isInitialized();
    s.backendRunning = impl_->running.load(); s.droppedCommands = impl_->dropped.load();
    return s;
}
BackendError Engine::getBackendError() const noexcept {
    const auto info = impl_->errorInfo.load(std::memory_order_acquire);
    BackendError e;
    e.stage = static_cast<BackendStage>(info & 0xffu);
    const auto bits = static_cast<std::uint32_t>(info >> 8);
    std::memcpy(&e.nativeCode, &bits, sizeof(bits));
    e.occurrences = impl_->errorCount.load(std::memory_order_relaxed);
    return e;
}
Engine& Engine::instance() { static Engine engine; return engine; }

#if defined(_WIN32) && !defined(AUDIO_EXTERNAL_BACKEND)
namespace {
template<class T> struct ComRef {
    T* p = nullptr;
    ~ComRef() { if (p) p->Release(); }
    ComRef() = default;
    ComRef(const ComRef&) = delete;
    ComRef& operator=(const ComRef&) = delete;
};
struct Stream {
    ComRef<IMMDeviceEnumerator> enumerator;
    ComRef<IMMDevice> device;
    ComRef<IAudioClient> client;
    ComRef<IAudioRenderClient> render;
    WAVEFORMATEX* format = nullptr;
    HANDLE event = nullptr;
    UINT32 capacity = 0;
    bool started = false;
    ~Stream() {
        if (started) client.p->Stop();
        if (format) CoTaskMemFree(format);
        if (event) CloseHandle(event);
    }
};
struct OutputFormat {
    bool floating = false;
    unsigned bits = 0, valid = 0, channels = 0, left = 0, right = 1;
};
struct AudioScheduling {
    HMODULE module = nullptr;
    HANDLE task = nullptr;
    using Revert = BOOL (WINAPI*)(HANDLE);
    Revert revert = nullptr;
    AudioScheduling() {
        module = LoadLibraryExW(L"avrt.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
        if (!module) return;
        using Set = HANDLE (WINAPI*)(LPCWSTR, LPDWORD);
        const auto set = reinterpret_cast<Set>(GetProcAddress(module, "AvSetMmThreadCharacteristicsW"));
        revert = reinterpret_cast<Revert>(GetProcAddress(module, "AvRevertMmThreadCharacteristics"));
        if (set && revert) { DWORD index = 0; task = set(L"Pro Audio", &index); }
    }
    ~AudioScheduling() {
        if (task && revert) revert(task);
        if (module) FreeLibrary(module);
    }
};
bool parseFormat(const WAVEFORMATEX* f, OutputFormat& o) {
    if (!f || !f->nChannels || f->nSamplesPerSec < 8000 || f->nSamplesPerSec > 384000) return false;
    unsigned tag = f->wFormatTag, mask = 0;
    o.bits = f->wBitsPerSample; o.valid = o.bits; o.channels = f->nChannels;
    if (tag == WAVE_FORMAT_EXTENSIBLE) {
        if (f->cbSize < sizeof(WAVEFORMATEXTENSIBLE) - sizeof(WAVEFORMATEX)) return false;
        const auto* ext = reinterpret_cast<const WAVEFORMATEXTENSIBLE*>(f);
        const GUID& g = ext->SubFormat;
        const GUID pcm = {1, 0, 0x0010, {0x80,0x00,0x00,0xaa,0x00,0x38,0x9b,0x71}};
        const GUID ieee = {3, 0, 0x0010, {0x80,0x00,0x00,0xaa,0x00,0x38,0x9b,0x71}};
        if (IsEqualGUID(g, pcm)) tag = WAVE_FORMAT_PCM;
        else if (IsEqualGUID(g, ieee)) tag = WAVE_FORMAT_IEEE_FLOAT;
        else return false;
        if (ext->Samples.wValidBitsPerSample) o.valid = ext->Samples.wValidBitsPerSample;
        mask = ext->dwChannelMask;
    }
    o.floating = tag == WAVE_FORMAT_IEEE_FLOAT;
    if (o.floating) {
        if (o.bits != 32 || o.valid != 32) return false;
    } else if (tag != WAVE_FORMAT_PCM || (o.bits != 16 && o.bits != 24 && o.bits != 32) ||
               o.valid < 2 || o.valid > o.bits) return false;
    if (f->nBlockAlign != o.channels * (o.bits / 8)) return false;
    if (o.channels > 1 && mask) {
        bool foundL = false, foundR = false;
        unsigned index = 0;
        for (unsigned bit = 0; bit < 32; ++bit) if (mask & (1u << bit)) {
            if (bit == 0) { o.left = index; foundL = true; }
            if (bit == 1) { o.right = index; foundR = true; }
            ++index;
        }
        if (!foundL || !foundR || index != o.channels) return false;
    }
    return true;
}
void writeSample(BYTE* dst, float x, const OutputFormat& f) noexcept {
    x = bounded(x, -1, 1);
    if (f.floating) { std::memcpy(dst, &x, sizeof(x)); return; }
    const std::int64_t scale = std::int64_t(1) << (f.valid - 1);
    auto q = static_cast<std::int64_t>(std::llround(double(x) * double(scale)));
    q = std::clamp(q, -scale, scale - 1);
    q *= std::int64_t(1) << (f.bits - f.valid);
    const auto u = static_cast<std::uint32_t>(q);
    for (unsigned b = 0; b < f.bits / 8; ++b) dst[b] = static_cast<BYTE>(u >> (8*b));
}
void writeStereo(BYTE* dst, const float* src, UINT32 n, const OutputFormat& f) noexcept {
    const unsigned bytes = f.bits / 8, stride = bytes * f.channels;
    std::memset(dst, 0, std::size_t(n) * stride);
    for (UINT32 i = 0; i < n; ++i, dst += stride) {
        const float l = src[2*std::size_t(i)], r = src[2*std::size_t(i)+1];
        if (f.channels == 1) writeSample(dst, (l+r)*0.5f, f);
        else {
            writeSample(dst + f.left*bytes, l, f);
            writeSample(dst + f.right*bytes, r, f);
        }
    }
}
bool streamFailure(BackendError& e, BackendStage stage, HRESULT hr) {
    e.stage = stage; e.nativeCode = static_cast<std::int32_t>(hr); return false;
}
bool openStream(Stream& s, OutputFormat& f, BackendError& e) {
    HRESULT hr = CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL,
            __uuidof(IMMDeviceEnumerator), reinterpret_cast<void**>(&s.enumerator.p));
    if (FAILED(hr)) return streamFailure(e, BackendStage::Enumerator, hr);
    hr = s.enumerator.p->GetDefaultAudioEndpoint(eRender, eConsole, &s.device.p);
    if (FAILED(hr)) return streamFailure(e, BackendStage::Device, hr);
    hr = s.device.p->Activate(__uuidof(IAudioClient), CLSCTX_ALL, nullptr,
            reinterpret_cast<void**>(&s.client.p));
    if (FAILED(hr)) return streamFailure(e, BackendStage::Activate, hr);
    hr = s.client.p->GetMixFormat(&s.format);
    if (FAILED(hr)) return streamFailure(e, BackendStage::MixFormat, hr);
    if (!parseFormat(s.format, f)) return streamFailure(e, BackendStage::UnsupportedFormat, AUDCLNT_E_UNSUPPORTED_FORMAT);
    s.event = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    if (!s.event) return streamFailure(e, BackendStage::Event, HRESULT_FROM_WIN32(GetLastError()));
    hr = s.client.p->Initialize(AUDCLNT_SHAREMODE_SHARED, AUDCLNT_STREAMFLAGS_EVENTCALLBACK, 0, 0, s.format, nullptr);
    if (FAILED(hr)) return streamFailure(e, BackendStage::Initialize, hr);
    hr = s.client.p->SetEventHandle(s.event);
    if (FAILED(hr)) return streamFailure(e, BackendStage::SetEvent, hr);
    hr = s.client.p->GetBufferSize(&s.capacity);
    if (FAILED(hr) || !s.capacity) return streamFailure(e, BackendStage::BufferSize, FAILED(hr) ? hr : E_FAIL);
    hr = s.client.p->GetService(__uuidof(IAudioRenderClient), reinterpret_cast<void**>(&s.render.p));
    if (FAILED(hr)) return streamFailure(e, BackendStage::RenderService, hr);
    return true;
}
}
void Engine::Impl::signalStart(bool ok) {
    {
        std::lock_guard<std::mutex> lock(startMutex);
        if (startDone) return;
        startDone = true; startOk = ok;
    }
    startCv.notify_all();
}
bool Engine::Impl::startBackend() {
    stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!stopEvent) { recordError(BackendStage::Event, HRESULT_FROM_WIN32(GetLastError())); return false; }
    startDone = false; startOk = false;
    try {
        backend = std::thread([this] {
            try { backendMain(); }
            catch (const std::bad_alloc&) {
                recordError(BackendStage::Resource); running.store(false); initialized.store(false); signalStart(false);
            }
            catch (...) {
                recordError(BackendStage::Thread, -1); running.store(false); initialized.store(false); signalStart(false);
            }
        });
    } catch (...) { recordError(BackendStage::Thread, -1); CloseHandle(stopEvent); stopEvent = nullptr; return false; }
    std::unique_lock<std::mutex> lock(startMutex);
    startCv.wait(lock, [this] { return startDone; });
    const bool ok = startOk;
    lock.unlock();
    if (!ok) stopBackend();
    return ok;
}
void Engine::Impl::stopBackend() {
    if (stopEvent) SetEvent(stopEvent);
    if (backend.joinable()) backend.join();
    if (stopEvent) { CloseHandle(stopEvent); stopEvent = nullptr; }
    running.store(false);
}
void Engine::Impl::backendMain() {
    const HRESULT hr = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    if (FAILED(hr)) { recordError(BackendStage::ComInit, hr); signalStart(false); return; }
    // Ensure COM is uninitialized even if allocation fails during startup.
    struct ComScope { ~ComScope() { CoUninitialize(); } } scope;
    AudioScheduling scheduling;
    bool startedOnce = false;
    while (WaitForSingleObject(stopEvent, 0) == WAIT_TIMEOUT) {
        {
            Stream s;
            OutputFormat format;
            BackendError failure;
            if (openStream(s, format, failure)) {
                std::vector<float> scratch(std::size_t(s.capacity) * 2);
                BYTE* initial = nullptr;
                HRESULT result = s.render.p->GetBuffer(s.capacity, &initial);
                if (SUCCEEDED(result)) result = s.render.p->ReleaseBuffer(s.capacity, AUDCLNT_BUFFERFLAGS_SILENT);
                if (FAILED(result)) recordError(BackendStage::Prime, result);
                else if (FAILED(result = s.client.p->Start())) recordError(BackendStage::Start, result);
                else {
                    s.started = true;
                    rate.store(s.format->nSamplesPerSec);
                    running.store(true);
                    if (!startedOnce) { startedOnce = true; signalStart(true); }
                    else recoveries.fetch_add(1);
                    HANDLE events[2] = {stopEvent, s.event};
                    while (true) {
                        const DWORD wait = WaitForMultipleObjects(2, events, FALSE, 200);
                        if (wait == WAIT_OBJECT_0) break;
                        if (wait != WAIT_OBJECT_0 + 1 && wait != WAIT_TIMEOUT) {
                            recordError(BackendStage::Wait, wait == WAIT_FAILED ? HRESULT_FROM_WIN32(GetLastError()) : E_FAIL); break;
                        }
                        UINT32 padding = 0;
                        result = s.client.p->GetCurrentPadding(&padding);
                        if (FAILED(result) || padding > s.capacity) {
                            recordError(BackendStage::Padding, FAILED(result) ? result : E_FAIL); break;
                        }
                        const UINT32 n = s.capacity - padding;
                        if (!n) continue;
                        BYTE* dst = nullptr;
                        result = s.render.p->GetBuffer(n, &dst);
                        if (FAILED(result)) { recordError(BackendStage::GetBuffer, result); break; }
                        mix(scratch.data(), n);
                        writeStereo(dst, scratch.data(), n, format);
                        result = s.render.p->ReleaseBuffer(n, 0);
                        if (FAILED(result)) { recordError(BackendStage::ReleaseBuffer, result); break; }
                    }
                }
            } else recordError(failure.stage, failure.nativeCode);
            running.store(false);
        }
        if (!startedOnce) { signalStart(false); return; }
        if (WaitForSingleObject(stopEvent, 250) != WAIT_TIMEOUT) break;
    }
    if (!startedOnce) signalStart(false);
}
#endif
} // namespace audio

