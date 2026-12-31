#include "Audio.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <vector>

static double renderMean(audio::Engine& engine)
{
    std::vector<float> out(1024);
    for (int i = 0; i < 230; ++i) engine.renderFramesFloat(out.data(), 512);
    double sum = 0;
    for (float v : out) sum += v;
    return sum / out.size();
}

int main()
{
    audio::AudioConfig config;
    config.useOsBackend = false;
    auto& engine = audio::Engine::instance();
    if (!engine.initialize(config)) return 1;
    std::vector<std::int16_t> pcm(4096, 12000);
    const auto view = audio::SoundBufferView::fromPcm16Bytes(pcm.data(), int(pcm.size() * 2));
    if (!view.valid() || audio::SoundBufferView::fromPcm16Bytes(pcm.data(), 3).valid()) return 2;
    if (!engine.registerSound(view)) return 3;
    engine.setAmbient2D(view, 0.5f);
    const double first = renderMean(engine);
    engine.unregisterSound(view);
    std::fill(pcm.begin(), pcm.end(), -12000);
    if (!engine.registerSound(view)) return 4;
    engine.setAmbient2D(view, 0.5f);
    const double reused = renderMean(engine);
    engine.stopAll(true);
    engine.setAmbient3D(view, {100, 0, 100}, 0.5f);
    const double spatial = renderMean(engine);
    engine.stopAll(true);
    const double stopped = renderMean(engine);
    engine.unregisterSound(view);
    const auto stats = engine.getStats();
    engine.shutdown();
    std::printf("first=%.6f reused=%.6f spatial=%.6f stopped=%.6f dropped=%llu\n",
        first, reused, spatial, stopped, static_cast<unsigned long long>(stats.droppedCommands));
    return first > 0 && reused < 0 && spatial < 0 && std::abs(stopped) < 1e-6 &&
           stats.droppedCommands == 0 ? 0 : 5;
}
