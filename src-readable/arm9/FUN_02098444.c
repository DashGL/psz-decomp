// FUN_02098444 - readable. matched: src/arm9/FUN_02098444.c
/* Clear the buffer of the optional WorldFxSlotMgr attached to the AI manager. */
#include <psz_net_ext.h>

void NpcAiMgr_ClearFxSlots(NpcAiMgr *ai_mgr)
{
    WorldFxSlotMgrExt *slot_mgr = ai_mgr->fx_slot_mgr;

    if (slot_mgr)
        WorldFxSlotMgr_ClearBuffer(slot_mgr);
}
