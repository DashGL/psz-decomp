// FUN_0206411c - readable. matched: src/arm9/FUN_0206411c.c
/* Shut down the Multiboot wireless layer, delegating to the task thread if it is active. */
#include "psz_nitro_arm_v5.h"

s32 MBi_EndWireless(void)
{
    s32 done_now = 1;
    OSIntrMode prev_irq = OS_DisableInterrupts();
    MBWirelessWork *wl_work = g_MbWirelessGlobal.work;
    if (!wl_work->is_started)
        MBi_NotifyEndComplete(0);
    else if (!wl_work->is_ending) {
        wl_work->end_flag = 0;
        g_MbWirelessGlobal.work->is_ending = done_now;
        if (MBi_IsTaskThreadActive()) {
            MBi_EndTaskThread(N5_FN_PTR(MBi_EndWirelessTaskCb));
            done_now = 0;
        } else
            done_now = MBi_EndWirelessDirect();
    }
    OS_RestoreInterrupts(prev_irq);
    return done_now;
}
