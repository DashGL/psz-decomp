// FUN_020c1bb4 - readable. matched: src/arm9/FUN_020c1bb4.c
/* Record target master volume and initiate a NitroSystem sound volume fade over frames. */
#include <psz_engine.h>

void AudioMgr_FadeMasterVolume(u32 target_vol, u32 frames)
{
    g_AudioMgr->target_volume = target_vol;
    NNS_Snd_FadeVolume(g_AudioMgr->player_ctx, target_vol, frames);
}
