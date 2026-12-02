// FUN_020c18d8 - readable. matched: src/arm9/FUN_020c18d8.c
/* Select the requested sound archive, start a BGM sequence, and apply default volume. */
#include <psz_engine_v3.h>

void SoundMgr_PlayBgm(u32 seq_id, s32 arc_idx)
{
    SoundManager *mgr;

    SoundMgr_SelectArchive(arc_idx);
    SndArcPlayer_StartSeq(&g_SoundMgr->bgm_handle, seq_id);
    mgr = g_SoundMgr;
    SndHandle_SetVolume(&mgr->bgm_handle, mgr->default_player_vol);
}
