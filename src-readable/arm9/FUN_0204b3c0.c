// FUN_0204b3c0 - readable. matched: src/arm9/FUN_0204b3c0.c
/* Start playback on one or all five animation slots of an aura node, respecting the reverse flag. */
#include <psz_stage_v5.h>

void AuraFxBase_PlayAnimSlotsV5(AuraFxBaseV5 *fx, s32 target_slot)
{
    if (fx->state <= 1) {
        FxModelObjV5 *fx_model = fx->model;
        if (fx_model) {
            s32 slot_idx = 0;
            s32 end_slot = FX_V5_ATTACH_SLOTS;
            if (target_slot < FX_V5_ATTACH_SLOTS) {
                slot_idx = target_slot;
                end_slot = STAGE_V5_S32(STAGE_V5_U32(target_slot) + 1);
            }
            for (; slot_idx < end_slot; slot_idx++) {
                u32 mask = FX_V5_BIT_SLOT_MASK(slot_idx);
                if (!(fx->flags & mask)) {
                    void *anm = Model3D_GetAnimCtrlV5(fx_model, slot_idx);
                    if (anm) {
                        AnimSlot_StartV5(anm);
                        if (fx->flags & FX_V5_FLAG_REVERSE) {
                            AnimSlot_SetFrameV5(anm, AnimSlot_GetLengthV5(anm) - 1);
                            AnimSlot_SetSpeedV5(anm, FX_V5_NEG_U32(fx->step_speed));
                        } else
                            AnimSlot_SetSpeedV5(anm, fx->step_speed);
                    }
                }
            }
        } else
            fx->flags &= ~FX_V5_FLAG_OWNER_ABSENT;
    }
}
