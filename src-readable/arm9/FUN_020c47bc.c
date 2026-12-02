// FUN_020c47bc - readable. matched: src/arm9/FUN_020c47bc.c
/* Destroy SaveCardManager resources, clear its singleton pointer, and free the object. */
#include <psz_engine_v3.h>

SaveCardManager *SaveCardMgr_Delete(SaveCardManager *mgr)
{
    mgr->vtbl = g_SaveMgrVtbl;
    psz_free_aligned(mgr->slot_table);
    SaveCardMgr_CloseDevice(mgr);
    mgr->slot_table = 0;
    g_SaveCardMgr = 0;
    psz_delete(mgr);
    return mgr;
}
