// FUN_0200dc34 - readable. matched: src/arm9/FUN_0200dc34.c
/* Start sequence playback on a sound player, apply channel mask, refresh params, and mark active. */
#include "psz_sdk_arm_v4.h"

u32 NNSi_SndPlayerStartSeq(NnsV4SndSeqPlayer *seq_player, const void *seq_base, u32 seq_offset, void *bank_ptr)
{
    NnsV4SndSeqOwner *player_cfg = seq_player->player;
    u32 chan_mask;

    NITRO_V4_SndStartSeq(seq_player->player_no, seq_base, seq_offset, bank_ptr);
    chan_mask = player_cfg->allocatable_channel;
    if (chan_mask)
        NITRO_V4_SndSetTrackAllocChan(seq_player->player_no, NNS_V4_SND_ALL_TRACKS, chan_mask);
    NNS_V4_SndPlayerUpdateChannel(seq_player);
    seq_player->command_tag = NITRO_V4_SndGetCurrentCmdTag();
    seq_player->start_flag = 1;
    seq_player->active_flag = 1;
    return 1;
}
