// FUN_02030a64 - readable. matched: src/arm9/FUN_02030a64.c
/* Reset both optional area flag tables owned by the stage sub-manager in slot order. */
#include <psz_stage_col.h>

void StageSubMgr_Reset(StageSubMgr *sub_mgr)
{
    if (sub_mgr->tables[0])
        AreaFlagTable_ResetData(sub_mgr->tables[0]);
    if (sub_mgr->tables[1])
        AreaFlagTable_ResetData(sub_mgr->tables[1]);
}
