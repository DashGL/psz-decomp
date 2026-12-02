// FUN_020b737c - readable. matched: src/arm9/FUN_020b737c.c
/* Sum or maximize matching unit-slot effect values across all five equipped unit slots. */
#include <psz_engine_v5.h>

s32 EquipUnit_AggregateEffect(void *ctx, EquipItemRecord *unit_slots, s32 effect_id)
{
    s32 additive_mode = !EquipUnit_EffectTakesMax(ctx, effect_id);
    s32 accum = 0;
    s32 eff_idx;
    u32 slot_idx;

    for (slot_idx = 0; slot_idx < EQUIP_UNIT_SLOT_COUNT; slot_idx++) {
        EquipItemKey slot_key = unit_slots[slot_idx].key;
        void *unit_row = ItemDb_FindUnitRow(&slot_key);

        if (unit_row) {
            for (eff_idx = 0; eff_idx < EQUIP_UNIT_EFFECT_COUNT; eff_idx++) {
                s32 cur_eff = EquipUnit_GetEffectId(unit_row, eff_idx);

                if (cur_eff == effect_id) {
                    if (additive_mode)
                        accum += EquipUnit_GetEffectVal(unit_row, eff_idx);
                    else {
                        s32 eff_val = EquipUnit_GetEffectVal(unit_row, eff_idx);

                        if (accum < eff_val)
                            accum = eff_val;
                    }
                }
            }
        }
    }
    return accum;
}
