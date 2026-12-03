// FUN_02056404 - readable. matched: src/arm9/FUN_02056404.c
/* Poll whether the pending asynchronous Game Card ROM read has finished. */
#include "psz_nitro_arm_v3.h"

s32 CARD_TryWaitRomAsync(void)
{
    return CARDi_TryWaitAsync();
}
