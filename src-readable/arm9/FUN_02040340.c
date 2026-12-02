// FUN_02040340 - readable. matched: src/arm9/FUN_02040340.c
/* Look up a message entry in the sub-manager's message bank, falling back to the empty string. */
#include <psz_stage_ext.h>

void *StageSubMgr_LookupMsgEntry(StageSubMgrExt *sub_mgr, void *entry_id)
{
    void *msg_mgr = StageExt_MsgMgrGetInstance();
    if (msg_mgr) {
        void *msg_entry = StageExt_MsgMgrGetEntry(msg_mgr, sub_mgr->msg_bank_id, 0, entry_id);
        if (msg_entry)
            return msg_entry;
    }
    return &g_EmptyMsgFallback;
}
