// FUN_02046be0 - readable. matched: src/arm9/FUN_02046be0.c
/* Set the pause flag bit on an AnimTrack. */
#include <psz_combat.h>

void AnimTrack_EnablePauseFlag(AnimTrack *track)
{
    track->flags |= ANIM_TRACK_FLAG_PAUSED;
}
