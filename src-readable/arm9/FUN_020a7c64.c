// FUN_020a7c64 - readable. matched: src/arm9/FUN_020a7c64.c
/* Map a mag evolution ID in 0..32 to its display tier in 1..5. */
#include <psz_ui_v2.h>

s32 MagTier_GetFromLevel(s32 mag_id)
{
    s32 mag_tier = MAG_TIER_5;

    if (mag_id >= 0 && mag_id < MAG_TIER_1_LIMIT)
        mag_tier = MAG_TIER_1;
    else if (mag_id >= MAG_TIER_1_LIMIT && mag_id < MAG_TIER_2_LIMIT)
        mag_tier = MAG_TIER_2;
    else if (mag_id >= MAG_TIER_2_LIMIT && mag_id < MAG_TIER_3_LIMIT)
        mag_tier = MAG_TIER_3;
    else if (mag_id >= MAG_TIER_3_LIMIT && mag_id < MAG_TIER_4_LIMIT)
        mag_tier = MAG_TIER_4;
    else if (mag_id >= MAG_TIER_4_LIMIT && mag_id < MAG_TIER_5_LIMIT)
        mag_tier = MAG_TIER_5;
    return mag_tier;
}
