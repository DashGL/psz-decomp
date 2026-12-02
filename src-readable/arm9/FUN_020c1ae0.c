// FUN_020c1ae0 - readable. matched: src/arm9/FUN_020c1ae0.c
/* Select the requested sound archive and load a sound bank into its corresponding sound heap. */
#include <psz_engine_v3.h>

s32 SoundMgr_LoadBank(u32 bank_id, s32 arc_idx)
{
    SoundMgr_SelectArchive(arc_idx);
    if (arc_idx >= 0) {
        SoundManager *mgr = g_SoundMgr;
        return SndArc_LoadBank(bank_id, mgr->sub_heaps[arc_idx]);
    }
    return SndArc_LoadBank(bank_id, g_SoundMgr->main_heap);
}
