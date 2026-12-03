// FUN_020103f4 - readable. matched: src/arm9/FUN_020103f4.c
/* Update all four SDAT stream players each frame: stop idle streams, tick volume faders, apply dB volume. */
#include "psz_sdk_arm_v4.h"

void NNSi_SndArcStrmMain(void)
{
    s32 player_idx;

    for (player_idx = 0; player_idx < NNS_V4_SND_ARC_STRM_PLAYER_NUM; player_idx++) {
        NnsV4SndArcStrmPlayer *strm = &g_NnsV4SndArcStrmPlayers[player_idx];
        if (strm->active_bit) {
            if (!strm->flag_114) {
                NNS_V4_SndArcStrmSetupBuffer(strm);
                continue;
            }
            if (strm->start_bit && strm->flag_118) {
                NNS_V4_SndStrmStop(strm);
                strm->state_flags = (strm->state_flags | 2u) & ~4u;
            }
            if (strm->playing_bit) {
                s32 db_strm, fade_vol, db_fade, db_ctrl, total_db;

                NNS_V4_SndMoveValueUpdate(strm->fade_val);
                db_strm = g_NnsV4SndVolumeDbTable[strm->vol_strm];
                fade_vol = NNS_V4_SndMoveValueGet(strm->fade_val) >> 8;
                db_fade = g_NnsV4SndVolumeDbTable[fade_vol];
                db_ctrl = g_NnsV4SndVolumeDbTable[strm->vol_ctrl];
                total_db = db_ctrl + (db_fade + db_strm);
                if (total_db != strm->cur_vol) {
                    NNS_V4_SndStrmSetVolume(strm, total_db);
                    strm->cur_vol = total_db;
                }
                if (strm->fade_stop_bit && NNS_V4_SndMoveValueIsFinished(strm->fade_val))
                    NNS_V4_SndArcStrmSetupBuffer(strm);
            }
        }
    }
}
