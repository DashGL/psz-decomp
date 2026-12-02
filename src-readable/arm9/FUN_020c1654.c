// FUN_020c1654 - readable. matched: src/arm9/FUN_020c1654.c
/* Advance the global AudioManager tick when initialized. */
#include <psz_engine.h>

void AudioMgr_Update(void)
{
    AudioManager *mgr = g_AudioMgr;

    if (mgr)
        AudioMgr_Tick(mgr);
}
