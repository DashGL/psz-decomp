// FUN_02084d98 - readable. matched: src/arm9/FUN_02084d98.c
/* Reset the global PartyMgr instance when allocated. */
#include <psz_gameplay_v2.h>

void PartyMgr_ResetGlobal(void)
{
    PartyMgrGlobal *party_mgr = g_PartyMgr;
    if (party_mgr)
        Gp2_PartyMgrResetInner(party_mgr);
}
