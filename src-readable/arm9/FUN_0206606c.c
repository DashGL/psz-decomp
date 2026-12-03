// FUN_0206606c - readable. matched: src/arm9/FUN_0206606c.c
/* Attempt once to acquire a shared spin-lock word via SWP, optionally invoking a bus callback. */
#include <psz_nitro_arm_v2.h>

s32 OSi_DoTryLockByWord(u32 lock_id, OSLockWord *lockp, OSLockCallback ctrl_fn, s32 disable_fiq)
{
    OSIntrMode prev_irq = disable_fiq ? OS_DisableInterrupts_IrqAndFiq() : OS_DisableInterrupts();
    s32 prev_lock = MI_SwapWord(lock_id, lockp);

    if (!prev_lock) {
        if (ctrl_fn)
            ctrl_fn();
        lockp->owner_id = lock_id;
    }

    if (disable_fiq)
        OS_RestoreInterrupts_IrqAndFiq(prev_irq);
    else
        OS_RestoreInterrupts(prev_irq);

    return prev_lock;
}
