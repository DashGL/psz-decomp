// FUN_02046bec - readable. matched: src/arm9/FUN_02046bec.c
/* Clear the pause flag bit on an AnimTrack. */
#include <psz_combat.h>

void AnimTrack_ClearPauseFlag(AnimTrack *track)
{
    track->flags &= ~ANIM_TRACK_FLAG_PAUSED;
}
