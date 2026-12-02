// FUN_02077ff0 - readable. matched: src/arm9/FUN_02077ff0.c
/* Lazily acquire the quest battle sprite handle when the cached handle is unset. */
#include <psz_gameplay_v2.h>

void QuestSpriteCache_EnsureBattle(QuestSpriteHandles *handles)
{
    if (handles->battle_handle == QUEST_SPRITE_HANDLE_NONE)
        handles->battle_handle = Gp2_SpriteMgrLoadHandle(
            Gp2_SpriteMgrGetInstance(), g_QuestSpriteArchiveName, g_QuestSpriteEntryName,
            QUEST_SPRITE_LOAD_MODE);
}
