// FUN_02048578 - readable. matched: src/arm9/FUN_02048578.c
/* Toggle visibility for active primary and secondary slot nodes in an aura slot set. */
#include <psz_stage_v3.h>

void AuraFxSlotSet_SetVisible(AuraFxSlotSetV3 *slot_set, s32 enabled)
{
    s32 slot_idx;
    s32 slot_count = AURA_FX_SLOT_COUNT;
    if (slot_set->single_mode)
        slot_count = 1;
    for (slot_idx = 0; slot_idx < slot_count; slot_idx++) {
        if (slot_set->primary_slots[slot_idx])
            AuraFx_SetVisibleV3(slot_set->primary_slots[slot_idx], enabled);
        if (slot_set->secondary_slots[slot_idx])
            AuraFx_SetVisibleV3(slot_set->secondary_slots[slot_idx], enabled);
    }
}
