// FUN_02078188 - readable. matched: src/arm9/FUN_02078188.c
/* Return 1 if slot_id is a valid player/item slot index (0..3). */
#include <psz_quest_data.h>

int ItemSlot_IsValid(int slot_id)
{
    if (slot_id >= ITEM_SLOT_MIN && slot_id <= ITEM_SLOT_MAX)
        return 1;
    return 0;
}
