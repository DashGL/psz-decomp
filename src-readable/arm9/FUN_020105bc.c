// FUN_020105bc - readable. matched: src/arm9/FUN_020105bc.c
/* Allocate a sound stream player, open its stream resource, configure channels/fader, and prepare playback. */
#include "psz_arm_tail_v1.h"

int NNSi_SndArcStrmPrepareEx(void *owner, char *res_info, u32 slot, int prio, u32 strm_no, u32 start_ms,
                             u32 cb_a, u32 cb_b, u32 cb_c, u32 cb_d)
{
    char *player = NNSi_SndArcStrmAllocPlayer(owner, slot, prio);
    int strm_fmt, num_channels;
    u32 buf_len;

    if (!player)
        return 0;
    NNSi_SndArcStrmInitInfo(player, *AT1_U32_PTR(res_info));
    if (!AT1_SND_ARC_STRM_OPEN(player, *AT1_U32_PTR(res_info))) {
        NNSi_SndArcStrmFreePlayer(player);
        return 0;
    }
    AT1_SND_ARC_STRM_WORD(player, 352) = AT1_SND_ARC_STRM_CALC_OFFSET(player, start_ms);
    if (AT1_SND_ARC_STRM_WORD(player, 352) && AT1_SND_ARC_STRM_BYTE(player, 192) == 2)
        AT1_SND_ARC_STRM_WORD(player, 272) |= 16;
    else
        AT1_SND_ARC_STRM_WORD(player, 272) &= ~16u;
    AT1_SND_ARC_STRM_WORD(player, 276) = 4;
    AT1_SND_ARC_STRM_WORD(player, 272) &= ~32u;
    AT1_SND_ARC_STRM_WORD(player, 272) &= ~2u;
    AT1_SND_ARC_STRM_WORD(player, 280) = 0;
    AT1_SND_ARC_STRM_WORD(player, 272) &= ~4u;
    AT1_SND_ARC_STRM_WORD(player, 272) &= ~8u;
    AT1_SND_ARC_STRM_WORD(player, 284) = 0;
    AT1_SND_ARC_STRM_WORD(player, 308) = cb_a;
    AT1_SND_ARC_STRM_WORD(player, 312) = cb_b;
    AT1_SND_ARC_STRM_WORD(player, 316) = cb_c;
    AT1_SND_ARC_STRM_WORD(player, 320) = cb_d;
    AT1_SND_ARC_STRM_WORD(player, 324) = strm_no;
    AT1_SND_ARC_STRM_WORD(player, 348) = 0;
    AT1_SND_ARC_STRM_WORD(player, 340) = AT1_SND_ARC_STRM_BYTE(res_info, 4);
    AT1_SND_ARC_STRM_WORD(player, 344) = 127;
    NNSi_SndArcStrmInitFade(player + 232);
    NNSi_SndArcStrmStartFade(player + 232, 32512, 1);
    switch (AT1_SND_ARC_STRM_BYTE(player, 192)) {
    case 0:
        strm_fmt = 0;
        break;
    case 1:
    case 2:
        strm_fmt = 1;
        break;
    }
    num_channels = AT1_SND_ARC_STRM_BYTE(player, 194);
    if (AT1_SND_ARC_STRM_BYTE(res_info, 7) & 1)
        num_channels = 2;
    if (num_channels > AT1_SND_ARC_STRM_BYTE(player, 292))
        num_channels = AT1_SND_ARC_STRM_BYTE(player, 292);
    AT1_SND_ARC_STRM_FLAGS(player)->mono = (num_channels == 1);
    if (!NNSi_SndArcStrmAllocChannel(player, num_channels, player + 294)) {
        AT1_SND_ARC_STRM_CLOSE(player);
        NNSi_SndArcStrmFreePlayer(player);
        return 0;
    }
    buf_len = (AT1_SND_ARC_STRM_WORD(player, 304) * AT1_U32(num_channels)) / AT1_SND_ARC_STRM_BYTE(player, 292);
    if (!NNS_SndStrmSetup(player, strm_fmt, AT1_SND_ARC_STRM_WORD(player, 300), buf_len,
                          AT1_SND_ARC_STRM_HALF(player, 198), 4, NNSi_SndArcStrmCallback, player)) {
        NNSi_SndArcStrmFreeChannel(player);
        AT1_SND_ARC_STRM_CLOSE(player);
        NNSi_SndArcStrmFreePlayer(player);
        return 0;
    }
    if (num_channels == 2) {
        NNSi_SndStrmSetChannelPan(AT1_PTR(player), 0, 0);
        NNSi_SndStrmSetChannelPan(AT1_PTR(player), 1, 127);
    }
    return 1;
}
