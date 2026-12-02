// FUN_02078064 - readable. matched: src/arm9/FUN_02078064.c
/* Lazily load the map sprite sheet into QuestSpriteCache if its handle is unassigned. */
#include <psz_quest_data.h>

void QuestSpriteCache_EnsureMapHandle(QuestSpriteCache *cache)
{
    if (cache->map_handle == QUEST_SPRITE_HANDLE_NONE)
        cache->map_handle = SpriteMgr_LoadSheet(
            SpriteMgr_GetInstance(), g_QuestMapSpritePathA, g_QuestMapSpritePathB, 1);
}
