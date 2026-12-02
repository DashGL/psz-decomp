// FUN_0208eeec - readable. matched: src/arm9/FUN_0208eeec.c
/* Clear all 17 slot pointers in a session slot table and return the table base. */
#include <psz_net.h>

u32 *SessionSlotTable_Clear(u32 *table)
{
    s32 slot_idx;

    for (slot_idx = 0; slot_idx < SESSION_SLOT_COUNT; slot_idx++)
        table[slot_idx] = 0;
    return table;
}
