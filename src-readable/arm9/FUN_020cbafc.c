// FUN_020cbafc - readable. matched: src/arm9/FUN_020cbafc.c
/* Fill dst_buf with len random alphanumeric challenge characters and a NUL terminator. */
#include "psz_upper_v2.h"

void Gpi_GenerateChallenge(char *dst_buf, s32 len)
{
    s32 char_idx;
    for (char_idx = 0; char_idx < len; char_idx++)
        dst_buf[char_idx] = g_GpiChallengeChars[Upper2_Rand() % GP_CHALLENGE_ALPHABET_LEN];
    dst_buf[char_idx] = 0;
}
