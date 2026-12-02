// FUN_020b9a2c - readable. matched: src/arm9/FUN_020b9a2c.c
/* Return 1 if tag_val is strictly greater than the cached tracker tag. */
#include <psz_engine_v2.h>

s32 CombatTrack_ExceedsCachedTag(CombatTrackCtx *track, s32 tag_val)
{
    if (tag_val > track->cached_tag)
        return 1;
    return 0;
}
