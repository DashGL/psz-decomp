// FUN_020848b4 - readable. matched: src/arm9/FUN_020848b4.c
/* Unregister a RelResourceSlot, free its backing buffer, and clear both pointers. */
#include <psz_item.h>

void RelResource_Release(RelResourceSlot *slot)
{
    Rel_UnregisterSlot(slot);
    if (slot->raw_buf) {
        psz_delete_array(slot->raw_buf);
        slot->raw_buf = 0;
    }
    slot->table = 0;
}
