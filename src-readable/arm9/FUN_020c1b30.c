// FUN_020c1b30 - readable. matched: src/arm9/FUN_020c1b30.c
/* Clear the indexed sub-archive sound heap and reset its recorded minimum level to zero. */
#include <psz_engine_v3.h>

void SoundMgr_ClearSubHeap(u32 slot_idx)
{
    SoundManager *mgr = g_SoundMgr;

    SndHeap_Clear(mgr->sub_heaps[slot_idx]);
    mgr = g_SoundMgr;
    mgr->sub_heap_min_levels[slot_idx] = 0;
}
