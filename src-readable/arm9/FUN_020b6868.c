// FUN_020b6868 - readable. matched: src/arm9/FUN_020b6868.c
/* Sum ATA unit bonuses (kind 2) across all five equipped item slots and three bonus lanes. */
#include <psz_engine_v2.h>

s32 UnitBonus_SumAtaFromList(void *ctx, EquipItemSlot *equip_slots)
{
    s32 sum_ata = 0;
    u32 item_idx;
    s32 lane_idx;

    for (item_idx = 0; item_idx < EQUIP_ITEM_LIST_COUNT; item_idx++) {
        EquipItemKey key_copy = equip_slots[item_idx].head;
        UnitBonusRecord *rec = ItemDB_LookupUnitBonus(&key_copy);
        if (rec)
            for (lane_idx = 0; lane_idx < EQUIP_BONUS_SLOT_COUNT; lane_idx++)
                if (UnitRecord_GetBonusKind(rec, lane_idx) == BONUS_KIND_ATA)
                    sum_ata += UnitRecord_GetBonusValue(rec, lane_idx);
    }
    return sum_ata;
}
