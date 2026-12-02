// FUN_0203208c - readable. matched: src/arm9/FUN_0203208c.c
/* Unload the common and multi/solo quest text message banks and reset handles to -1. */
#include <psz_scene.h>

void QuestManager_UnloadMsgBanks(QuestManager *mgr)
{
    void *msg_mgr = MsgMgr_GetInstance();

    if (msg_mgr) {
        int slot_idx;
        if (mgr->common_msg_slot >= 0) {
            MsgMgr_UnloadBank(msg_mgr, mgr->common_msg_slot);
            mgr->common_msg_slot = -1;
        }
        for (slot_idx = 0; slot_idx < QUEST_SLOT_COUNT; slot_idx++) {
            if (mgr->msg_slots[slot_idx] >= 0) {
                MsgMgr_UnloadBank(msg_mgr, mgr->msg_slots[slot_idx]);
                mgr->msg_slots[slot_idx] = -1;
            }
        }
    }
}
