// FUN_020bef74 - readable. matched: src/arm9/FUN_020bef74.c
/* Deactivate and free the collision slot's payload when the slot currently holds a payload. */
#include <psz_engine_ext.h>

#ifdef __cplusplus
extern "C" {
#endif

void ColTable_ReleaseSlot(void *col_table, ColSlotCpp *slot)
{
    s32 is_empty = EXT_IS_ZERO(slot->payload);

    if (is_empty == 0) {
        ColTable_DeactivateSlot(col_table, slot);
        ColSlot_FreePayload(slot);
    }
}

#ifdef __cplusplus
}
#endif
