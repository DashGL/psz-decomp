// FUN_02050c54 - readable. matched: src/arm9/FUN_02050c54.c
/* Reset a stage model slot's vtable and resources, then delete the slot object. */
#include <psz_gameplay_v3.h>

StageModelSlot *StageModelSlot_Delete(StageModelSlot *slot)
{
    slot->vtable = g_StageModelSlotVtbl;
    Gp3_StageModelSlotReset(slot);
    psz_delete(slot);
    return slot;
}
