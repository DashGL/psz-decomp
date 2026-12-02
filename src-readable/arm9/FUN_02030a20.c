// FUN_02030a20 - readable. matched: src/arm9/FUN_02030a20.c
/* Clear the stage sub-manager active flag and destroy both owned area flag tables. */
#include <psz_stage_col.h>

StageSubMgr *StageSubMgr_Dtor(StageSubMgr *sub_mgr)
{
    AreaFlagBuffer *table_slot;

    g_StageSubMgrState.active_flag = 0;
    table_slot = sub_mgr->tables[1];
    if (table_slot) {
        AreaFlagTable_Destroy(table_slot);
        sub_mgr->tables[1] = 0;
    }
    table_slot = sub_mgr->tables[0];
    if (table_slot) {
        AreaFlagTable_Destroy(table_slot);
        sub_mgr->tables[0] = 0;
    }
    return sub_mgr;
}
