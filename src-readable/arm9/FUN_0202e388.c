// FUN_0202e388 - readable. matched: src/arm9/FUN_0202e388.c
/* Atomically update WCM option flags under IRQ lock and return the previous option mask. */
#include "psz_nns_arm_v4.h"

u32 WCM_UpdateOption(u32 option)
{
    OSIntrMode irq_state = OS_DisableInterrupts();
    u32 clear_mask = 0;
    WcmWork4 *work = g_WcmWork4;
    u32 prev_opt = work->option;

    if (!work) {
        OS_RestoreInterrupts(irq_state);
        return 0;
    }
    if (option & WCM_OPT_CHANNEL_UPDATE) {
        clear_mask |= WCM_OPT_CHANNEL_MASK;
        if (!(option & WCM_OPT_CHANNEL_MASK))
            option |= WCM_OPT_CHANNEL_DEFAULT;
    }
    if (option & WCM_OPT_POWER_UPDATE)
        clear_mask |= WCM_OPT_POWER_MASK;
    if (option & WCM_OPT_AUTH_UPDATE)
        clear_mask |= WCM_OPT_AUTH_MASK;
    if (option & WCM_OPT_SCAN_UPDATE)
        clear_mask |= WCM_OPT_SCAN_MASK;
    if (option & WCM_OPT_ROUNDSCAN_UPDATE)
        clear_mask |= WCM_OPT_ROUNDSCAN_MASK;
    work->option = option | (prev_opt & ~clear_mask);
    OS_RestoreInterrupts(irq_state);
    return prev_opt;
}
