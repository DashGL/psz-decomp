// FUN_020c186c - readable. matched: src/arm9/FUN_020c186c.c
/* Return the current stack level of the indexed sub-archive sound heap. */
#include <psz_engine_v3.h>

s32 SoundMgr_GetSubHeapLevel(u32 slot_idx)
{
    SoundManager *mgr = g_SoundMgr;
    return SndHeap_GetCurrentLevel(mgr->sub_heaps[slot_idx]);
}
