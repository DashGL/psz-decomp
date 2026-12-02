// FUN_02032310 - readable. matched: src/arm9/FUN_02032310.c
/* Resolve the display name text entry for an AreaKey (city, tower, or field area). */
#include <psz_scene.h>

int QuestManager_GetAreaName(QuestManager *mgr, const AreaKey *area_key)
{
    void *msg_mgr = MsgMgr_GetInstance();

    if (msg_mgr) {
        int area_type = area_key->fields[0];
        if (area_type == AREA_TYPE_CITY)
            return MsgMgr_GetEntry(msg_mgr, mgr->common_msg_slot, 0, 0);
        if (area_type == AREA_TYPE_TOWER)
            return MsgMgr_GetEntry(msg_mgr, mgr->common_msg_slot, 0, 1);
        return QuestManager_GetAreaText(mgr, area_type - 1);
    }
    return 0;
}
