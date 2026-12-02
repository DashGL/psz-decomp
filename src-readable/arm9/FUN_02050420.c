// FUN_02050420 - readable. matched: src/arm9/FUN_02050420.c
/* Return pointer to the index-th 36-byte StageObjectRecord in bank->prm_tbl, or NULL. */
#include <psz_object.h>

StageObjectRecord *StageObjectBank_GetRecord(StageObjectBank *bank, u32 index)
{
    StageObjectParamTable *tbl = bank->prm_tbl;

    if (tbl && index < STAGE_OBJ_INDEX_NONE && index < tbl->count)
        return &tbl->records[index];
    return 0;
}
