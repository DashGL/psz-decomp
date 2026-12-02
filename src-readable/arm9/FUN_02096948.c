// FUN_02096948 - readable. matched: src/arm9/FUN_02096948.c
/* Zero both field chat bitmasks and clear the embedded FieldChatState block. */
#include <psz_net_ext.h>

void FieldChatMgr_ResetMasks(FieldChatMgrExt *mgr)
{
    mgr->pending_mask = 0;
    mgr->enabled_mask = 0;
    FieldChatState_Clear(&mgr->state);
}
