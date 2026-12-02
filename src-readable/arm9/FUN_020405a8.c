// FUN_020405a8 - readable. matched: src/arm9/FUN_020405a8.c
/* Store the fallback spawn position and yaw and mark the fallback node active. */
#include <psz_stage_v2.h>

void StageSpawnTrack_SetFallback(StageSpawnTrack *track, const VecFx32 *pos, u32 yaw)
{
    track->fallback.pos = *pos;
    track->fallback.yaw = yaw;
    track->fallback.active = 1;
}
