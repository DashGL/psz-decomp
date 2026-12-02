// FUN_020c15a8 - readable. matched: src/arm9/FUN_020c15a8.c
/* Release sound handles, sub-archives, main sound heap, and work buffer in SoundManager. */
#include <psz_engine_v3.h>

SoundManager *SoundMgr_Dtor(SoundManager *mgr)
{
    mgr->vtbl = g_SoundMgrVtbl;
    SndHandle_Release(&mgr->bgm_handle);
    SndHandle_Release(&mgr->se_handle);
    SoundMgr_ReleaseSubArchives();
    SndHeap_Clear(mgr->main_heap);
    psz_free_aligned(mgr->work_buf);
    g_SoundMgr = 0;
    return mgr;
}
