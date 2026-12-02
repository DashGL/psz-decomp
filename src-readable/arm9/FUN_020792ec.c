// FUN_020792ec - readable. matched: src/arm9/FUN_020792ec.c
/* Query the quest sprite cache for either the alternate or primary HUD sprite handle. */
#include <psz_gameplay_v3.h>

u32 QuestHud_GetSpriteBySelector(void *hud_ctx, u32 selector)
{
    if (selector >= QUEST_HUD_ALT_SELECTOR_MIN)
        return Gp3_QuestCacheGetSpriteB(Gp3_QuestCacheGetInstance());
    return Gp3_QuestCacheGetSpriteA(Gp3_QuestCacheGetInstance());
}
