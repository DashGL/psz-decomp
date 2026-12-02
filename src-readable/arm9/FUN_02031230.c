// FUN_02031230 - readable. matched: src/arm9/FUN_02031230.c
/* Forward fallback spawn position and yaw to the zone's spawn track if present. */
#include <psz_stage_v2.h>

void StageZoneCtrl_SetFallbackSpawn(StageZoneCtrlV2 *zone, const VecFx32 *pos, u32 yaw)
{
    StageSpawnTrack *track = zone->spawn_track;
    if (track)
        StageSpawnTrack_SetFallback(track, pos, yaw);
}
