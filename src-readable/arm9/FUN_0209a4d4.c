// FUN_0209a4d4 - readable. matched: src/arm9/FUN_0209a4d4.c
/* Map the active quest difficulty byte (Normal/Hard/Super Hard) to tier limit 3, 4, or 5. */
#include <psz_world_fx.h>

s32 FieldDifficulty_GetTierLimit(void)
{
    s32 diff_code = g_QuestModeStateAlias[QUEST_DIFFICULTY_INDEX];

    if (diff_code == QUEST_DIFFICULTY_HARD)
        return QUEST_TIER_LIMIT_HARD;
    if (diff_code == QUEST_DIFFICULTY_SUPER_HARD)
        return QUEST_TIER_LIMIT_SUPER_HARD;
    return QUEST_TIER_LIMIT_NORMAL;
}
