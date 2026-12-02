// FUN_020c1884 - readable. matched: src/arm9/FUN_020c1884.c
/* Save and return a new state level on the indexed sub-archive sound heap. */
#include <psz_engine_v3.h>

s32 SoundMgr_SaveSubHeapState(u32 slot_idx)
{
    SoundManager *mgr = g_SoundMgr;
    return SndHeap_SaveState(mgr->sub_heaps[slot_idx]);
}
