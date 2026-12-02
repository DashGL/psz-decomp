// FUN_020c1aac - readable. matched: src/arm9/FUN_020c1aac.c
/* Select the requested sound archive and load a sequence into its corresponding sound heap. */
#include <psz_engine_v3.h>

s32 SoundMgr_LoadSeq(u32 seq_id, s32 arc_idx)
{
    SoundMgr_SelectArchive(arc_idx);
    if (arc_idx >= 0) {
        SoundManager *mgr = g_SoundMgr;
        return SndArc_LoadSeq(seq_id, mgr->sub_heaps[arc_idx]);
    }
    return SndArc_LoadSeq(seq_id, g_SoundMgr->main_heap);
}
