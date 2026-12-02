// FUN_02046bc8 - readable. matched: src/arm9/FUN_02046bc8.c
/* Return the fixed-point duration of the AnimTrack's bound clip, or 0 if unbound. */
#include <psz_combat.h>

fx32 AnimTrack_GetClipDurationFx(AnimTrack *track)
{
    if (track->clip)
        return AnimClip_GetDurationFx(track->clip);
    return 0;
}
