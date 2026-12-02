// FUN_0200d4e8 - readable. matched: src/arm9/FUN_0200d4e8.c
/* Drive one NitroSystem sound frame: drain ARM7 replies, update subsystems, and flush commands. */
#include <psz_sdk_arm.h>

void NNS_SndMain(void)
{
    while (SND_RecvCommandReply(0)) {}
    NNSi_SndPlayerMain();
    NNSi_SndCaptureMain();
    NNSi_SndArcStrmMain();
    SND_FlushCommand(0);
}
