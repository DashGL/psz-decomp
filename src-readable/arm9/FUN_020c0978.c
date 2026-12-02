// FUN_020c0978 - readable. matched: src/arm9/FUN_020c0978.c
/* Compute the signed net count of positive minus negative entries in the friend rating table. */
#include <psz_engine_v3.h>

s32 FriendRoster_SumRatingBias(void)
{
    s32 bias_total = 0;
    s8 *cursor = ENG3_ADDR_NOFOLD_S8(g_FriendRatingBegin);

    while (cursor < ENG3_ADDR_NOFOLD_S8(g_FriendRatingEnd)) {
        if (*cursor > 0)
            bias_total++;
        else if (*cursor < 0)
            bias_total--;
        cursor++;
    }
    return bias_total;
}
