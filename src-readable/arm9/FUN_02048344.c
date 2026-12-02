// FUN_02048344 - readable. matched: src/arm9/FUN_02048344.c
/* Construct an aura effect slot set with cleared primary and secondary slot arrays. */
#include <psz_stage_v3.h>

AuraFxSlotSetV3 *AuraFxSlotSet_Ctor(AuraFxSlotSetV3 *slot_set)
{
    s32 slot_idx;
    STAGE_V3_ASSIGN_VTABLE(slot_set->vtable, g_AuraFxSlotSetVtableV3);
    slot_set->single_mode = 0;
    for (slot_idx = 0; slot_idx < AURA_FX_SLOT_COUNT; slot_idx++) {
        slot_set->primary_slots[slot_idx] = 0;
        slot_set->secondary_slots[slot_idx] = 0;
    }
    return slot_set;
}
