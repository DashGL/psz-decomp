// FUN_0200e51c - readable. matched: src/arm9/FUN_0200e51c.c
/* Stop a started hardware sound stream timer and wait for ARM7 command completion. */
#include <psz_sdk_arm_v2.h>

void NNSi_SndStrmStopHardware(NnsV2SndStrm *strm)
{
    u32 cmd_tag;

    if (!strm->start_flag)
        return;
    SND_StopTimer(strm->ch_bit_mask, 0, 1 << strm->alarm_no, 0);
    cmd_tag = SND_GetCurrentCommandTag();
    SND_FlushCommand(1);
    SND_WaitForCommandProc(cmd_tag);
}
