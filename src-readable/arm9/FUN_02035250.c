// FUN_02035250 - readable. matched: src/arm9/FUN_02035250.c
/* Delete the global party actor manager instance if allocated and clear its pointer. */
#include <psz_stage_ext.h>

void PartyActorMgr_DestroyGlobal(void)
{
    void *party_mgr = g_PartyActorMgrExt;
    if (party_mgr) {
        psz_delete(party_mgr);
        g_PartyActorMgrExt = 0;
    }
}
