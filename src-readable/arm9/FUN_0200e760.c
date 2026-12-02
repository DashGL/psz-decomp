// FUN_0200e760 - readable. matched: src/arm9/FUN_0200e760.c
/* Stop an active sound capture session, flush the ARM7 command queue, and wait for completion. */
#include <psz_sdk_arm.h>

void NNS_SndCaptureStop(void)
{
    NnsSndCaptureState *cap_state = &g_NnsSndCaptureState;
    u32 cmd_tag;
    u32 alarm_mask;

    if (!cap_state->active)
        return;
    alarm_mask = SDK_ARM_COND_BIT(cap_state->alarm_no);
    SND_StopUnlockedChannel(cap_state->channel_mask, cap_state->capture_mask, alarm_mask, 0);
    cmd_tag = SND_GetCurrentCommandTag();
    SND_FlushCommand(1);
    SND_WaitForCommandProc(cmd_tag);
}
