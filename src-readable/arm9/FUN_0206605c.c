// FUN_0206605c - readable. matched: src/arm9/FUN_0206605c.c
/* Release a shared spin-lock word using IRQ-disabled synchronization. */
#include <psz_nitro_arm_v2.h>

s32 OS_UnlockByWord(u32 lock_id, OSLockWord *lockp, OSLockCallback ctrl_fn)
{
    return OSi_DoUnlockByWord(lock_id, lockp, ctrl_fn, 0);
}
