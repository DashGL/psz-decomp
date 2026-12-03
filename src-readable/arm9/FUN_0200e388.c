// FUN_0200e388 - readable. matched: src/arm9/FUN_0200e388.c
/* Set pan on the specified NNS_SndStrm logical channel by mapping it to its hardware channel mask. */
#include "psz_arm_tail_v1.h"

u8 *NNSi_SndStrmSetChannelPan(At1NnsSndStrmObj *strm, s32 ch_idx, s32 pan)
{
    if (ch_idx > AT1_S32(strm->ch_count) - 1)
        return AT1_U8_PTR(strm);
    return SND_SetChannelPan(1 << strm->ch_no[ch_idx], pan);
}
