// FUN_020c183c - readable. matched: src/arm9/FUN_020c183c.c
/* Restore the main sound heap to target_level, clamped against the minimum saved level. */
#include <psz_engine_v3.h>

void SoundMgr_PopMainHeapLevel(s32 target_level)
{
    SoundManager *mgr;

    if (target_level > SndHeap_GetCurrentLevel(g_SoundMgr->main_heap))
        return;
    mgr = g_SoundMgr;
    if (target_level < mgr->main_heap_min_level)
        SndHeap_LoadState(mgr->main_heap, mgr->main_heap_min_level);
    else
        SndHeap_LoadState(mgr->main_heap, target_level);
}
