// FUN_020c163c - readable. matched: src/arm9/FUN_020c163c.c
/* Destroy the active SoundManager singleton via its virtual destructor. */
#include <psz_engine_v3.h>

void SoundMgr_DestroyInstance(void)
{
    SoundManager *mgr = g_SoundMgr;
    ENG3_SAFE_VTABLE_DESTROY(mgr);
}
