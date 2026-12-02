// FUN_0206a4d0 - readable. matched: src/arm9/FUN_0206a4d0.c
/* Return an empty zero-initialized wave range descriptor. */
#include <psz_nns_g3d.h>

SndWaveRange SND_MakeEmptyWaveRange(void)
{
    SndWaveRange empty_range;

    empty_range.start = 0;
    empty_range.end = 0;
    return empty_range;
}
