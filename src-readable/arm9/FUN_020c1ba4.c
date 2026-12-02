// FUN_020c1ba4 - readable. matched: src/arm9/FUN_020c1ba4.c
/* Return the current master volume setting stored in the global AudioManager. */
#include <psz_engine.h>

u32 AudioMgr_GetMasterVolume(void)
{
    return g_AudioMgr->master_volume;
}
