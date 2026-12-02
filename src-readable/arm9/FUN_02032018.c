// FUN_02032018 - readable. matched: src/arm9/FUN_02032018.c
/* Load multiplayer/solo quest text message banks and the common message bank (slot 15). */
#include <psz_scene.h>

extern u8 g_GameConfig[];
extern const char g_QuestMsgPathMulti[];
extern const char g_QuestMsgPathSolo[];
extern const char g_QuestMsgPathCommon[];

void QuestManager_LoadMsgBanks(QuestManager *mgr, int load_both)
{
    void *msg_mgr = MsgMgr_GetInstance();

    if (msg_mgr) {
        const char *solo_path = g_QuestMsgPathSolo;
        if (GameConfig_IsMultiplayer(g_GameConfig)) {
            mgr->msg_slots[0] = MsgMgr_LoadBank(msg_mgr, g_QuestMsgPathMulti, QUEST_MSG_SLOT_MULTI);
            if (load_both)
                mgr->msg_slots[1] = MsgMgr_LoadBank(msg_mgr, solo_path, QUEST_MSG_SLOT_SOLO);
        } else {
            mgr->msg_slots[1] = MsgMgr_LoadBank(msg_mgr, solo_path, QUEST_MSG_SLOT_SOLO);
            if (load_both)
                mgr->msg_slots[0] = MsgMgr_LoadBank(msg_mgr, g_QuestMsgPathMulti, QUEST_MSG_SLOT_MULTI);
        }
        mgr->common_msg_slot = MsgMgr_LoadBank(msg_mgr, g_QuestMsgPathCommon, QUEST_MSG_SLOT_COMMON);
    }
}
