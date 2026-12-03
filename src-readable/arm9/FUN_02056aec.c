// FUN_02056aec - readable. matched: src/arm9/FUN_02056aec.c
/* Wait synchronously until the pending asynchronous Game Card backup operation completes. */
#include "psz_nitro_arm_v3.h"

s32 CARD_WaitBackupAsync(void)
{
    return CARDi_WaitAsync();
}
