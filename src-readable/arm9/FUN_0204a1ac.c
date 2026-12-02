// FUN_0204a1ac - readable. matched: src/arm9/FUN_0204a1ac.c
/* Animate a sine-wave scale pulse and yaw spin on an aura node and play periodic 3D pulse SFX. */
#include <psz_stage_v5.h>

s32 AuraFx_UpdateWavePulseV5(AuraFxBaseV5 *fx)
{
    AuraFxWaveSubV5 *wave_sub = FX_V5_AS_WAVE_SUB(fx);
    s32 finished = AuraFx_TickBaseV5(fx);

    if (!finished && AuraFx_IsReadyV5(fx) && wave_sub->active_state == 1) {
        s32 cur_step = wave_sub->cur_step;
        s32 duration = wave_sub->duration;
        if (duration > cur_step) {
            VecFx32 pulse_scale;
            s32 angle_idx = FX_V5_WAVE_ANGLE(cur_step, duration);
            s32 wave_sin = g_FxSinCosLutLowerV5[angle_idx * 2];
            s32 sx = STAGE_V5_FX_MUL(wave_sub->max_scale.x, wave_sin);
            s32 sy = STAGE_V5_FX_MUL(wave_sub->max_scale.y, wave_sin);
            s32 sz = STAGE_V5_FX_MUL(wave_sub->max_scale.z, wave_sin);

            vec3_set(&pulse_scale, sx, sy, sz);
            fx->scale = pulse_scale;
            fx->rot_y = FX_V5_WAVE_YAW_MULT * STAGE_V5_U32(wave_sin);
            AuraFxBase_RebuildRotMtxV5(fx);
            ++wave_sub->cur_step;
            fx->flags &= ~FX_V5_FLAG_WAVE_DONE;
        } else
            fx->flags |= FX_V5_FLAG_WAVE_DONE;
        if ((fx->elapsed / STAGE_V5_S32(fx->step_speed)) % FX_V5_WAVE_SFX_PERIOD == 0)
            FxAudio_Play3DV5(1, 4, &fx->pos, STAGE_V5_HANDLE_NONE);
    }
    return finished;
}
