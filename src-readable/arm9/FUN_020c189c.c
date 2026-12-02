// FUN_020c189c - readable. matched: src/arm9/FUN_020c189c.c
/* Restore the indexed sub-archive sound heap to target_level, clamped to its minimum level. */
#include <psz_engine_v3.h>

void SoundMgr_PopSubHeapLevel(s32 target_level, u32 slot_idx)
{
    SoundManager *mgr = g_SoundMgr;
    s32 min_level;

    if (target_level > SndHeap_GetCurrentLevel(mgr->sub_heaps[slot_idx]))
        return;
    mgr = g_SoundMgr;
    min_level = mgr->sub_heap_min_levels[slot_idx];
    if (target_level < min_level)
        SndHeap_LoadState(mgr->sub_heaps[slot_idx], min_level);
    else
        SndHeap_LoadState(mgr->sub_heaps[slot_idx], target_level);
}
