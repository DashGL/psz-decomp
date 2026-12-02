// FUN_020b6724 - readable. matched: src/arm9/FUN_020b6724.c
/* Look up an element-based fixed-point multiplier from a converted weapon's effect slots. */
#include <psz_engine_v5.h>

s32 EquipItem_GetElementScale(CharEquipCtx *ctx, EquipItemKey *source_key, s32 element_kind)
{
    EquipConvertedItem converted;
    EquipItemKey lookup_key = *source_key;
    s32 mapped_idx, elem_idx, target_eff, slot_idx;

    if (!ItemDb_ConvertItem(ctx->item_db_handle, &lookup_key, &converted))
        return FX32_ONE;
    elem_idx = -1;
    mapped_idx = EquipItem_MapElementIndex(ctx, element_kind);
    if (mapped_idx != -1)
        elem_idx = mapped_idx;
    else if (element_kind == EQUIP_ELEM_KIND_FALLBACK)
        elem_idx = EQUIP_ELEM_INDEX_FALLBACK;
    if (elem_idx == -1)
        return FX32_ONE;
    target_eff = g_EquipElementEffectTable[elem_idx];
    for (slot_idx = 0; slot_idx < EQUIP_WEAPON_EFFECT_COUNT; slot_idx++) {
        if (target_eff == EquipWeapon_GetEffectId(&converted, slot_idx)) {
            s32 scaled = ItemEffect_ScaleValue(
                EquipWeapon_GetEffectId(&converted, slot_idx),
                converted.slot_values[slot_idx]);
            return crt_fx_div_s32(scaled << FX32_SHIFT, 100);
        }
    }
    return FX32_ONE;
}
