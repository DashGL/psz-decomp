// FUN_02037f24 - readable. matched: src/arm9/FUN_02037f24.c
/* Deleting destructor for ResMgr: tear down all slot arrays and free the ResMgr object. */
#include <psz_resmgr.h>

extern u8 g_ResMgrVtable[];

ResMgr *ResMgr_Delete(ResMgr *mgr)
{
    mgr->vtable = g_ResMgrVtable;
    ResMgr_FreeBindBlocks(mgr);
    ResMgr_UnregisterAllTex(mgr);
    if (mgr->tex_slots) {
        ResMgr_DeleteTexSlots(mgr);
        mgr->tex_slots = 0;
    }
    if (mgr->anim_slots) {
        ResMgr_DeleteAnimSlots(mgr);
        mgr->anim_slots = 0;
    }
    if (mgr->model_slots) {
        ResMgr_DeleteModelSlots(mgr);
        mgr->model_slots = 0;
    }
    psz_delete(mgr);
    return mgr;
}
