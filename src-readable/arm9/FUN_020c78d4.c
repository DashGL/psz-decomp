// FUN_020c78d4 - readable. matched: src/arm9/FUN_020c78d4.c
/* Return a pseudo-random integer uniformly in [low, high), or low when range is empty. */
#include "psz_upper_v2.h"

s32 GsRng_NextRange(s32 low, s32 high)
{
    s32 span = high - low;
    s32 offset;
    if (!span)
        return low;
    offset = UPPER2_TO_S32(GsRng_Next() % UPPER2_TO_U32(span));
    return offset + low;
}
