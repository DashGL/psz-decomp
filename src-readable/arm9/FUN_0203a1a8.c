// FUN_0203a1a8 - readable. matched: src/arm9/FUN_0203a1a8.c
/* Return 1 if a combat item key's subtype byte matches the requested low-byte subtype ID. */
#include <psz_stage_v4.h>

s32 CombatItem_IsSubCategory(const u8 *item_key, s32 sub_cat)
{
    if (item_key[1] == STAGE_V4_U8(sub_cat))
        return 1;
    return 0;
}
