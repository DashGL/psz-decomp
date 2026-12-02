// FUN_02031240 - readable. matched: src/arm9/FUN_02031240.c
/* Query spawn position and heading from the stage event host's spawn manager when available. */
#include <psz_stage_col.h>

int StageEvent_QuerySpawnPose(StageEventHost *event_host, void *out_pos, u16 *out_heading, u32 spawn_idx)
{
    void *spawn_mgr = event_host->spawn_mgr;
    if (spawn_mgr)
        return StageSpawn_QueryPose(spawn_mgr, out_pos, out_heading, spawn_idx);
    return 0;
}
