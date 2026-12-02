// FUN_02084d48 - readable. matched: src/arm9/FUN_02084d48.c
/* Return the global PartyMgr instance, lazily allocating and constructing it if absent. */
#include <psz_gameplay_v3.h>

PartyMgr *PartyMgr_GetOrCreateGlobal(void)
{
    if (!g_PartyMgr) {
        PartyMgr *mgr = psz_new(sizeof(PartyMgr));
        if (mgr)
            mgr = Gp3_PartyMgrCtor(mgr);
        g_PartyMgr = mgr;
        if (!mgr)
            return 0;
    }
    return g_PartyMgr;
}
