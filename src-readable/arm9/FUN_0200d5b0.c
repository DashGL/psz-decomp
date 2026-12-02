// FUN_0200d5b0 - readable. matched: src/arm9/FUN_0200d5b0.c
/* Release previously locked sound channels back to the hardware sound driver. */
#include <psz_sdk_arm.h>

void NNS_SndUnlockChannel(u32 ch_bit_flag)
{
    if (!ch_bit_flag)
        return;
    SND_UnlockChannel(ch_bit_flag, 0);
    g_NnsSndResMgr.channel_mask &= ~ch_bit_flag;
}
