// FUN_02085198 - readable. matched: src/arm9/FUN_02085198.c
/* Adjust a party member's gauge value by a signed delta, clamped to [0, slot max_gauge]. */
#include <psz_gameplay_v4.h>

void PartyMgr_AdjustMemberGauge(s32 slot_idx, s32 delta)
{
    PartyMgr *mgr = g_PartyMgr;

    if (mgr && slot_idx >= 0 && slot_idx < PARTY_SLOT_COUNT) {
        PartyStatsView *stats = GP4_PARTY_STATS_VIEW(mgr, slot_idx);
        u16 *gauge_ptr = &mgr->gauges[slot_idx].value;
        s32 next_val = *gauge_ptr + delta;

        if (next_val < 0)
            next_val = 0;
        else if (next_val > stats->max_gauge)
            next_val = stats->max_gauge;
        *gauge_ptr = next_val;
    }
}
