// FUN_02097b58 - readable. matched: src/arm9/FUN_02097b58.c
/* Destroy the NPC party AI manager singleton when the caller's pointer matches the global owner. */
#include <psz_ui_v5.h>

s32 NpcPartyAi_DestroySingleton(NpcPartyAiMgr **mgr_slot)
{
    NpcPartyAiMgr *instance = *mgr_slot;

    if (g_NpcPartyAiMgr == instance) {
        if (instance) {
            NpcPartyAi_DeletePtr(instance);
            *mgr_slot = 0;
        }
        g_NpcPartyAiMgr = 0;
        return 1;
    }
    return 0;
}
