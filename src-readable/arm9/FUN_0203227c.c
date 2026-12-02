// FUN_0203227c - readable. matched: src/arm9/FUN_0203227c.c
/* Read a message entry from msg_slots[bank_slot] when valid and not online-overridden. */
#include <psz_scene.h>

int QuestManager_ReadMsgEntry(QuestManager *mgr, int bank_slot, int section_id,
                              int entry_idx, int is_online)
{
    if (bank_slot >= 0 && bank_slot < QUEST_SLOT_COUNT) {
        void *msg_mgr = MsgMgr_GetInstance();
        if (msg_mgr && section_id >= 0 && entry_idx >= 0) {
            int bank_handle = -1;
            if (!is_online)
                bank_handle = mgr->msg_slots[bank_slot];
            if (bank_handle >= 0)
                return MsgMgr_GetEntry(msg_mgr, bank_handle, section_id, entry_idx);
        }
    }
    return 0;
}
