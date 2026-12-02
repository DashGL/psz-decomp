// FUN_0203058c - readable. matched: src/arm9/FUN_0203058c.c
/* Apply a stage object state transition across its banner, collider box, trigger, and solid flag. */
#include <psz_stage_v5.h>

void StageColliderHost_ApplyStateV5(StageColliderHostV5 *host, u32 state_idx)
{
    StageObjDescV5 *desc;
    StageObjStateEntryV5 *next_entry;

    if (state_idx == STAGE_V5_U8_NONE)
        return;

    desc = StageObjDesc_FindV5(host->kind);
    next_entry = StageColliderHost_GetStateEntryV5(desc, state_idx);
    if (host->banner) {
        StageObjStateEntryV5 *prev_entry = StageColliderHost_GetStateEntryV5(desc, host->state_idx);
        u32 banner_id = StageColliderHost_GetBannerIdV5(host);
        if (StageBanner_TransitionV5(host->banner, banner_id, prev_entry, next_entry)) {
            StageBanner_SetPosV5(host->banner, &host->pos);
            StageBanner_SetGroupV5(host->banner, host->group_id);
            if (STAGE_V5_EQ_FLAG(next_entry->flags, STAGE_STATE_FLAG_ZONE_GROUP)) {
                StageZoneMgrV5 *zone_mgr = g_StageZoneMgrV5;
                if (zone_mgr) {
                    StageZoneEntryV5 *active_zone = zone_mgr->zones[zone_mgr->active_zone_idx];
                    if (active_zone)
                        StageBanner_SetGroupV5(host->banner, active_zone->group_id);
                }
            }
        }
    }
    if (host->col_box)
        ColliderBox_SetFlagsV5(host->col_box, next_entry->flags);
    if (host->col_trigger)
        ColliderTrigger_SetActiveV5(host->col_trigger, (next_entry->flags & STAGE_STATE_FLAG_TRIGGER) == STAGE_STATE_FLAG_TRIGGER);
    StageColliderHost_SetSolidV5(host, (next_entry->flags & STAGE_STATE_FLAG_SOLID) == STAGE_STATE_FLAG_SOLID);
    host->state_idx = state_idx;
}
