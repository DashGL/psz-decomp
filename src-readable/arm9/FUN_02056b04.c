// FUN_02056b04 - readable. matched: src/arm9/FUN_02056b04.c
/* Handle a CARD PXI completion reply by clearing the PXI busy flag and waking the worker thread. */
#include "psz_nitro_arm_v3.h"

void CARDi_OnPxiCallback(s32 fifotag, u32 data, s32 err)
{
    if (fifotag != PXI_FIFO_TAG_CARD_TASK || !err)
        return;
    {
        char *card_bytes = CARD_WORK_BYTES();
        void *worker = CARD_THREAD_AT(card_bytes);
        CARD_STAT_FLAGS_AT(card_bytes) &= ~CARD_STAT_PXI_BUSY;
        OS_WakeupThreadDirect(worker);
    }
}
