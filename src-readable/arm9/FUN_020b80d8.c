// FUN_020b80d8 - readable. matched: src/arm9/FUN_020b80d8.c
/* Zero all four slots of the global stage hook table. */
#include <psz_engine_v2.h>

void StageHookTable_ClearAll(void)
{
    s32 slot_idx;

    for (slot_idx = 0; slot_idx < STAGE_HOOK_SLOT_COUNT; slot_idx++)
        g_StageHookRawSlots[slot_idx] = 0;
}
