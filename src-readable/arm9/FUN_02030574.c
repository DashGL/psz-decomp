// FUN_02030574 - readable. matched: src/arm9/FUN_02030574.c
/* Return the indexed 8-byte stage object table entry, or the static fallback entry. */
#include <psz_stage_v2.h>

StageObjTableEntry *StageObjTable_GetEntry(StageObjTable *table, u32 index)
{
    if (index < table->count)
        return &table->entries[index];
    return g_EmptyStageObjEntry;
}
