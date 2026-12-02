// FUN_020c1b6c - readable. matched: src/arm9/FUN_020c1b6c.c
/* Store the audio output mode in AudioManager and apply it to the NitroSystem sound driver. */
#include <psz_engine.h>

void AudioMgr_SetOutputMode(u32 mode)
{
    g_AudioMgr->output_mode = mode;
    AudioMgr_ApplyOutputMode(g_AudioMgr);
    NNS_Snd_SetOutputMode(mode);
}
