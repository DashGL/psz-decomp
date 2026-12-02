// FUN_02074d08 - readable. matched: src/arm9/FUN_02074d08.c
/* Count how many of the four global ZoneCard table entries are currently occupied. */
#include <psz_action_ui.h>

int ZoneCard_CountOccupiedSlots(void)
{
    int occupied = 0;
    ZoneCardEntry *card = ZoneCard_GetGlobalTable();

    if (card) {
        int slot_idx;

        for (slot_idx = 0; slot_idx < NET_PARTY_MAX_SLOTS; slot_idx++, card++)
            if (!ZoneCard_IsEmpty(card))
                occupied++;
    }
    return occupied;
}
