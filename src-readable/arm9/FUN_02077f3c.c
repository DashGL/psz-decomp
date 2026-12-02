// FUN_02077f3c - readable. matched: src/arm9/FUN_02077f3c.c
/* Return the global QuestSpriteCache singleton handle. */
#include <psz_quest_data.h>

int QuestSpriteCache_GetInstance(void)
{
    return g_QuestSpriteCachePtr[0];
}
