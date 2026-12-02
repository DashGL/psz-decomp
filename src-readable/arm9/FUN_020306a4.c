// FUN_020306a4 - readable. matched: src/arm9/FUN_020306a4.c
/* Look up the stage object's indexed table entry and apply it to its collider pair. */
#include <psz_stage_v2.h>

s32 StageObj_ApplyChildEntry(StageObjV2 *stage_obj)
{
    if (stage_obj->col_pair) {
        StageObjTable *entry_tbl = StageObj_GetEntryTable(stage_obj->entry_owner);
        StageObjTableEntry *entry = StageObjTable_GetEntry(entry_tbl, stage_obj->entry_index);
        return StageColPair_ApplyEntry(stage_obj->col_pair, entry);
    }
    return 0;
}
