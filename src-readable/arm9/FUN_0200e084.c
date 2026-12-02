// FUN_0200e084 - readable. matched: src/arm9/FUN_0200e084.c
/* Lock the requested hardware sound channels for a stream object and record its channel mapping. */
#include <psz_sdk_arm.h>

s32 NNS_SndStrmAllocChannel(NnsSndStrm *strm, s32 num_channels, const u8 *ch_list)
{
    u32 ch_mask = 0;
    s32 ch_idx;

    for (ch_idx = 0; ch_idx < num_channels; ch_idx++) {
        strm->channels[ch_idx] = ch_list[ch_idx];
        ch_mask |= SDK_ARM_BIT_MASK_S(ch_list[ch_idx]);
    }
    if (!NNS_SndLockChannel(ch_mask))
        return 0;
    strm->num_channels = num_channels;
    strm->ch_bit_mask = ch_mask;
    return 1;
}
