// FUN_02074f94 - readable. matched: src/arm9/FUN_02074f94.c
/* Scan a HandleTable and return the index of the first unoccupied slot, or -1 if full. */
#include <psz_action_ui.h>

int HandleTable_FindFreeSlot(HandleTable *table)
{
    int slot_idx = 0;

    for (; slot_idx < table->capacity; slot_idx++) {
        HandleSlot *entry = &table->slots[slot_idx];

        if (!(entry->flags & HANDLE_SLOT_OCCUPIED))
            return slot_idx;
    }
    return HANDLE_INVALID;
}
