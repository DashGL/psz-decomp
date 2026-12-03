// FUN_0200e568 - readable. matched: src/arm9/FUN_0200e568.c
/* Drain pending stream refill buffers under interrupt lock and start the hardware stream timer. */
#include <psz_sdk_arm_v2.h>

void NNSi_SndStrmStartHardware(NnsV2SndStrm *strm)
{
    if (!strm->start_flag)
        return;
    while (strm->pending_bufs) {
        OSIntrMode irq_state = OS_DisableInterrupts();
        NNSi_SndStrmCallbackStep(strm, 1);
        OS_RestoreInterrupts(irq_state);
    }
    SND_StartTimer(strm->ch_bit_mask, 0, 1 << strm->alarm_no, 0);
}
