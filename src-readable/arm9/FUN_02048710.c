// FUN_02048710 - readable. matched: src/arm9/FUN_02048710.c
/* Tick a scaling aura node, registering its draw callback, easing scale down, and ramping alpha up. */
#include <psz_stage_v5.h>

s32 AuraFx_UpdateScaleAndAlphaV5(AuraFxBaseV5 *fx)
{
    AuraFxScaleSubV5 *sub = FX_V5_AS_SCALE_SUB(fx);
    s32 finished = AuraFx_TickBaseV5(fx);

    if (!finished && AuraFx_IsReadyV5(fx)) {
        s32 cur_val;
        s32 target_val;
        if (fx->model && sub->cb_enabled) {
            Model3D_SetDrawCbV5(fx->model, g_AuraFxScaleDrawCbV5);
            Model3D_SetDrawCbArgV5(fx->model, fx);
        }
        cur_val = sub->cur_scale;
        target_val = sub->base_scale;
        if (cur_val > target_val) {
            VecFx32 new_scale;
            sub->cur_scale = FX_V5_HALF_DECAY(target_val, cur_val);
            cur_val = sub->cur_scale;
            vec3_set(&new_scale, cur_val, cur_val, cur_val);
            fx->scale = new_scale;
        }
        cur_val = sub->alpha_cur;
        if (cur_val <= FX_V5_ALPHA_LIMIT && fx->model) {
            if (cur_val >= FX_V5_ALPHA_LIMIT)
                sub->alpha_cur = FX_V5_ALPHA_MAX;
            fx->alpha = sub->alpha_cur;
            sub->alpha_cur += FX_V5_ALPHA_STEP;
        }
    }
    return finished;
}
