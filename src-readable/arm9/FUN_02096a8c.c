// FUN_02096a8c - readable. matched: src/arm9/FUN_02096a8c.c
/* Submit every registered field chat entry pair to the current owner with mode 0. */
#include <psz_net_ext.h>

void FieldChatMgr_SubmitAllEntries(FieldChatMgrExt *mgr)
{
    if (mgr->owner) {
        s32 entry_idx;

        for (entry_idx = 0; entry_idx < mgr->entry_count; entry_idx++)
            FieldChatOwner_SubmitEntry(mgr->owner, &mgr->entries[entry_idx], 0);
    }
}
