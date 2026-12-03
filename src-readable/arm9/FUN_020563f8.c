// FUN_020563f8 - readable. matched: src/arm9/FUN_020563f8.c
/* Wait synchronously until the pending asynchronous Game Card ROM read completes. */
#include "psz_nitro_arm_v3.h"

s32 CARD_WaitRomAsync(void)
{
    return CARDi_WaitAsync();
}
