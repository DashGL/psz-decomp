// FUN_02040204 - readable. matched: src/arm9/FUN_02040204.c
/* Resolve a 12-byte stage table row by context index and row index from the sub-manager tables. */
#include <psz_stage_ext.h>

StageTableRow *StageTable_GetContextRow(StageSubMgrExt *sub_mgr, u32 row_idx, u32 ctx_idx)
{
    StageTableSet *tbl_set = sub_mgr->tables;
    StageTableBucket *bucket = tbl_set->contexts[ctx_idx].bucket;
    return bucket->rows + row_idx;
}
