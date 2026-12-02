// FUN_020967a4 - readable. matched: src/arm9/FUN_020967a4.c
/* Count how many registered field chat entries currently have a pending trigger. */
#include <psz_net_ext.h>

s32 FieldChatMgr_CountPending(FieldChatMgrExt *mgr)
{
    s32 pending_count = 0;
    s32 entry_idx;

    for (entry_idx = 0; entry_idx < mgr->entry_count; entry_idx++)
        if (FieldChatMgr_IsTriggerPending(mgr, mgr->entries[entry_idx].trigger_id))
            pending_count++;
    return pending_count;
}
