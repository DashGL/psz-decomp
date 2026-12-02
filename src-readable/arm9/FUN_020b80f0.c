// FUN_020b80f0 - readable. matched: src/arm9/FUN_020b80f0.c
/* Invoke the virtual callback on stage hook slot_idx if registered, returning 1 otherwise. */
#include <psz_engine_v2.h>

s32 StageHookTable_Invoke(s32 slot_idx)
{
    if (slot_idx >= 0 && slot_idx < STAGE_HOOK_SLOT_COUNT) {
        StageHookObj *hook = g_StageHookObjects[slot_idx];
        if (hook)
            return hook->vtbl->invoke(hook);
        return 1;
    }
    return 1;
}
