// FUN_0200d568 - readable. matched: src/arm9/FUN_0200d568.c
/* Lock hardware sound channels in the NitroSystem sound resource manager if unallocated. */
#include <psz_sdk_arm_v2.h>

u32 NNS_SndLockChannel(u32 ch_bit_flag)
{
    if (!ch_bit_flag)
        return 1;
    if (ch_bit_flag & g_NnsSndResMgr.channel_mask)
        return 0;
    SND_LockChannel(ch_bit_flag, 0);
    g_NnsSndResMgr.channel_mask |= ch_bit_flag;
    return 1;
}
