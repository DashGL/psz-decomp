// FUN_020d29bc - readable. matched: src/arm9/FUN_020d29bc.c
/* Compute the 32-byte GT2 authentication response corresponding to a peer challenge buffer. */
#include "psz_upper_v9.h"

char *Gti2_GetResponse(char *response_out, const char *challenge)
{
    s32 valid;
    s32 prev_ch;
    s32 key_len = Upper9_StrLen(g_Gti2AuthKeyStr);
    s32 idx;
    s32 acc;
    valid = Gti2_CheckChallenge(challenge);
    for (idx = 0, acc = 0; idx < GTI2_CHALLENGE_LEN; idx++, acc += GTI2_RESPONSE_ACC_STEP) {
        if (!valid || idx == 0 || idx == GTI2_RESPONSE_ALT_IDX)
            response_out[idx] = UPPER9_TO_CHAR(Upper9_Rand() % GTI2_CHALLENGE_CHAR_RANGE + GTI2_CHALLENGE_CHAR_BASE);
        else {
            if (idx == 1 || idx == GTI2_RESPONSE_ALT_NEXT_IDX)
                prev_ch = challenge[idx];
            else
                prev_ch = challenge[idx - 1];
            response_out[idx] = UPPER9_TO_CHAR(
                Upper9_Abs(
                    UPPER9_TO_U8(challenge[(g_Gti2AuthKeyStr[(idx + UPPER9_TO_U8(challenge[idx])) % key_len] +
                                            idx * UPPER9_TO_U8(challenge[idx])) %
                                           GTI2_CHALLENGE_LEN]) ^
                    g_Gti2AuthKeyStr[(prev_ch * acc) % key_len]) %
                    GTI2_CHALLENGE_CHAR_RANGE +
                GTI2_CHALLENGE_CHAR_BASE);
        }
    }
    return response_out;
}
