// FUN_020485c8 - readable. matched: src/arm9/FUN_020485c8.c
/* Apply a color selector index to all active secondary AuraFxNode slots in a slot set. */
#include <psz_combat.h>

void AuraFxSlotSet_ApplyPalette(AuraFxSlotSet *slot_set, s32 color_sel)
{
    s32 slot_idx;

    for (slot_idx = 0; slot_idx < AURAFX_SLOT_GROUP_SIZE; slot_idx++) {
        AuraFxNode *node = slot_set->secondary[slot_idx];

        if (node)
            AuraFx_SetColorSelector(node, color_sel);
    }
}
