// FUN_020403d0 - readable. matched: src/arm9/FUN_020403d0.c
/* Store the primary spawn position, yaw, active flag, and owner flag if not yet set. */
#include <psz_stage_v2.h>

void StageSpawnTrack_SetPrimary(StageSpawnTrack *track, const VecFx32 *pos, u32 yaw, u32 owner_flag)
{
    if (!track->primary.active) {
        track->primary.pos = *pos;
        track->primary.yaw = yaw;
        track->primary.active = 1;
        track->owner_flag = owner_flag;
    }
}
