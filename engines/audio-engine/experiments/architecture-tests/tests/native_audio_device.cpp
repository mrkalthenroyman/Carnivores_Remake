#include "Audio.h"
#include <chrono>
#include <cstdio>
#include <thread>
#include <vector>

int main()
{
    auto& engine = audio::Engine::instance();
    if (!engine.initialize()) {
        const auto e = engine.getBackendError();
        std::printf("initialization failed: stage=%u code=%ld\n",
            unsigned(e.stage), static_cast<long>(e.nativeCode));
        return 1;
    }
    std::vector<std::int16_t> pcm(22050, 0);
    const auto view = audio::SoundBufferView::fromPcm16Bytes(
        pcm.data(), static_cast<int>(pcm.size() * sizeof(pcm[0])));
    if (!engine.registerSound(view)) { engine.shutdown(); return 2; }
    engine.setAmbient2D(view, 0.05f);
    std::this_thread::sleep_for(std::chrono::seconds(2));
    const auto s = engine.getStats();
    const auto e = engine.getBackendError();
    std::printf("frames=%llu backend=%d dropped=%llu stage=%u\n",
        static_cast<unsigned long long>(s.renderedFrames), int(s.backendRunning),
        static_cast<unsigned long long>(s.droppedCommands), unsigned(e.stage));
    engine.unregisterSound(view);
    engine.shutdown();
    return s.renderedFrames && s.backendRunning && !s.droppedCommands &&
        e.stage == audio::BackendStage::None ? 0 : 3;
}
