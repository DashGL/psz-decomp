// FUN_020c6c04 - readable. matched: src/arm9/FUN_020c6c04.c
/* Find the index of the first active GameSpy availability slot (or 3 if none). */
#include "psz_upper_v2.h"

s32 GsAvail_FindActiveSlot(GsAvailProfileSlot *slots)
{
    s32 slot_idx;
    for (slot_idx = 0; slot_idx < GS_AVAIL_SLOT_COUNT; slot_idx++)
        if (slots[slot_idx].active)
            return slot_idx;
    return GS_AVAIL_SLOT_COUNT;
}
