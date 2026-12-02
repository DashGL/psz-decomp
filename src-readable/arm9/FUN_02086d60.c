// FUN_02086d60 - readable. matched: src/arm9/FUN_02086d60.c
/* Roll a random integer in [*min_val, *max_val), or store *min_val when empty. */
#include <psz_save.h>

void SaveUtil_RandInRange(s32 *out_val, s32 *min_val, s32 *max_val)
{
    s32 rolled;
    u32 has_span = (*max_val > *min_val);

    if (has_span)
        rolled = *min_val + SaveUtil_RandMod(*max_val - *min_val);
    else
        rolled = PSZ_RELOAD_S32(min_val);
    *out_val = rolled;
}
