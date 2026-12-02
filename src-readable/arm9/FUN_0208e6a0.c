// FUN_0208e6a0 - readable. matched: src/arm9/FUN_0208e6a0.c
/* Read the accumulated score total for a valid party slot [0..3], or 0 when out of range. */
#include <psz_net.h>

u32 PartyScore_GetValue(PartyScoreTracker *tracker, s32 slot_idx)
{
    if (slot_idx >= 0 && slot_idx <= NET_PARTY_MAX_SLOTS - 1)
        return tracker->totals[slot_idx];
    return 0;
}
