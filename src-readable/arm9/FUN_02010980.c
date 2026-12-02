// FUN_02010980 - readable. matched: src/arm9/FUN_02010980.c
/* Reference-counted channel allocation for an archive stream player. */
#include <psz_sdk_arm.h>

s32 NNSi_SndArcStrmAllocChannel(NnsSndArcStrmPlayer *strm_player, s32 num_channels, const u8 *ch_list)
{
    if (!strm_player->alloc_ch_ref) {
        if (!NNS_SndStrmAllocChannel(&strm_player->strm, num_channels, ch_list))
            return 0;
    }
    strm_player->alloc_ch_ref += 1;
    return 1;
}
