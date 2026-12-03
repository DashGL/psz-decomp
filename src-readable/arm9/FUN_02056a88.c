// FUN_02056a88 - readable. matched: src/arm9/FUN_02056a88.c
/* Initialize the CARD common work state, ROM worker entry, and pullout PXI callback once. */
#include "psz_nitro_arm_v4.h"

void CARD_Init(void)
{
    CardCommonWork *work = &g_CardCommon;
    if (work->flag)
        return;
    work->flag = CARD_STAT_INIT;
    work->cmd_result = 0;
    work->cmd_arg = 0;
    work->cmd_len = 0;
    work->lock_owner = -1;
    work->callback = 0;
    work->callback_arg = 0;
    g_CardRomWork.status = 0;
    CARDi_InitCommon();
    g_CardRomWork.worker_entry = CARDi_GetTaskThreadEntryAddr();
    CARDi_InitPulledOutCallback();
}
