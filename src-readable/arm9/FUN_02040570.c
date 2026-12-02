// FUN_02040570 - readable. matched: src/arm9/FUN_02040570.c
/* Read the fallback spawn position and yaw if valid, otherwise zero both outputs. */
#include <psz_stage_v2.h>

void StageSpawnTrack_GetFallback(StageSpawnTrack *track, VecFx32 *out_pos, u16 *out_yaw)
{
    u16 yaw_val;
    if (track->fallback.active) {
        *out_pos = track->fallback.pos;
        yaw_val = track->fallback.yaw;
    } else {
        StageSpawnNode_ZeroPos(out_pos);
        yaw_val = 0;
    }
    *out_yaw = yaw_val;
}
