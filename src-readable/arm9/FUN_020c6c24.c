// FUN_020c6c24 - readable. matched: src/arm9/FUN_020c6c24.c
/* Return the initialized GameSpy availability profile for the first active slot. */
#include "psz_upper_v2.h"

GsAvailProfileSlot *GsAvail_GetActiveProfile(GsAvailProfileSlot *slots)
{
    s32 slot_idx = GsAvail_FindActiveSlot(slots);
    if (slot_idx >= 0 && slot_idx < GS_AVAIL_SLOT_COUNT)
        return GsCommon_CheckInitialized(&slots[slot_idx]);
    return 0;
}
