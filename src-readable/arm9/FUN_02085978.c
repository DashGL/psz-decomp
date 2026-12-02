// FUN_02085978 - readable. matched: src/arm9/FUN_02085978.c
/* Reset a PartyMgr's vtable and run its shutdown routine without freeing the instance. */
#include <psz_gameplay_v3.h>

PartyMgr *PartyMgr_Dtor(PartyMgr *mgr)
{
    mgr->vtable = &g_PartyMgrVtbl;
    Gp3_PartyMgrShutdown(mgr);
    return mgr;
}
