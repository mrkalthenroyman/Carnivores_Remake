#define _POSIX_C_SOURCE 200809L
#include <aaudio/AAudio.h>
#include <math.h>
#include <stdatomic.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

typedef struct {
    double phase;
    double step;
    atomic_int callbacks;
    atomic_int error;
} Probe;

static aaudio_data_callback_result_t render(
    AAudioStream *stream, void *user, void *data, int32_t frames)
{
    (void)stream;
    Probe *probe = user;
    float *out = data;
    for (int32_t i = 0; i < frames; ++i) {
        float sample = 0.02f * sinf((float)probe->phase);
        out[2 * i] = sample;
        out[2 * i + 1] = sample;
        probe->phase += probe->step;
        if (probe->phase >= 6.283185307179586) probe->phase -= 6.283185307179586;
    }
    atomic_fetch_add_explicit(&probe->callbacks, 1, memory_order_relaxed);
    return AAUDIO_CALLBACK_RESULT_CONTINUE;
}

static void on_error(AAudioStream *stream, void *user, aaudio_result_t error)
{
    (void)stream;
    Probe *probe = user;
    atomic_store_explicit(&probe->error, error, memory_order_relaxed);
}

int main(int argc, char **argv)
{
    if (argc == 2 && strcmp(argv[1], "--page-size") == 0) {
        long size = sysconf(_SC_PAGESIZE);
        if (size <= 0) return 1;
        printf("%ld\n", size);
        return 0;
    }
    Probe probe = {0};
    AAudioStreamBuilder *builder = NULL;
    AAudioStream *stream = NULL;
    aaudio_result_t result = AAudio_createStreamBuilder(&builder);
    if (result != AAUDIO_OK) goto failed;
    AAudioStreamBuilder_setDirection(builder, AAUDIO_DIRECTION_OUTPUT);
    AAudioStreamBuilder_setSharingMode(builder, AAUDIO_SHARING_MODE_SHARED);
    AAudioStreamBuilder_setFormat(builder, AAUDIO_FORMAT_PCM_FLOAT);
    AAudioStreamBuilder_setChannelCount(builder, 2);
    AAudioStreamBuilder_setDataCallback(builder, render, &probe);
    AAudioStreamBuilder_setErrorCallback(builder, on_error, &probe);
    result = AAudioStreamBuilder_openStream(builder, &stream);
    AAudioStreamBuilder_delete(builder);
    builder = NULL;
    if (result != AAUDIO_OK) goto failed;
    if (AAudioStream_getChannelCount(stream) != 2 ||
        AAudioStream_getFormat(stream) != AAUDIO_FORMAT_PCM_FLOAT) {
        fprintf(stderr, "Unexpected stream format\n");
        AAudioStream_close(stream);
        return 1;
    }
    int32_t rate = AAudioStream_getSampleRate(stream);
    if (rate <= 0) { AAudioStream_close(stream); return 1; }
    probe.step = 6.283185307179586 * 440.0 / rate;
    result = AAudioStream_requestStart(stream);
    if (result != AAUDIO_OK) { AAudioStream_close(stream); goto failed; }
    const struct timespec pause = {0, 50000000};
    for (int i = 0; i < 40 && atomic_load(&probe.error) == 0; ++i)
        nanosleep(&pause, NULL);
    int callbacks = atomic_load(&probe.callbacks);
    int error = atomic_load(&probe.error);
    int xruns = AAudioStream_getXRunCount(stream);
    printf("AAudio rate=%d callbacks=%d error=%d xruns=%d\n",
           rate, callbacks, error, xruns);
    AAudioStream_requestStop(stream);
    AAudioStream_close(stream);
    return callbacks >= 5 && error == 0 ? 0 : 1;
failed:
    fprintf(stderr, "AAudio failed: %d (%s)\n", result, AAudio_convertResultToText(result));
    if (builder) AAudioStreamBuilder_delete(builder);
    return 1;
}
