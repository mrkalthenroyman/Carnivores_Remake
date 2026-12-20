#include <limits.h>

static_assert(CHAR_BIT == 8, "Audio Engine requires 8-bit bytes.");

int cre_audio_engine_build_probe(void);

int cre_audio_engine_build_probe(void)
{
    bool ready = true;

    return ready ? 0 : 1;
}
