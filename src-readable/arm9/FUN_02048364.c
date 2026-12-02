// FUN_02048364 - readable. matched: src/arm9/FUN_02048364.c
/* Destroy an AuraFxSlotSet by releasing its 3 primary and 3 secondary AuraFxNode slots. */
#include <psz_combat.h>

AuraFxSlotSet *AuraFxSlotSet_Dtor(AuraFxSlotSet *slot_set)
{
    s32 slot_idx;

    slot_set->vtable = g_AuraFxSlotSetVtbl;
    for (slot_idx = 0; slot_idx < AURAFX_SLOT_GROUP_SIZE; slot_idx++) {
        if (slot_set->primary[slot_idx]) {
            AuraFx_ReleaseNode(slot_set->primary[slot_idx]);
            slot_set->primary[slot_idx] = 0;
        }
    }
    for (slot_idx = 0; slot_idx < AURAFX_SLOT_GROUP_SIZE; slot_idx++) {
        if (slot_set->secondary[slot_idx]) {
            AuraFx_ReleaseNode(slot_set->secondary[slot_idx]);
            slot_set->secondary[slot_idx] = 0;
        }
    }
    return slot_set;
}
