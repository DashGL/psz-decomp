// FUN_02065fd8 - readable. matched: src/arm9/FUN_02065fd8.c
/* Acquire a shared spin-lock word using IRQ-disabled polling. */
#include <psz_nitro_arm_v2.h>

s32 OS_LockByWord(u32 lock_id, OSLockWord *lockp, OSLockCallback ctrl_fn)
{
    return OSi_DoLockByWord(lock_id, lockp, ctrl_fn, 0);
}
