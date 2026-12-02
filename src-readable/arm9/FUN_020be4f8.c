// FUN_020be4f8 - readable. matched: src/arm9/FUN_020be4f8.c
/* Validate a collision handle and relink its populated slot into the requested group. */
#include <psz_engine_v5.h>

void Col2D_SetSlotGroup(void *table, u32 handle, s32 group_id)
{
    Col2dSlot *slot = Col2D_ResolveHandle(table, handle);

    if (slot) {
        u32 is_empty = ENG5_IS_EMPTY_SLOT(slot->payload);

        if (!is_empty)
            Col2D_RelinkSlotGroup(table, slot, group_id);
    }
}
