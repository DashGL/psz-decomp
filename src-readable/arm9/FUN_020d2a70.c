// FUN_020d2a70 - readable. matched: src/arm9/FUN_020d2a70.c
/* Compare two 32-byte GT2 challenge keys, skipping the two masked header byte positions. */
#include "psz_upper_v3.h"

s32 Gti2_CompareChallengeKey(const u8 *lhs, const u8 *rhs)
{
    s32 idx;
    for (idx = 0; idx < GTI2_CHALLENGE_KEY_LEN; idx++)
        if (idx != GTI2_CHALLENGE_SKIP_IDX_A && idx != GTI2_CHALLENGE_SKIP_IDX_B && lhs[idx] != rhs[idx])
            return 0;
    return 1;
}
