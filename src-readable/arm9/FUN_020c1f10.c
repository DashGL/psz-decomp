// FUN_020c1f10 - readable. matched: src/arm9/FUN_020c1f10.c
/* Switch the active NitroSound archive to a sub-archive slot or the main archive when negative. */
#include <psz_engine_v3.h>

void SoundMgr_SelectArchive(s32 arc_idx)
{
    if (arc_idx >= 0) {
        SoundManager *mgr = g_SoundMgr;
        SndArc_SetCurrent(&mgr->sub_archives[arc_idx]);
    } else
        SndArc_SetCurrent(g_SoundMgr->main_archive);
}
