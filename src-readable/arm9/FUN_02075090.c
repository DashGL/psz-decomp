// FUN_02075090 - readable. matched: src/arm9/FUN_02075090.c
/* Return 1 if every slot in the HandleTable is unoccupied, or 0 if any slot is in use. */
#include <psz_action_ui.h>

int HandleTable_IsEmpty(HandleTable *table)
{
    int slot_idx;

    for (slot_idx = 0; slot_idx < table->capacity; slot_idx++) {
        HandleSlot *entry = &table->slots[slot_idx];

        if (entry->flags & HANDLE_SLOT_OCCUPIED)
            return 0;
    }
    return 1;
}
