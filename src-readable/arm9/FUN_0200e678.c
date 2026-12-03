// FUN_0200e678 - readable. matched: src/arm9/FUN_0200e678.c
/* Stop active sound capture, flush and wait for ARM7 commands, drain messages, and release resources. */
#include "psz_sdk_arm_v4.h"

void NNS_SndCaptureStop(void)
{
    NnsV4SndCaptureState *cap = &g_NnsV4SndCaptureState;
    u32 cmd_tag;
    s32 alarm_no, has_alarm;

    if (!cap->is_active)
        return;
    alarm_no = cap->alarm_no;
    has_alarm = (alarm_no >= 0);
    NITRO_V4_SndStopUnlockedChan(cap->stop_channel_mask, cap->capture_mask,
                                 has_alarm ? (1u << alarm_no) : 0, 0);
    if (has_alarm) {
        cmd_tag = NITRO_V4_SndGetCurrentCmdTag();
        NITRO_V4_SndFlushCommand(1);
        NITRO_V4_SndWaitForCmdProc(cmd_tag);
        while (NITRO_V4_OsReceiveMessage(g_NnsV4SndCaptureMsgQueue, 0, 0)) {}
    }
    if (cap->capture_mask)
        NNS_V4_SndUnlockCapture(cap->capture_mask);
    if (cap->lock_channel_mask)
        NNS_V4_SndUnlockChannel(cap->lock_channel_mask);
    if (has_alarm)
        NNS_V4_SndFreeAlarm(cap->alarm_no);
    if (cap->capture_type == 1)
        NITRO_V4_SndSetOutputMode(0, 0, 0, 0);
    cap->is_active = 0;
}
