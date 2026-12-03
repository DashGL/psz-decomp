// FUN_0200f3a0 - readable. matched: src/arm9/FUN_0200f3a0.c
/* Flush all pending SND commands to ARM7 and synchronously wait for their completion tag. */
#include "psz_arm_tail_v1.h"

void NNS_SndArcClearAllCache(void)
{
    u32 tag = SND_GetCurrentCommandTag();

    SND_FlushCommand(1);
    SND_WaitForCommandProc(tag);
}
