// FUN_020d290c - readable. matched: src/arm9/FUN_020d290c.c
/* Generate a 32-byte printable ASCII GT2 authentication challenge with parity-encoded validity bits. */
#include "psz_upper_v9.h"

u8 *Gti2_GetChallenge(u8 *challenge_out)
{
    s32 idx;
    s32 parity;
    if (!challenge_out)
        Upper9_AssertFail(g_Gti2AuthBufExpr, g_Gti2AuthFileStr, g_Gti2AuthFuncStr, GTI2_ASSERT_CHALLENGE_LINE);
    Upper9_SRand(Gs_CurrentTime());
    challenge_out[0] = UPPER9_TO_U8(Upper9_Rand() % GTI2_CHALLENGE_CHAR_RANGE + GTI2_CHALLENGE_CHAR_BASE);
    parity = 0;
    for (idx = 1; idx < GTI2_CHALLENGE_LEN; idx++) {
        s32 prev_lt_first = UPPER9_BOOL_SELECT(challenge_out[idx - 1] < challenge_out[0]);
        s32 first_lt_pivot = UPPER9_BOOL_SELECT(challenge_out[0] < GTI2_CHALLENGE_PIVOT);
        parity = ((challenge_out[0] & 1) ^ (parity ^ ((idx ^ challenge_out[idx - 1]) & 1))) ^ first_lt_pivot;
        parity = parity ^ prev_lt_first;
        challenge_out[idx] = UPPER9_TO_U8(Upper9_Rand() % GTI2_CHALLENGE_CHAR_RANGE + GTI2_CHALLENGE_CHAR_BASE);
        if ((parity && (challenge_out[idx] & 1) == 0) || (!parity && (challenge_out[idx] & 1) == 1))
            challenge_out[idx]++;
    }
    return challenge_out;
}
