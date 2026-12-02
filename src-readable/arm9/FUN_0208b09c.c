// FUN_0208b09c - readable. matched: src/arm9/FUN_0208b09c.c
/* Scan the two descriptor slot bytes at +0x02..+0x03 and return the first non-zero slot index. */
#include <psz_net.h>

s32 ItemDesc_FindActiveSlot(void *unused_win, const ItemDescHeader *desc)
{
    s32 slot_idx;

    for (slot_idx = 0; slot_idx < 2; slot_idx++) {
        if (desc->slot_vals[slot_idx])
            return slot_idx;
    }
    return 0;
}
