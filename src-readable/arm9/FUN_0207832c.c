// FUN_0207832c - readable. matched: src/arm9/FUN_0207832c.c
/* Return the 100000-point online bonus score when the party state is online, otherwise 0. */
#include <psz_gameplay_v3.h>

int QuestStory_GetOnlineBonusScore(void)
{
    if (Gp3_PartyStateIsOnline(g_PartyGlobalState))
        return QUEST_STORY_SCORE_BONUS;
    return 0;
}
