// FUN_020485e8 - readable. matched: src/arm9/FUN_020485e8.c
/* Copy a scale vector into all active primary and secondary aura slot nodes. */
#include <psz_stage_v3.h>

void AuraFxSlotSet_SetScale(AuraFxSlotSetV3 *slot_set, const VecFx32 *scale)
{
    s32 slot_idx;
    for (slot_idx = 0; slot_idx < AURA_FX_SLOT_COUNT; slot_idx++) {
        AuraFxLayerNodeV3 *node = slot_set->primary_slots[slot_idx];
        if (node)
            node->base.scale = *scale;
        node = slot_set->secondary_slots[slot_idx];
        if (node)
            node->base.scale = *scale;
    }
}
