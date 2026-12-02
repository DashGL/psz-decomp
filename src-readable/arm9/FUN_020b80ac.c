// FUN_020b80ac - readable. matched: src/arm9/FUN_020b80ac.c
/* Store a stage hook pointer/value into the global 4-slot stage hook table. */
#include <psz_engine_v2.h>

void StageHookTable_Register(s32 slot_idx, u32 hook_val)
{
    if (slot_idx >= 0 && slot_idx < STAGE_HOOK_SLOT_COUNT)
        g_StageHookSlots[slot_idx] = hook_val;
}
