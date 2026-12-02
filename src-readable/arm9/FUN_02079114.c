// FUN_02079114 - readable. matched: src/arm9/FUN_02079114.c
/* Return the global QuestHud singleton handle. */
#include <psz_quest_data.h>

int QuestHud_GetInstance(void)
{
    return g_QuestHudPtr[0];
}
