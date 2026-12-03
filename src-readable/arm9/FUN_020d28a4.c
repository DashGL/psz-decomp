// FUN_020d28a4 - readable. matched: src/arm9/FUN_020d28a4.c
/* Verify parity check bits across all 32 bytes of a GameSpy GStats auth token. */
#include "psz_upper_v8.h"

s32 Gstats_VerifyAuthToken(const u8 *token)
{
    s32 parity = 0;
    s32 idx;
    for (idx = 1; idx < GSTATS_TOKEN_LEN; idx++) {
        s32 prev_lt_first;
        s32 first_lt_pivot;
        if (token[idx - 1] < token[0])
            prev_lt_first = 1;
        else
            prev_lt_first = 0;
        if (token[0] < GSTATS_TOKEN_PIVOT_CHAR)
            first_lt_pivot = 1;
        else
            first_lt_pivot = 0;
        parity = ((token[0] & 1) ^ (parity ^ ((idx ^ token[idx - 1]) & 1))) ^ first_lt_pivot;
        parity = parity ^ prev_lt_first;
        if ((parity && (token[idx] & 1) == 0) || (parity == 0 && (token[idx] & 1) == 1))
            return 0;
    }
    return 1;
}
