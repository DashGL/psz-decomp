// FUN_0200d524 - readable. matched: src/arm9/FUN_0200d524.c
/* Stop active sound capture and all unlocked hardware channels, then wait for ARM7 completion. */
#include <psz_sdk_arm.h>

void NNS_SndStopSoundAll(void)
{
    u32 cmd_tag;

    NNS_SndCaptureStop();
    SND_StopUnlockedChannel(0, 0, 0, 0);
    cmd_tag = SND_GetCurrentCommandTag();
    SND_FlushCommand(1);
    SND_WaitForCommandProc(cmd_tag);
}
