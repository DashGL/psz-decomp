// FUN_02084944 - readable. matched: src/arm9/FUN_02084944.c
/* Compute an item's maximum stack count, applying class/level material limits when enabled. */
#include <psz_gameplay_v5.h>

s32 ItemParam_GetMaxStackCount(ItemKey4 *item_key)
{
    if (ItemKey_HasCategory(item_key, ITEM_CAT_MAG_OR_TOOL)) {
        u16 *param_word = ItemParam_FindMagOrTool(item_key);

        if (param_word) {
            s32 stack_cap = GP5_ITEM_LOW5_FROM_TOP16(*param_word);

            if (!stack_cap)
                stack_cap = ITEM_DEFAULT_MAX_STACK;
            if (GP5_ENUM_BOOL(item_key->bytes[1] == ITEM_SUB_MATERIAL) &&
                GP5_ENUM_BOOL(g_MaterialCapEnabled)) {
                CharSaveProfile *char_save = SaveMgr_GetActiveCharSave(SaveMgr_GetInstance());
                s32 class_type = CharSave_GetClassType(char_save);

                if (class_type >= CHAR_TYPE_MATERIAL_MIN && class_type <= CHAR_TYPE_MATERIAL_MAX) {
                    s32 level_band = Math_DivS32(char_save->level, 10);
                    return g_MaterialCapTable[class_type - CHAR_TYPE_MATERIAL_MIN][item_key->bytes[2]][level_band];
                }
            }
            return stack_cap;
        }
    }
    return 0;
}
