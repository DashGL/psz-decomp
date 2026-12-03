// FUN_02057218 - readable. matched: src/arm9/FUN_02057218.c
/* Release the GBA cartridge lock if newly acquired and restore the saved interrupt state. */
#include "psz_nitro_arm_v4.h"

void CTRDGi_UnlockByProcessor(void *lock_id, CtrdgLockByProc *lock_info)
{
    if (!lock_info->locked_flag)
        OS_UnlockCartridge(lock_id);
    OS_RestoreInterrupts(lock_info->saved_irq);
}
