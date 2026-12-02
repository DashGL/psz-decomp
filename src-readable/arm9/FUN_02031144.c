// FUN_02031144 - readable. matched: src/arm9/FUN_02031144.c
/* Store the zone's spawn marker position and yaw and mark the marker valid. */
#include <psz_stage_v2.h>

void StageSpawnMarker_Set(StageZoneCtrlV2 *zone, const VecFx32 *pos, u32 yaw)
{
    zone->spawn_pos = *pos;
    zone->spawn_yaw = yaw;
    zone->spawn_valid = 1;
}
