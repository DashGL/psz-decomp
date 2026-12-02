// FUN_020b77c8 - readable. matched: src/arm9/FUN_020b77c8.c
/* Free and clear the global PartyRecMgr singleton if allocated. */
#include <psz_engine_v2.h>

void PartyRecMgr_Destroy(void)
{
    PartyRecMgr *inst = g_PartyRecMgrInst;

    if (inst) {
        ENG2_SAFE_DELETE(inst);
        g_PartyRecMgrInst = 0;
    }
}
