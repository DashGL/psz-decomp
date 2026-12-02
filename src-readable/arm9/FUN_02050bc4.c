// FUN_02050bc4 - readable. matched: src/arm9/FUN_02050bc4.c
/* Decrement a stage model slot's reference count and reset the slot when the last reference drops. */
#include <psz_gameplay_v3.h>

int StageModelSlot_Release(StageModelSlot *slot)
{
    if (slot->anim_handle) {
        slot->ref_count--;
        if (slot->ref_count == 0)
            Gp3_StageModelSlotReset(slot);
        return 1;
    }
    return 0;
}
