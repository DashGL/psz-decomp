// FUN_020c19b0 - readable. matched: src/arm9/FUN_020c19b0.c
/* Stop active tracks, clear the main sound heap, mount the main archive, and save its base level. */
#include <psz_engine_v3.h>

void SoundMgr_MountMainArchive(const void *path)
{
    SoundManager *mgr = g_SoundMgr;
    s32 base_level;

    SoundMgr_StopAllTrackSlots(mgr);
    mgr->bgm_state = 0;
    SoundMgr_ClearMainHeap();
    mgr = g_SoundMgr;
    SndArc_InitOnMemory(mgr->main_archive, path, mgr->main_heap, 0);
    SndArcPlayer_Setup(g_SoundMgr->main_heap);
    SndArc_LoadGroup(SOUND_ARCHIVE_DEFAULT_GROUP, g_SoundMgr->main_heap);
    base_level = SndHeap_SaveState(g_SoundMgr->main_heap);
    g_SoundMgr->main_heap_min_level = base_level;
}
