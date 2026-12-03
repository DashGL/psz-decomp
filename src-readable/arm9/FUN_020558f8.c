// FUN_020558f8 - readable. matched: src/arm9/FUN_020558f8.c
/* Acquire the recursive CARD bus resource lock for the requested owner ID and target bus. */
#include "psz_nitro_arm_v5.h"

void CARDi_LockResource(s32 owner_id, s32 target)
{
    CardCommonState *card_work = N5_CARD_COMMON_PTR;
    OSIntrMode prev_irq = OS_DisableInterrupts();
    if (card_work->lock_owner == owner_id) {
        if (card_work->lock_target != target)
            OS_Terminate();
    } else {
        while (card_work->lock_owner != CARD_LOCK_OWNER_NONE)
            OS_SleepThread(card_work->lock_queue);
        card_work->lock_owner = owner_id;
        card_work->lock_target = target;
    }
    card_work->lock_ref++;
    *card_work->cmd_result_ptr = 0;
    OS_RestoreInterrupts(prev_irq);
}
