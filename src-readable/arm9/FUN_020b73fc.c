// FUN_020b73fc - readable. matched: src/arm9/FUN_020b73fc.c
/* Check whether any of the first four equipped unit slots carries the target effect ID. */
#include <psz_engine_v5.h>

#ifdef __cplusplus
extern "C" {
#endif

s32 EquipUnit_HasEffect(EquipStatObj *provider, s32 effect_id)
{
    EquipItemKey unit_buf[4];
    EquipItemKey unit_key;
    void *unit_row = 0;
    u32 slot_idx;
    s32 eff_idx;

    for (slot_idx = 0; slot_idx < EQUIP_UNIT_EDIT_LIMIT; slot_idx++) {
        if (provider->GetUnitSlot(unit_buf, slot_idx)) {
            unit_key = unit_buf[0];
            unit_row = ItemDb_FindUnitRow(&unit_key);
            if (unit_row) {
                for (eff_idx = 0; eff_idx < EQUIP_UNIT_EFFECT_COUNT; eff_idx++) {
                    s32 cur_eff = EquipUnit_GetEffectId(unit_row, eff_idx);

                    if (cur_eff == effect_id)
                        return 1;
                }
            }
        }
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
