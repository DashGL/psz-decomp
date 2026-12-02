// FUN_02048304 - readable. matched: src/arm9/FUN_02048304.c
/* Allocate, construct, and populate a 3-slot aura effect slot set. */
#include <psz_stage_v3.h>

AuraFxSlotSetV3 *AuraFxSlotSet_Create(void *src_req, s32 color_sel, s32 single_mode)
{
    AuraFxSlotSetV3 *slot_set = psz_new(AURA_FX_SLOT_SET_SIZE);
    if (slot_set)
        slot_set = AuraFxSlotSet_Ctor(slot_set);
    if (slot_set)
        AuraFxSlotSet_Init(slot_set, src_req, color_sel, single_mode);
    return slot_set;
}
