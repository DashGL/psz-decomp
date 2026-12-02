// FUN_0208598c - readable. matched: src/arm9/FUN_0208598c.c
/* Reset a PartyMgr's vtable, run its shutdown routine, and delete the instance. */
#include <psz_gameplay_v3.h>

PartyMgr *PartyMgr_Delete(PartyMgr *mgr)
{
    mgr->vtable = &g_PartyMgrVtbl;
    Gp3_PartyMgrShutdown(mgr);
    psz_delete(mgr);
    return mgr;
}
