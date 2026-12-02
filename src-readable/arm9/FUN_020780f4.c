// FUN_020780f4 - readable. matched: src/arm9/FUN_020780f4.c
/* Return the global QuestRng singleton handle. */
#include <psz_quest_data.h>

int QuestRng_GetInstance(void)
{
    return g_QuestRngPtr[0];
}
