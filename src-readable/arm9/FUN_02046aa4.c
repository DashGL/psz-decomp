// FUN_02046aa4 - readable. matched: src/arm9/FUN_02046aa4.c
/* Start an AnimTrack with an optional target value and mark the active flag bit. */
#include <psz_combat.h>

s32 AnimTrack_StartWithTarget(AnimTrack *track, s32 target_val)
{
    if (target_val) {
        track->start_target = target_val;
        track->curr_target = target_val;
    }
    track->flags |= ANIM_TRACK_FLAG_ACTIVE;
    return 1;
}
