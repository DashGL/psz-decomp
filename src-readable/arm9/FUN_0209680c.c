// FUN_0209680c - readable. matched: src/arm9/FUN_0209680c.c
/* Count pending field chat entries whose priority is at or below the target trigger's priority. */
#include <psz_net_ext.h>

extern s32 g_FieldChatPriorityTable[];

s32 FieldChatMgr_CountPriorityAtMost(FieldChatMgrExt *mgr, s32 trigger_id)
{
    s32 rank_index = -1;

    if (FieldChatMgr_IsTriggerPending(mgr, trigger_id)) {
        s32 entry_idx;

        for (entry_idx = 0; entry_idx < mgr->entry_count; entry_idx++) {
            FieldChatEntryView *entry_view = NET_EXT_CHAT_ENTRY_VIEW(mgr, entry_idx);

            if (FieldChatMgr_IsTriggerPending(mgr, entry_view->trigger_id)
                && g_FieldChatPriorityTable[entry_view->trigger_id] <= g_FieldChatPriorityTable[trigger_id])
                rank_index++;
        }
    }
    return rank_index;
}
