// FUN_020c1988 - readable. matched: src/arm9/FUN_020c1988.c
/* Stop the active BGM sequence handle over the specified fade duration. */
#include <psz_engine_v3.h>

u32 SoundMgr_StopBgm(u32 fade_frames)
{
    return SndHandle_Stop(&g_SoundMgr->bgm_handle, fade_frames);
}
