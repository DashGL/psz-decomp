// FUN_020571bc - readable. matched: src/arm9/FUN_020571bc.c
/* Spin until the GBA cartridge hardware lock is owned by ARM9 or acquired with lock_id. */
#include "psz_nitro_arm_v4.h"

void CTRDGi_LockByProcessor(u32 lock_id, CtrdgLockByProc *lock_info)
{
    for (;;) {
        lock_info->saved_irq = OS_DisableInterrupts();
        lock_info->locked_flag = OS_ReadOwnerOfLockWord(HW_CTRDG_LOCK_OWNER_ADDR)
            & CTRDG_LOCK_ARM9_BIT;
        if (lock_info->locked_flag)
            return;
        if (!OS_TryLockCartridge(lock_id))
            return;
        OS_RestoreInterrupts(lock_info->saved_irq);
        SVC_WaitByLoop(1);
    }
}
