// FUN_020c1a78 - readable. matched: src/arm9/FUN_020c1a78.c
/* Select sound channel track_idx and apply param to its SE handle (or BGM handle if negative). */
#include <psz_engine.h>

s32 AudioMgr_SetTrackParam(u32 track_val, s32 track_idx)
{
    AudioMgr_SelectTrack(track_idx);
    if (track_idx >= 0) {
        AudioManager *mgr = g_AudioMgr;

        return NNS_Snd_SetTrackParam(track_val, mgr->se_handles[track_idx]);
    } else
        return NNS_Snd_SetTrackParam(track_val, g_AudioMgr->bgm_handle);
}
