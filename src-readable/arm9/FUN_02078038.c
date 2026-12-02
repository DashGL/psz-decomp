// FUN_02078038 - readable. matched: src/arm9/FUN_02078038.c
/* Return the battle sprite sheet handle from QuestSpriteCache. */
#include <psz_quest_data.h>

int QuestSpriteCache_GetBattleHandle(QuestSpriteCache *cache)
{
    return cache->battle_handle;
}
