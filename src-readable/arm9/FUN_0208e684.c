// FUN_0208e684 - readable. matched: src/arm9/FUN_0208e684.c
/* Accumulate an amount into a party slot's score total and increment its event count. */
#include <psz_net.h>

void PartyScore_Add(PartyScoreTracker *tracker, s32 slot_idx, u32 amount)
{
    if (slot_idx >= 0 && slot_idx <= NET_PARTY_MAX_SLOTS - 1) {
        tracker->totals[slot_idx] += amount;
        tracker->counts[slot_idx]++;
    }
}
