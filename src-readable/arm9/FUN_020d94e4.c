// FUN_020d94e4 - readable. matched: src/arm9/FUN_020d94e4.c
/* Generate an 8-byte printable ASCII master-server challenge with GameSpy parity bits. */
#include "psz_upper_v8.h"

void Sb_GenerateChallenge(SbServerList *slist)
{
    s32 idx;
    s32 parity;
    slist->challenge[0] = Upper8_Rand() % SB_CHALLENGE_CHAR_MOD + SB_CHALLENGE_CHAR_BASE;
    parity = 0;
    for (idx = 1; idx < SB_CHALLENGE_LEN; idx++) {
        parity = (((slist->challenge[0] & 1) ^ (parity ^ ((idx ^ slist->challenge[idx - 1]) & 1))) ^ UPPER8_BOOL_SELECT(slist->challenge[0] < SB_CHALLENGE_PIVOT)) ^ UPPER8_BOOL_SELECT(slist->challenge[idx - 1] < slist->challenge[0]);
        slist->challenge[idx] = Upper8_Rand() % SB_CHALLENGE_CHAR_MOD + SB_CHALLENGE_CHAR_BASE;
        if ((parity && (slist->challenge[idx] & 1) == 0) || (parity == 0 && (slist->challenge[idx] & 1) == 1))
            slist->challenge[idx]++;
    }
}
