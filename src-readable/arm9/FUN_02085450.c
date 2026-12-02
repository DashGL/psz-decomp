// FUN_02085450 - readable. matched: src/arm9/FUN_02085450.c
/* Return the global PartyMgr's active area halfword, or 0 if PartyMgr is uninitialized. */
#include <psz_gameplay_v2.h>

s32 PartyMgr_GetActiveArea(void)
{
    PartyMgrGlobal *party_mgr = g_PartyMgr;
    if (party_mgr)
        return party_mgr->active_area;
    return 0;
}
