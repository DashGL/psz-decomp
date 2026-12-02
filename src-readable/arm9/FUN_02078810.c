// FUN_02078810 - readable. matched: src/arm9/FUN_02078810.c
/* Build and submit a quest start descriptor from host lobby settings when no quest is active. */
#include <psz_gameplay_v5.h>

s32 QuestLobby_StartOnlineQuest(void)
{
    s32 difficulty, area_tier, quest_id;
    QuestStartDesc desc;
    u16 session_key;

    if (!NetOnline_IsHost(g_NetOnlineState))
        return 0;
    if (GP5_ENUM_BOOL(g_QuestLobbyState.active_quest_idx >= 0))
        return 0;
    difficulty = 0;
    area_tier = -1;
    session_key = 0;
    if (!QuestLobby_GetPendingParams(&difficulty, &area_tier, &session_key))
        return 0;
    if (difficulty < 0 || difficulty >= 3)
        difficulty = 0;
    if (area_tier <= 0 || area_tier >= 9)
        area_tier = 1;
    QuestStartDesc_Init(&desc);
    quest_id = QUEST_ID_BASE + QUEST_ID_LEVEL_STRIDE * area_tier;
    desc.quest_id = quest_id;
    desc.area_slot = 0;
    desc.difficulty = GP5_AS_S8(difficulty);
    desc.session_key = session_key;
    desc.is_online = 1;
    desc.area_code = GP5_AS_S8(QuestMgr_GetAreaCode(quest_id));
    QuestMgr_StartQuest(&desc);
    return 1;
}
