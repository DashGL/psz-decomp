// FUN_02046bb8 - readable. matched: src/arm9/FUN_02046bb8.c
/* Return the clip ID of the AnimTrack's bound clip, or 0 if unbound. */
#include <psz_combat.h>

u32 AnimTrack_GetClipId(AnimTrack *track)
{
    if (track->clip)
        return track->clip->clip_id;
    return 0;
}
