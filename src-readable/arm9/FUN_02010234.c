// FUN_02010234 - readable. matched: src/arm9/FUN_02010234.c
/* Configure all four stream players from SDAT stream-player info and allocate stream buffers from heap. */
#include "psz_sdk_arm_v4.h"

s32 NNS_SndArcStrmSetupPlayer(void *snd_heap)
{
    s32 player_idx, ch_idx;
    u32 buf_size;
    void *buf_mem;
    u8 *info;

    for (player_idx = 0; player_idx < NNS_V4_SND_ARC_STRM_PLAYER_NUM; player_idx++) {
        info = NNS_V4_SndArcGetStrmPlayerInfo(player_idx);
        if (info) {
            g_NnsV4SndArcStrmPlayers[player_idx].num_channels = info[0];
            for (ch_idx = 0; ch_idx < info[0]; ch_idx++)
                g_NnsV4SndArcStrmPlayers[player_idx].ch_no_list[ch_idx] = info[1 + ch_idx];
            if (snd_heap) {
                buf_size = g_NnsV4SndArcStrmPlayers[player_idx].num_channels << NNS_V4_SND_ARC_STRM_BUF_SHIFT;
                buf_mem = NNS_V4_SndHeapAlloc(snd_heap, buf_size, NNS_V4_SndArcStrmFreeBufCb,
                                              &g_NnsV4SndArcStrmPlayers[player_idx], 0);
                if (!buf_mem)
                    return 0;
                NNS_V4_SndArcStrmSetupBuffer(&g_NnsV4SndArcStrmPlayers[player_idx]);
                g_NnsV4SndArcStrmPlayers[player_idx].buffer = buf_mem;
                g_NnsV4SndArcStrmPlayers[player_idx].buf_size = buf_size;
            }
        }
    }
    return 1;
}
