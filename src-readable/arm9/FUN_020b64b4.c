// FUN_020b64b4 - readable. matched: src/arm9/FUN_020b64b4.c
/* Resolve a weapon's base stat value using direct table lookup or converted item state. */
#include <psz_engine_v5.h>

s32 EquipWeapon_GetBaseStat(CharEquipCtx *ctx, EquipItemKey *weapon_key, s32 use_direct)
{
    EquipItemKey equipped_key, direct_key, conv_key;
    EquipItemRecord equipped_item;
    EquipConvertedItem converted;
    s32 total_stat = 0;

    if (weapon_key->bytes[0] == EQUIP_CAT_WEAPON) {
        if (weapon_key->bytes[1] == EQUIP_SUBTYPE_SPECIAL_WEAPON) {
            if (ctx->vtbl->get_weapon(ctx, &equipped_item) == 1) {
                EquipWeaponTableRow *row;

                equipped_key = equipped_item.key;
                row = ItemDb_FindWeaponRow(&equipped_key);
                if (row)
                    total_stat += row->base_stat & EQUIP_STAT_MASK_11BIT;
            }
        } else if (use_direct) {
            EquipWeaponTableRow *row;

            direct_key = *weapon_key;
            row = ItemDb_FindWeaponRow(&direct_key);
            if (row) {
                total_stat += row->base_stat & EQUIP_STAT_MASK_11BIT;
                total_stat += Weapon_GetElementAdjust(weapon_key, EQUIP_EFF_MST);
            }
        } else {
            conv_key = *weapon_key;
            if (ItemDb_ConvertItem(ctx->item_db_handle, &conv_key, &converted) == 1) {
                total_stat += converted.base_stat;
                total_stat += Weapon_GetElementAdjust(weapon_key, EQUIP_EFF_MST);
            }
        }
    }
    return total_stat;
}
