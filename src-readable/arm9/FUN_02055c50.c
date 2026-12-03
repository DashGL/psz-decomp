// FUN_02055c50 - readable. matched: src/arm9/FUN_02055c50.c
/* Wait for any pending ROM async transfer and release CARD backup lock ownership. */
#include "psz_nitro_arm_v4.h"

void CARD_UnlockBackup(u32 lock_id)
{
    if (!CARD_TryWaitRomAsync())
        CARD_WaitRomAsync();
    CARDi_UnlockResource(lock_id, CARD_TARGET_BACKUP);
}
