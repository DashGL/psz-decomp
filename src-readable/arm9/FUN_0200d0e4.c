// FUN_0200d0e4 - readable. matched: src/arm9/FUN_0200d0e4.c
/* Store the play timer in milliseconds from a whole-second count. */
#include "psz_arm9_final_a.h"

void FaApp_SetPlayTimeSeconds(int seconds)
{
    g_FaAppCtxWords[2] = FA_UINT(seconds) * FA_MS_PER_SECOND;
}
