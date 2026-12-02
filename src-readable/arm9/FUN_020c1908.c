// FUN_020c1908 - readable. matched: src/arm9/FUN_020c1908.c
/* Select the requested sound archive, start an audio stream, and apply default volume. */
#include <psz_engine_v3.h>

void SoundMgr_PlayStream(u32 strm_id, u32 start_pos, s32 arc_idx)
{
    SoundManager *mgr;

    SoundMgr_SelectArchive(arc_idx);
    SndArcStrm_Start(&g_SoundMgr->stream_handle, strm_id, start_pos);
    mgr = g_SoundMgr;
    SndArcStrm_SetVolume(&mgr->stream_handle, mgr->default_player_vol);
}
