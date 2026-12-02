// FUN_020320c8 - readable. matched: src/arm9/FUN_020320c8.c
/* Resolve the current area data pointer from either the tower floor table or active area info. */
#include <psz_stage_v5.h>

void *StageMapMgr_GetAreaEntryV5(StageMapMgrV5 *mgr, s32 query_mode)
{
    StageAreaMgrV5 *area_mgr = g_StageAreaMgrV5;
    vu32 snap[5];
    u32 first_word = area_mgr->snap_words[0];
    u32 second_word = area_mgr->snap_words[1];

    snap[1] = second_word;
    snap[0] = first_word;
    snap[2] = area_mgr->snap_words[2];
    snap[3] = area_mgr->snap_words[3];
    snap[4] = area_mgr->snap_words[4];

    if (first_word == STAGE_MAP_MODE_TOWER) {
        s32 floor_id = area_mgr->area_id[1];
        StageTowerTableV5 *tower_tbl;
        if (floor_id <= 0)
            return 0;
        tower_tbl = mgr->tower_tbl;
        if (tower_tbl) {
            u32 entry_idx = STAGE_V5_DIV_QUOT(floor_id - 1, tower_tbl->divisor);
            return tower_tbl->entries + STAGE_MAP_ENTRY_STRIDE * entry_idx;
        }
        return 0;
    } else {
        StageAreaInfoV5 *area_info = StageMapMgr_GetCurrentAreaV5(mgr);
        if (area_info) {
            if (query_mode == 0)
                return area_info->area_data;
            if (query_mode == 1)
                return area_info->area_data;
        }
        return 0;
    }
}
