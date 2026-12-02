// FUN_02046ab8 - readable. matched: src/arm9/FUN_02046ab8.c
/* Update an AnimTrack's current target when non-zero, returning 1 on success. */
#include <psz_combat.h>

s32 AnimTrack_SetCurrentTarget(AnimTrack *track, s32 target_val)
{
    if (target_val) {
        track->curr_target = target_val;
        return 1;
    }
    return 0;
}
