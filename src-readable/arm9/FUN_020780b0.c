// FUN_020780b0 - readable. matched: src/arm9/FUN_020780b0.c
/* Return the map sprite sheet handle from QuestSpriteCache. */
#include <psz_quest_data.h>

int QuestSpriteCache_GetMapHandle(QuestSpriteCache *cache)
{
    return cache->map_handle;
}
