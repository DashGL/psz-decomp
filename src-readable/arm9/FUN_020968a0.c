// FUN_020968a0 - readable. matched: src/arm9/FUN_020968a0.c
/* Resolve a party slot for the chat entry index and synchronize its enabled bitmask. */
#include <psz_net_ext.h>

void FieldChatMgr_SetSlotEnabled(FieldChatMgrExt *mgr, s32 slot_idx, s32 enabled)
{
    s32 party_slot = FieldChatMap_FindValueByKey(mgr, slot_idx);

    if (party_slot != -1) {
        if (enabled) {
            PartyMgr_SetSlotDisabled(party_slot, 0);
            mgr->enabled_mask |= NET_EXT_BIT_MASK_U32(slot_idx);
        } else {
            PartyMgr_SetSlotDisabled(party_slot, 1);
            mgr->enabled_mask &= ~NET_EXT_BIT_MASK_U32(slot_idx);
        }
    }
}
