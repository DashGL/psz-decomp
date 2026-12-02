// FUN_020b618c - readable. matched: src/arm9/FUN_020b618c.c
/* Evaluate an armor effect slot by scaling its signed byte value with its decoded effect ID. */
#include <psz_engine_v5.h>

s32 EquipArmor_EvalEffectSlot(EquipArmorTableRow *armor_row, s32 slot_idx)
{
    s32 raw_val;

    if (slot_idx == 1)
        raw_val = armor_row->effect_val_secondary;
    else
        raw_val = armor_row->effect_val_primary;
    return ItemEffect_ScaleValue(EquipArmor_GetEffectId(armor_row, slot_idx), raw_val);
}
