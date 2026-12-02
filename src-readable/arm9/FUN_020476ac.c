// FUN_020476ac - readable. matched: src/arm9/FUN_020476ac.c
/* Tick an aura effect and seek/stop its FX animation slot once when ready and active. */
#include <psz_stage_v5.h>

s32 AuraFx_StartDelayedAnimV5(AuraFxBaseV5 *fx)
{
    s32 finished = AuraFx_TickBaseV5(fx);

    if (!finished
        && AuraFx_IsReadyV5(fx)
        && AuraFx_IsActiveV5(fx)
        && fx->model
        && !fx->sub_state) {
        void *fx_model = FX_V5_VOL_PTR(fx->model);
        if (fx_model) {
            void *anm_slot = Model3D_GetAnimCtrlV5(fx_model, FX_V5_ANIM_SLOT_FX);
            if (anm_slot) {
                AnimSlot_SetFrameV5(anm_slot, FX_V5_SHIFT_FX32(fx->sub_val_a));
                AnimSlot_StopV5(anm_slot);
                fx->sub_state = 1;
            }
        }
    }
    return finished;
}
