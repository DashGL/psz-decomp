// FUN_0204b450 - readable. matched: src/arm9/FUN_0204b450.c
/* Stop playback on one or all five animation slots of an aura node, or flag missing model. */
#include <psz_stage_v5.h>

void AuraFxBase_StopAnimSlotsV5(AuraFxBaseV5 *fx, s32 target_slot)
{
    if (fx->state <= 1) {
        FxModelObjV5 *fx_model = fx->model;
        if (fx_model) {
            s32 end_slot;
            s32 slot_idx = 0;
            end_slot = FX_V5_ATTACH_SLOTS;
            if (target_slot < FX_V5_ATTACH_SLOTS) {
                slot_idx = target_slot;
                end_slot = target_slot + 1;
            }
            for (; slot_idx < end_slot; slot_idx++) {
                void *anm = Model3D_GetAnimCtrlV5(fx_model, slot_idx);
                if (anm)
                    AnimSlot_StopV5(anm);
            }
            return;
        }
        fx->flags |= FX_V5_FLAG_OWNER_ABSENT;
    }
}
