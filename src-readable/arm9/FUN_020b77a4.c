// FUN_020b77a4 - readable. matched: src/arm9/FUN_020b77a4.c
/* Allocate and initialize the global PartyRecMgr singleton if not already created. */
#include <psz_engine_v2.h>

void PartyRecMgr_Create(void)
{
    if (!g_PartyRecMgrInst) {
        PartyRecMgr *inst = psz_new(PARTY_REC_MGR_SIZE);
        if (inst)
            inst = PartyRecMgr_Init(inst);
        g_PartyRecMgrInst = inst;
    }
}
