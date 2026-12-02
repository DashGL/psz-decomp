// FUN_020788c0 - readable. matched: src/arm9/FUN_020788c0.c
/* Validate whether a new quest session can start, returning 0 on success or an error code (1..4). */
#include <psz_quest_data.h>

int QuestSession_ValidateStart(void)
{
    if (!GameConfig_IsQuestReady(g_GameConfig))
        return QUEST_START_ERR_CONFIG;
    if (QuestStory_HasActiveQuest())
        return QUEST_START_ERR_ACTIVE;
    if (!QuestSession_ArePartyReady())
        return QUEST_START_ERR_PARTY;
    if (QuestSession_ArePartyFlagsClear() == 0)
        return QUEST_START_ERR_FLAGS;
    else
        return QUEST_START_OK;
}
