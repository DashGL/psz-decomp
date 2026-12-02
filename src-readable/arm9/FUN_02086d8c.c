// FUN_02086d8c - readable. matched: src/arm9/FUN_02086d8c.c
/* Roll a percentage chance [0..100], returning 1 on success and 0 on failure. */
#include <psz_gameplay_v4.h>

u32 FieldRng_RollPercentChance(s32 chance_pct)
{
    if (chance_pct >= FIELD_RNG_PERCENT_MAX)
        return 1;
    if (chance_pct <= 0)
        return 0;
    if (Gp4_RngNextMod(FIELD_RNG_PERCENT_MAX) < GP4_AS_U32(chance_pct))
        return 1;
    return 0;
}
