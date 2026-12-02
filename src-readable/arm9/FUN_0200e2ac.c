// FUN_0200e2ac - readable. matched: src/arm9/FUN_0200e2ac.c
/* Stop a sound stream's hardware timer and cancel its periodic alarm callbacks if not already stopped. */
#include <psz_sdk_arm.h>

void NNS_SndStrmStop(NnsSndStrm *strm)
{
    SND_StopTimer(strm->ch_bit_mask, 0, SDK_ARM_BIT_MASK_S(strm->alarm_no), 0);
    if (strm->state.bits.start_flag)
        return;
    SND_StrmCancelAlarmA(strm->alarm_work);
    SND_StrmCancelAlarmB(strm->sub_work);
    strm->state.raw |= NNS_SND_STRM_BIT_START;
}
