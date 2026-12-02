// FUN_020c1828 - readable. matched: src/arm9/FUN_020c1828.c
/* Query the current playback tick of the active BGM sound handle. */
#include <psz_engine.h>

u32 AudioMgr_GetBgmTick(void)
{
    return NNS_Snd_GetHandleTick(g_AudioMgr->bgm_handle);
}
