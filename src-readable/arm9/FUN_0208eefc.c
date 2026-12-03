// FUN_0208eefc - readable. matched: src/arm9/FUN_0208eefc.c
/* Allocate a 12-byte record for key in an 18-slot array, returning the slot index, -10 on duplicate, or -1 if full. */
#include "psz_game_v8.h"

int KeySlotArray_Allocate(G8KeySlotRecord **slot_array, int key)
{
    int slot_idx = 0;
    do {
        if (!slot_array[slot_idx]) {
            G8KeySlotRecord *rec = psz_new(sizeof(G8KeySlotRecord));
            if (rec) {
                rec->flags = 0;
                rec->slot_index = -1;
                rec->key = -1;
            }
            slot_array[slot_idx] = rec;
            slot_array[slot_idx]->slot_index = slot_idx;
            slot_array[slot_idx]->key = key;
            break;
        }
        if (slot_array[slot_idx]->key == key)
            return G8_KEY_SLOT_DUPLICATE;
        slot_idx++;
        if (slot_idx > G8_KEY_SLOT_MAX_INDEX)
            return G8_KEY_SLOT_FULL;
    } while (1);
    return slot_idx;
}
