// FUN_0209bf08 - readable. matched: src/arm9/FUN_0209bf08.c
/* Dispatch dropped-item attribute rolls by item category (weapon/mag, armor, consumable). */
#include <psz_world_fx.h>

void LootDropMgr_RollItemAttrs(LootItemDesc *item_desc, s32 roll_ctx)
{
    LootDropMgr *drop_mgr = g_LootDropMgr;

    if (drop_mgr) {
        switch (item_desc->category) {
        case LOOT_CAT_WEAPON:
            if (item_desc->sub_category == LOOT_SUBCAT_MAG)
                LootDropMgr_RollMagAttrs(drop_mgr, item_desc, roll_ctx);
            else
                LootDropMgr_RollWeaponAttrs(drop_mgr, item_desc, roll_ctx);
            break;
        case LOOT_CAT_ARMOR:
            LootDropMgr_RollArmorSlots(drop_mgr, item_desc, roll_ctx);
            break;
        case LOOT_CAT_CONSUMABLE:
            if (item_desc->sub_category == LOOT_SUBCAT_SPECIAL_ITEM)
                LootDropMgr_RollSpecialItem(item_desc);
            break;
        }
    }
}
