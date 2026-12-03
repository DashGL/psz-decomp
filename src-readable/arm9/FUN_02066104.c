// FUN_02066104 - readable. matched: src/arm9/FUN_02066104.c
/* Try once to acquire the shared GBA cartridge bus spin-lock with FIQ+IRQ protection. */
#include <psz_nitro_arm_v2.h>

s32 OS_TryLockCartridge(u32 lock_id)
{
    return OSi_DoTryLockByWord(lock_id, OS_LOCK_WORD_PTR(HW_CTRDG_LOCK_BUF_ADDR),
                               OSi_CartridgeLockCallback, 1);
}
