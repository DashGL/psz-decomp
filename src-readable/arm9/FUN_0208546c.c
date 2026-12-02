// FUN_0208546c - readable. matched: src/arm9/FUN_0208546c.c
/* Return the global PartyMgr's active area ID, or ~0u if the manager is not initialized. */
#include <psz_gameplay_v3.h>

u32 PartyMgr_GetActiveAreaId(void)
{
    PartyMgr *mgr = g_PartyMgr;
    if (mgr)
        return mgr->active_area_id;
    return ~0u;
}
