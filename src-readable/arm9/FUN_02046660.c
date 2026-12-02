// FUN_02046660 - readable. matched: src/arm9/FUN_02046660.c
/* Extract the 5-bit weapon model selector from the item database for non-Mag weapon item keys. */
#include <psz_stage_v4.h>

s32 Weapon_ExtractModelSelector(u32 unused_owner, const void *item_key)
{
    s32 model_sel = STAGE_V4_HANDLE_NONE;
    if (CombatItem_IsCategory(item_key, PLAYER_ITEM_CAT_WEAPON)
        && !CombatItem_IsSubCategory(item_key, PLAYER_ITEM_SUB_MAG)) {
        WeaponGrindRecV4 *rec = CombatItemDB_GetWeaponGrindV4(item_key);
        if (rec)
            model_sel = STAGE_V4_EXTRACT_MODEL_SEL(rec);
    }
    return model_sel;
}
