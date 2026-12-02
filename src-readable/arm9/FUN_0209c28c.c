// FUN_0209c28c - readable. matched: src/arm9/FUN_0209c28c.c
/* Roll an armor drop's slot count [0..4] from its parameter record and pack bits 22..24. */
#include <psz_world_fx.h>

void LootDropMgr_RollArmorSlots(LootDropMgr *drop_mgr, LootItemDesc *item_desc, s32 roll_ctx)
{
    LootArmorRecord *armor_rec = ItemParamDB_GetArmorRecord(item_desc);

    if (armor_rec) {
        s32 slot_cnt = WORLDFX_U8_VAL(
            LootDropMgr_RollWeightedSlot(g_ArmorSlotProbTable, armor_rec->slot_cap));

        if (slot_cnt > LOOT_ARMOR_MAX_SLOTS)
            slot_cnt = LOOT_ARMOR_MAX_SLOTS;
        item_desc->attr_word = (item_desc->attr_word & LOOT_ARMOR_SLOT_CLEAR_MASK)
                               | (slot_cnt << LOOT_ARMOR_SLOT_SHIFT);
    }
}
