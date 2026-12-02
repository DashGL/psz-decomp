// FUN_0208e668 - readable. matched: src/arm9/FUN_0208e668.c
/* Zero all four party score totals and hit counters and return the tracker pointer. */
#include <psz_net.h>

PartyScoreTracker *PartyScore_Clear(PartyScoreTracker *tracker)
{
    s32 slot_idx;

    for (slot_idx = 0; slot_idx < NET_PARTY_MAX_SLOTS; slot_idx++) {
        tracker->totals[slot_idx] = 0;
        tracker->counts[slot_idx] = 0;
    }
    return tracker;
}
