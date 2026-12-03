// FUN_0200da2c - readable. matched: src/arm9/FUN_0200da2c.c
/* Update all active sequence players each frame: poll completion, advance faders, apply dB volume, start timers. */
#include "psz_sdk_arm_v4.h"

void NNSi_SndPlayerMain(void)
{
    u32 active_mask = NITRO_V4_SndGetPlayerStatus();
    NnsV4SndSeqPlayer *seq_player = NNS_V4_FndGetNextListObject(g_NnsV4SndPrioSeqList, 0);
    NnsV4SndSeqPlayer *next_player;

    while (seq_player) {
        next_player = NNS_V4_FndGetNextListObject(g_NnsV4SndPrioSeqList, seq_player);
        if (!seq_player->started_flag && NITRO_V4_SndIsFinishedCmdTag(seq_player->command_tag))
            seq_player->started_flag = 1;
        if (seq_player->started_flag && !(active_mask & (1 << seq_player->player_no)))
            NNS_V4_SndPlayerShutdownSeq(seq_player);
        else {
            s32 total_gain;
            NNS_V4_SndMoveValueUpdate(seq_player->fader);
            {
                s32 db_init = g_NnsV4SndVolumeDbTable[seq_player->init_volume];
                s32 db_ext = g_NnsV4SndVolumeDbTable[seq_player->ext_volume];
                s32 db_owner = g_NnsV4SndVolumeDbTable[seq_player->player->volume];
                total_gain = g_NnsV4SndVolumeDbTable[NNS_V4_SndMoveValueGet(seq_player->fader) >> 8];
                total_gain += db_owner + (db_ext + db_init);
            }
            if (total_gain < NNS_V4_SND_GAIN_MIN)
                total_gain = NNS_V4_SND_GAIN_MIN;
            else if (total_gain > NNS_V4_SND_GAIN_MAX)
                total_gain = NNS_V4_SND_GAIN_MAX;
            if (total_gain != seq_player->cur_volume) {
                NITRO_V4_SndSetPlayerVolume(seq_player->player_no, total_gain);
                seq_player->cur_volume = SDK_V4_S16(total_gain);
            }
            if (seq_player->active_flag == 2 && NNS_V4_SndMoveValueIsFinished(seq_player->fader))
                NNS_V4_SndPlayerForceStopSeq(seq_player);
            if (seq_player->start_flag) {
                NITRO_V4_SndStartTimer(seq_player->player_no);
                seq_player->start_flag = 0;
            }
        }
        seq_player = next_player;
    }
}
