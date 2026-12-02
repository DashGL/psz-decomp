// FUN_02078620 - readable. matched: src/arm9/FUN_02078620.c
/* Return 1 if flag_index is within the valid 256-flag story table range. */
#include <psz_quest_data.h>

int StoryFlags_IsFlagIndexValid(void *table, int flag_index)
{
    if (flag_index < 0)
        return 0;
    if (flag_index < QUEST_STORY_FLAG_COUNT)
        return 1;
    return 0;
}
