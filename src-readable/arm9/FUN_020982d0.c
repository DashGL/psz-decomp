// FUN_020982d0 - readable. matched: src/arm9/FUN_020982d0.c
/* Remove a narrowed 16-bit effect type from the AI manager's optional WorldFxSlotMgr. */
#include <psz_net_ext.h>

void NpcAiMgr_RemoveFxType(NpcAiMgr *ai_mgr, s32 type_idx)
{
    WorldFxSlotMgrExt *slot_mgr = ai_mgr->fx_slot_mgr;

    if (slot_mgr)
        WorldFxSlotMgr_RemoveType(slot_mgr, NET_EXT_S16(type_idx));
}
