// FUN_0203306c - readable. matched: src/arm9/FUN_0203306c.c
/* Return 1 if the area entry matches the final quest node or a special-room gate is open. */
#include <psz_stage_v4.h>

s32 StageArea_CheckQuestGate(StageAreaEntryV4 *entry)
{
    void *progress = QuestManager_GetProgressV4(QuestManager_GetInstanceV4());
    if (progress) {
        s32 node_id = entry->area_node_id;
        u32 area_key[5];
        if (node_id == STAGE_V4_LAST_NODE_INDEX(progress) && QuestArea_CheckGateV4(5, node_id) >= 0)
            return 1;
        AreaMgr_GetAreaKeyV4(area_key, entry);
        if (AreaKey_IsSpecialRoomV4(area_key) && QuestArea_CheckGateV4(7, node_id) >= 0)
            return 1;
    }
    return 0;
}
