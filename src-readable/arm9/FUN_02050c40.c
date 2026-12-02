// FUN_02050c40 - readable. matched: src/arm9/FUN_02050c40.c
/* Restore the StageModelSlot vtable, reset its handles, and return the slot pointer. */
#include <psz_gameplay_v2.h>

StageModelSlot *StageModelSlot_Dtor(StageModelSlot *slot)
{
    slot->vtable = g_StageModelSlotVtbl;
    StageModelSlot_Reset(slot);
    return slot;
}
