// FUN_020c15e4 - readable. matched: src/arm9/FUN_020c15e4.c
/* Destroy SoundManager resources, clear its singleton pointer, and free the object. */
#include <psz_engine_v3.h>

SoundManager *SoundMgr_Delete(SoundManager *mgr)
{
    mgr->vtbl = g_SoundMgrVtbl;
    SndHandle_Release(&mgr->bgm_handle);
    SndHandle_Release(&mgr->se_handle);
    SoundMgr_ReleaseSubArchives();
    SndHeap_Clear(mgr->main_heap);
    psz_free_aligned(mgr->work_buf);
    g_SoundMgr = 0;
    psz_delete(mgr);
    return mgr;
}
