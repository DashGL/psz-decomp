// FUN_02097b28 - readable. matched: src/arm9/FUN_02097b28.c
/* Allocate and construct the global NPC party AI manager singleton if not already present. */
#include <psz_ui_v5.h>

s32 NpcPartyAi_CreateSingleton(NpcPartyAiMgr **out_mgr)
{
    if (!g_NpcPartyAiMgr) {
        NpcPartyAiMgr *instance = psz_new(NPC_PARTY_AI_MGR_BYTES);
        if (instance)
            instance = NpcPartyAi_Ctor(instance);
        *out_mgr = instance;
        g_NpcPartyAiMgr = instance;
        return 1;
    }
    return 0;
}
