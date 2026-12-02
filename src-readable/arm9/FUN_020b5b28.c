// FUN_020b5b28 - readable. matched: src/arm9/FUN_020b5b28.c
/* Return the drop tier (7..15) shifted by the global counter when drop_id is eligible. */
#include <psz_engine_v2.h>

s32 DropCounter_GetTier(s32 drop_id)
{
    s32 tier = DROP_TIER_MIN;

    if (DropCounter_IsEligible(drop_id)) {
        tier = g_DropCounter + tier;
        if (tier < DROP_TIER_MIN || tier > DROP_TIER_MAX)
            tier = DROP_TIER_MIN;
    }
    return tier;
}
