// FUN_02078348 - readable. matched: src/arm9/FUN_02078348.c
/* Return the active story quest ID if set, otherwise fall back to the default story quest ID. */
#include <psz_quest_data.h>

#ifdef __cplusplus
extern "C" {
#endif

int QuestStory_GetActiveQuestId(void)
{
    int has_active = QuestStory_HasActiveQuestInt();

    if (has_active)
        return QuestStory_ActiveIdVolatile();
    return QuestStory_GetDefaultDesc();
}

#ifdef __cplusplus
}
#endif
