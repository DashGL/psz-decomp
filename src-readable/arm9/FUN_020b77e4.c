// FUN_020b77e4 - readable. matched: src/arm9/FUN_020b77e4.c
/* Return the global PartyRecMgr singleton pointer, or null if not initialized. */
#include <psz_engine_v2.h>

PartyRecMgr *PartyRecMgr_GetInstance(void)
{
    PartyRecMgr *inst = g_PartyRecMgrInst;

    if (!inst)
        return 0;
    return inst;
}
