// FUN_020963d8 - readable. matched: src/arm9/FUN_020963d8.c
/* Check whether any of the 10 global field-chat pending slots is nonzero. */
#include <psz_world_fx.h>

s32 FieldChat_HasAnyPendingSlot(void)
{
    s32 *slots = g_FieldChatSlotTable;

    if (!slots[8] && !slots[7] && !slots[6] && !slots[5] && !slots[9]
        && !slots[3] && !slots[2] && !slots[4] && !slots[0] && !slots[1])
        return 0;
    return 1;
}
