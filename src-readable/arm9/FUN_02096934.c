// FUN_02096934 - readable. matched: src/arm9/FUN_02096934.c
/* Clear the specified slot bit from both pending and enabled masks in FieldChatMgr. */
#include <psz_net_ext.h>

void FieldChatMgr_ClearSlotBits(FieldChatMgrExt *mgr, u32 slot_idx)
{
    u32 clear_mask = ~NET_EXT_BIT_MASK_U32(slot_idx);

    mgr->pending_mask &= clear_mask;
    mgr->enabled_mask &= clear_mask;
}
