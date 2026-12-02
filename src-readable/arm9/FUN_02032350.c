// FUN_02032350 - readable. matched: src/arm9/FUN_02032350.c
/* Look up the demo/cutscene area title string from common_msg_slot via g_QuestDemoMsgMap. */
#include <psz_scene.h>

extern QuestDemoMsgMap g_QuestDemoMsgMap;

int QuestManager_GetDemoMsg(QuestManager *mgr, const AreaKey *area_key)
{
    int demo_idx = -1;

    if (AreaKey_GetDemoCutscene(area_key, &demo_idx)) {
        void *msg_mgr = MsgMgr_GetInstance();
        if (msg_mgr) {
            QuestDemoMsgMap msg_map = g_QuestDemoMsgMap;
            if (msg_map.entries[demo_idx] >= 0)
                return MsgMgr_GetEntry(msg_mgr, mgr->common_msg_slot, 0,
                                       msg_map.entries[demo_idx]);
        }
    }
    return 0;
}
