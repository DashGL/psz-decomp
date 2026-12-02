// FUN_020c1814 - readable. matched: src/arm9/FUN_020c1814.c
/* Query the playback status of the active BGM sound handle. */
#include <psz_engine.h>

s32 AudioMgr_GetBgmStatus(void)
{
    return NNS_Snd_GetHandleStatus(g_AudioMgr->bgm_handle);
}
