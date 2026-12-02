// FUN_020b748c - readable. matched: src/arm9/FUN_020b748c.c
/* Return the party tier descriptor for tier_idx (0..6), or the fallback descriptor. */
#include <psz_engine_v2.h>

void *PartyRec_GetTierDesc(s32 tier_idx)
{
    if (tier_idx >= 0 && tier_idx < PARTY_TIER_COUNT)
        return &g_PartyTierTable[tier_idx];
    return g_PartyTierFallback;
}
