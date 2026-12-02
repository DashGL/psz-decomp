// FUN_0203686c - readable. matched: src/arm9/FUN_0203686c.c
/* Index into the actor's 40-byte difficulty-tiered parameter table using entry_idx * 3 + difficulty. */
#include <psz_stage_col.h>

StageActorParam40 *StageActor_GetDiffParam40(StageActor *actor, u32 entry_idx)
{
    u32 row_base = STAGE_DIFFICULTY_COUNT * entry_idx;
    s32 diff_idx = g_StageQuestCtx.difficulty;
    StageActorDataHolder *holder = actor->data_holder;
    StageActorParam40 *param_table = holder->param40_table;
    return &param_table[row_base + diff_idx];
}
