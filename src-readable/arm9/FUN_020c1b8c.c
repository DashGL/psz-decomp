// FUN_020c1b8c - readable. matched: src/arm9/FUN_020c1b8c.c
/* Record and apply the global NitroSound master volume. */
#include <psz_engine_v3.h>

void SoundMgr_SetMasterVolume(u32 volume)
{
    g_SoundMgr->master_volume = volume;
    Snd_SetMasterVolume(volume);
}
