// FUN_0207890c - readable. matched: src/arm9/FUN_0207890c.c
/* Return 1 if the current active quest session is permitted to abort. */
#include <psz_quest_data.h>

int QuestSession_CanAbort(void)
{
    if (!QuestStory_HasActiveQuest())
        return 0;
    if (!g_StoryFlags.abort_allowed)
        return 0;
    if (GameConfig_IsSingleplayer(g_GameConfig))
        return 1;
    if (PartyMgr_GetActiveCount() <= 0)
        return 0;
    if (GameConfig_IsQuestReady(g_GameConfig) == 0)
        return 0;
    return QuestSession_ArePartyFlagsClear();
}
