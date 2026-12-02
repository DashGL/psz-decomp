// FUN_020c1b50 - readable. matched: src/arm9/FUN_020c1b50.c
/* Restore the indexed sub-archive sound heap directly to its recorded minimum level. */
#include <psz_engine_v3.h>

void SoundMgr_ResetSubHeapToMin(u32 slot_idx)
{
    SoundManager *mgr = g_SoundMgr;
    SndHeap_LoadState(mgr->sub_heaps[slot_idx], mgr->sub_heap_min_levels[slot_idx]);
}
