// FUN_020b72a0 - readable. matched: src/arm9/FUN_020b72a0.c
/* Query the owner's equipped item via vtable slot 4 and sum special bonus kind 0x2d. */
#include <psz_engine_v2.h>

s32 CharStat_GetSpecialEquipBonus(EquipQueryObj *owner)
{
    EquipItemSlot equip_item;
    EquipItemKey key_copy;
    s32 bonus_sum = 0;
    s32 lane_idx;
    EquipBonusRecord *info;

    owner->vtbl->get_equip(owner, &equip_item);
    if (!EquipItem_IsEmpty(&equip_item)) {
        key_copy = equip_item.head;
        info = ItemDB_LookupEquipInfo(&key_copy);
        if (info) {
            for (lane_idx = 0; lane_idx < EQUIP_SPECIAL_BONUS_SLOT_COUNT; lane_idx++)
                if (EquipBonus_GetKind(info, lane_idx) == BONUS_KIND_SPECIAL)
                    bonus_sum += EquipBonus_GetValue(info, lane_idx);
        }
    }
    return bonus_sum;
}
