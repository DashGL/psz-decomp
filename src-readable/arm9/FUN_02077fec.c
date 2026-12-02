// FUN_02077fec - readable. matched: src/arm9/FUN_02077fec.c
/* Return the menu sprite sheet handle from QuestSpriteCache. */
#include <psz_quest_data.h>

int QuestSpriteCache_GetMenuHandle(QuestSpriteCache *cache)
{
    return cache->menu_handle;
}
