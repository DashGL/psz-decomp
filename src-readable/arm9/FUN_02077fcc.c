// FUN_02077fcc - readable. matched: src/arm9/FUN_02077fcc.c
/* Release quest sprite cache slot 0 through the sprite manager and mark it invalid. */
#include <psz_gameplay_v3.h>

void QuestSpriteCache_ReleaseSlot0(QuestSpriteCache *cache)
{
    if (cache->handles[0] != QUEST_SPRITE_HANDLE_NONE) {
        Gp3_SpriteMgrReleaseHandle(Gp3_SpriteMgrGetInstance(), &cache->handles[0]);
        cache->handles[0] = QUEST_SPRITE_HANDLE_NONE;
    }
}
