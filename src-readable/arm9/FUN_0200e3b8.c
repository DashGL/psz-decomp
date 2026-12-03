// FUN_0200e3b8 - readable. matched: src/arm9/FUN_0200e3b8.c
/* Stop an active sound stream's hardware channels and alarms, wait for command sync, and shut down. */
#include <psz_sdk_arm_v3.h>

void NNS_SndStrmStop(NnsV3SndStrm *strm)
{
    if (strm->start_flag) {
        u32 cmd_tag;
        SND_StopTimer(strm->ch_bit_mask, 0, 1 << strm->alarm_no, 0);
        OS_CancelAlarm(&strm->timer_cb);
        OS_CancelAlarmSecondary(&strm->alarm_cb);
        strm->start_flag = 0;
        cmd_tag = SND_GetCurrentCommandTag();
        SND_FlushCommand(1);
        SND_WaitForCommandProc(cmd_tag);
    }
    NNSi_SndStrmShutdown(strm);
}
