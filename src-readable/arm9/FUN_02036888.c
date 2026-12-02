// FUN_02036888 - readable. matched: src/arm9/FUN_02036888.c
/* Bounds-checked lookup into the actor's 20-byte difficulty-tiered parameter table, returning null if out of range. */
#include <psz_stage_col.h>

StageActorParam20 *StageActor_GetDiffParam20(StageActor *actor, s32 entry_idx)
{
    s32 row_base = entry_idx * STAGE_DIFFICULTY_COUNT;
    s32 diff_idx = g_StageQuestCtx.difficulty;
    StageActorDataHolder *holder = actor->data_holder;
    s32 table_idx = row_base + diff_idx;
    if (table_idx >= 0 && table_idx < holder->param20_count)
        return &holder->param20_table[table_idx];
    return 0;
}
