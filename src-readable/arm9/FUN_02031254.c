// FUN_02031254 - readable. matched: src/arm9/FUN_02031254.c
/* Read fallback spawn position and yaw from the zone's spawn track, or zero outputs. */
#include <psz_stage_v2.h>

void StageZoneCtrl_GetFallbackSpawn(StageZoneCtrlV2 *zone, VecFx32 *out_pos, u16 *out_yaw)
{
    StageSpawnTrack *track = zone->spawn_track;
    if (track)
        StageSpawnTrack_GetFallback(track, out_pos, out_yaw);
    else {
        out_pos->z = 0;
        out_pos->y = 0;
        out_pos->x = 0;
        *out_yaw = 0;
    }
}
