// FUN_02036c88 - readable. matched: src/arm9/FUN_02036c88.c
/* Return the handle pointer from the indexed 112-byte attachment record on the stage actor. */
#include <psz_stage_col.h>

void *StageActor_GetAttachHandle(const StageActor *actor, u32 attach_idx)
{
    return actor->attach_table[attach_idx].handle;
}
