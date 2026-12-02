// FUN_02085438 - readable. matched: src/arm9/FUN_02085438.c
/* Return the global PartyMgr's active mode value, or 0 if the manager is not initialized. */
#include <psz_gameplay_v3.h>

int PartyMgr_GetActiveMode(void)
{
    PartyMgr *mgr = g_PartyMgr;
    if (mgr)
        return mgr->active_mode;
    return 0;
}
