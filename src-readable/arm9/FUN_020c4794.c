// FUN_020c4794 - readable. matched: src/arm9/FUN_020c4794.c
/* Free the save-slot table, close the backup device, and clear the SaveCardManager singleton. */
#include <psz_engine_v3.h>

SaveCardManager *SaveCardMgr_Dtor(SaveCardManager *mgr)
{
    mgr->vtbl = g_SaveMgrVtbl;
    psz_free_aligned(mgr->slot_table);
    SaveCardMgr_CloseDevice(mgr);
    mgr->slot_table = 0;
    g_SaveCardMgr = 0;
    return mgr;
}
