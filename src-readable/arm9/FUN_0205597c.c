// FUN_0205597c - readable. matched: src/arm9/FUN_0205597c.c
/* Release the recursive CARD bus resource lock and wake waiting threads when refcount hits zero. */
#include "psz_nitro_arm_v5.h"

void CARDi_UnlockResource(s32 owner_id, s32 target)
{
    CardCommonState *card_work = N5_CARD_COMMON_PTR;
    OSIntrMode prev_irq = OS_DisableInterrupts();
    if (card_work->lock_owner != owner_id || card_work->lock_ref == 0)
        OS_Terminate();
    else {
        if (card_work->lock_target != target)
            OS_Terminate();
        if (--card_work->lock_ref == 0) {
            card_work->lock_owner = CARD_LOCK_OWNER_NONE;
            card_work->lock_target = 0;
            OS_WakeupThread(N5_PTR(card_work->lock_queue));
        }
    }
    *card_work->cmd_result_ptr = 0;
    OS_RestoreInterrupts(prev_irq);
}
