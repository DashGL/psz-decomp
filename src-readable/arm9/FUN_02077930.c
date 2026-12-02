// FUN_02077930 - readable. matched: src/arm9/FUN_02077930.c
/* Return the global QuestTracker singleton handle. */
#include <psz_quest_data.h>

int QuestTracker_GetInstance(void)
{
    return g_QuestTrackerPtr[0];
}
