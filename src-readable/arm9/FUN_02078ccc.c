// FUN_02078ccc - readable. matched: src/arm9/FUN_02078ccc.c
/* Return 1 if quest_id encodes a multiplayer quest (hundred-thousands digit equals 1). */
#include <psz_quest_data.h>

int QuestId_IsMultiplayer(int quest_id)
{
    if ((quest_id / QUEST_ID_MULTI_DIVISOR) % QUEST_ID_DIGIT_BASE == QUEST_ID_MULTI_DIGIT)
        return 1;
    return 0;
}
