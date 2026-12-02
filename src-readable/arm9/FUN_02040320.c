// FUN_02040320 - readable. matched: src/arm9/FUN_02040320.c
/* Return the indexed 112-byte row from the stage sub-manager table, or null if out of range. */
#include <psz_stage_v2.h>

StageSubRow112 *StageSubMgr_GetRow112(StageSubMgrV2 *mgr, s32 row_idx)
{
    StageSubTable112 *tbl = mgr->table;
    if (tbl && row_idx >= 0 && row_idx < tbl->count)
        return &tbl->rows[row_idx];
    return 0;
}
