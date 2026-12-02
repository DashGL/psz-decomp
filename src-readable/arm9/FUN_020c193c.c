// FUN_020c193c - readable. matched: src/arm9/FUN_020c193c.c
/* Select the sound archive and start a sound effect sequence with initial volume and fade. */
#include <psz_engine_v3.h>

void SoundMgr_PlaySeWithFade(u32 player_no, u32 seq_id, s32 raw_vol, u32 fade_frames, s32 arc_idx)
{
    SoundMgr_SelectArchive(arc_idx);
    raw_vol = SoundMgr_ResolveVolume(raw_vol);
    if (raw_vol) {
        if (SndArcPlayer_StartSeqEx(&g_SoundMgr->se_handle, player_no, seq_id)) {
            SndHandle_SetVolume(&g_SoundMgr->se_handle, raw_vol);
            SndHandle_MoveVolume(&g_SoundMgr->se_handle, SOUND_SE_FADE_VOLUME_MAX, fade_frames);
        }
    }
}
