// FUN_020660d8 - readable. matched: src/arm9/FUN_020660d8.c
/* Release the shared GBA cartridge bus spin-lock with FIQ+IRQ protection. */
#include <psz_nitro_arm_v2.h>

s32 OS_UnlockCartridge(u32 lock_id)
{
    return OSi_DoUnlockByWord(lock_id, OS_LOCK_WORD_PTR(HW_CTRDG_LOCK_BUF_ADDR),
                              g_OSCartridgeUnlockCb, 1);
}
