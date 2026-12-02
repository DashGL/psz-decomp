// FUN_02084d78 - readable. matched: src/arm9/FUN_02084d78.c
/* Destroy the global PartyMgr via its virtual destructor slot and clear the global pointer. */
#include <psz_gameplay_v3.h>

void PartyMgr_DestroyGlobal(void)
{
    PartyMgr *mgr = g_PartyMgr;
    GP3_SAFE_DELETE_NESTED(mgr, mgr->vtable->destroy(mgr), g_PartyMgr = 0);
}
