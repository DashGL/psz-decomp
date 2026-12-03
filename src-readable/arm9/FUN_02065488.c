// FUN_02065488 - readable. matched: src/arm9/FUN_02065488.c
/* Complete a fast GX FIFO DMA transfer by clearing the busy flag and invoking its callback. */
#include <psz_nitro_arm_v2.h>

void MIi_DmaCallbackForSendGXCommandFast(void)
{
    MIDmaCallback cb_fn;
    void *cb_arg;

    g_MiGxDmaState.busy = 0;
    cb_fn = g_MiGxDmaState.callback;
    cb_arg = g_MiGxDmaState.callback_arg;
    if (cb_fn)
        cb_fn(cb_arg);
}
