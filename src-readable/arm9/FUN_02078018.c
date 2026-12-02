// FUN_02078018 - readable. matched: src/arm9/FUN_02078018.c
/* Release quest sprite cache slot 1 through the sprite manager and mark it invalid. */
#include <psz_gameplay_v3.h>

void QuestSpriteCache_ReleaseSlot1(QuestSpriteCache *cache)
{
    if (cache->handles[1] != QUEST_SPRITE_HANDLE_NONE) {
        Gp3_SpriteMgrReleaseHandle(Gp3_SpriteMgrGetInstance(), &cache->handles[1]);
        cache->handles[1] = QUEST_SPRITE_HANDLE_NONE;
    }
}
