// FUN_02046b7c - readable. matched: src/arm9/FUN_02046b7c.c
/* Return 1 when the AnimTrack has an attached clip and its active flag is set. */
#include <psz_combat.h>

s32 AnimTrack_IsPlaying(AnimTrack *track)
{
    if (track->clip && (track->flags & ANIM_TRACK_FLAG_ACTIVE))
        return 1;
    return 0;
}
