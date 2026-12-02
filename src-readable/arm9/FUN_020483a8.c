// FUN_020483a8 - readable. matched: src/arm9/FUN_020483a8.c
/* Deleting destructor for AuraFxSlotSet: release all 6 AuraFxNode slots and free the set. */
#include <psz_combat.h>

AuraFxSlotSet *AuraFxSlotSet_DeletingDtor(AuraFxSlotSet *slot_set)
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
    psz_delete(slot_set);
    return slot_set;
}
