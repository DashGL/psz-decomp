// FUN_020483f4 - readable. matched: src/arm9/FUN_020483f4.c
/* Spawn primary and secondary layer effect nodes for all three slots of an aura slot set. */
#include <psz_stage_v3.h>

void AuraFxSlotSet_Init(AuraFxSlotSetV3 *slot_set, void *src_req, s32 color_sel, s32 single_mode)
{
    AuraFxReqBufV3 req_buf;
    s32 slot_idx;
    slot_set->single_mode = single_mode;
    TechReq_InitFromSrcV3(&req_buf, src_req);
    req_buf.bank_kind = AURA_FX_BANK_KIND_EFFECT;
    req_buf.bank_slot = AURA_FX_BANK_SLOT_PRIMARY;
    EffectBank_GetHandlesV3(&req_buf, AURA_FX_BANK_SLOT_PRIMARY);
    for (slot_idx = 0; slot_idx < AURA_FX_SLOT_COUNT; slot_idx++)
        slot_set->primary_slots[slot_idx] = AuraFxLayerNode_Create(&req_buf, 0, slot_idx, single_mode);
    req_buf.bank_slot = AURA_FX_BANK_SLOT_SECONDARY;
    EffectBank_GetHandlesV3(&req_buf, AURA_FX_BANK_SLOT_SECONDARY);
    for (slot_idx = 0; slot_idx < AURA_FX_SLOT_COUNT; slot_idx++)
        slot_set->secondary_slots[slot_idx] = AuraFxLayerNode_Create(&req_buf, color_sel, slot_idx, single_mode);
}
