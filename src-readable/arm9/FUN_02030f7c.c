// FUN_02030f7c - readable. matched: src/arm9/FUN_02030f7c.c
/* Release the zone's spawn track, run zone teardown, and free any extra heap buffer. */
#include <psz_stage_v2.h>

void StageZoneCtrl_Cleanup(StageZoneCtrlV2 *zone)
{
    if (zone->spawn_track)
        StageSpawnTrack_Release(zone->spawn_track);
    StageZoneCtrl_Teardown(zone);
    if (zone->extra_buf) {
        psz_free_raw(zone->extra_buf);
        zone->extra_buf = 0;
    }
}
