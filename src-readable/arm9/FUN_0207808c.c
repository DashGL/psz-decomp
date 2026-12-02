// FUN_0207808c - readable. matched: src/arm9/FUN_0207808c.c
/* Release quest sprite cache slot 2 through the sprite manager and mark it invalid. */
#include <psz_gameplay_v3.h>

void QuestSpriteCache_ReleaseSlot2(QuestSpriteCache *cache)
{
    if (cache->handles[2] != QUEST_SPRITE_HANDLE_NONE) {
        Gp3_SpriteMgrReleaseHandle(Gp3_SpriteMgrGetInstance(), &cache->handles[2]);
        cache->handles[2] = QUEST_SPRITE_HANDLE_NONE;
    }
}
