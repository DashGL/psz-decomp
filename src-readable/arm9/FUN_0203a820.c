// FUN_0203a820 - readable. matched: src/arm9/FUN_0203a820.c
/* Return 1 if a combat item key's leading category byte matches the requested low-byte category ID. */
#include <psz_stage_v4.h>

s32 CombatItem_IsCategory(const u8 *item_key, s32 cat_id)
{
    if (*item_key == STAGE_V4_U8(cat_id))
        return 1;
    return 0;
}
