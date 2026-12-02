// FUN_020b80c0 - readable. matched: src/arm9/FUN_020b80c0.c
/* Clear a slot in the global 4-slot stage hook table. */
#include <psz_engine_v2.h>

void StageHookTable_Unregister(s32 slot_idx)
{
    if (slot_idx >= 0 && slot_idx < STAGE_HOOK_SLOT_COUNT)
        g_StageHookSlots[slot_idx] = 0;
}
