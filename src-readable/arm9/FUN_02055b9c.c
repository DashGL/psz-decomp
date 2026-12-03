// FUN_02055b9c - readable. matched: src/arm9/FUN_02055b9c.c
/* Return non-zero if no asynchronous CARD operation is currently busy. */
#include "psz_nitro_arm_v4.h"

s32 CARDi_TryWaitAsync(void)
{
    return !(g_CardCommon.flag & CARD_STAT_BUSY);
}
