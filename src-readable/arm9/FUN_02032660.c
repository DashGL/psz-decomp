// FUN_02032660 - readable. matched: src/arm9/FUN_02032660.c
/* Check whether the active stage area meets clear criteria and enqueue the area-clear event. */
#include <psz_stage_v5.h>

void StageMapMgr_CheckAreaClearV5(StageAreaMgrV5 *area_mgr)
{
    StageMapDescV5 *map_desc = StageMapMgr_GetCurrentDescV5(StageMapMgr_GetInstanceV5());
    void *player;
    s32 floor_idx;
    s32 zone_idx;

    if (!map_desc
        || STAGE_V5_HAS_FLAG(g_StageNetSessionFlagsV5, STAGE_NET_FLAG_LOCKED)
        || (area_mgr->status_flags & STAGE_MAP_FLAG_CLEARED))
        return;

    player = g_StageLocalPlayerV5;
    if (player && PlayerActor_IsInActionV5(player))
        return;

    floor_idx = area_mgr->area_id[1];
    zone_idx = area_mgr->area_id[2];
    if (!g_StageNetStateFlagsV5[12]) {
        if (floor_idx < MapDesc_GetFloorCountV5(map_desc) - 1)
            return;
        if (!EnemyMgr_IsZoneClearedV5(g_StageEnemyMgrV5, zone_idx))
            return;
    } else {
        s32 zone_flag = StageAreaMgr_GetZoneFlagV5(area_mgr, zone_idx);
        s32 slot_idx = MapDesc_FindClearSlotV5(map_desc->room_table, floor_idx, zone_idx == 0, zone_flag);
        s32 cleared_state;
        if (slot_idx < 0)
            return;
        cleared_state = 0;
        if (!StageMapMgr_ReadClearStateV5(StageMapMgr_GetInstanceV5(), &cleared_state, STAGE_V5_S16(slot_idx))
            || !cleared_state)
            return;
    }

    if (StageEventQueue_PushV5(g_StageEventQueueV5, STAGE_CLEAR_EVENT_ID))
        area_mgr->status_flags |= STAGE_MAP_FLAG_CLEARED;
}
