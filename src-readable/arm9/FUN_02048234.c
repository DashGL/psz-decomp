// FUN_02048234 - readable. matched: src/arm9/FUN_02048234.c
/* Initialize a burst aura node with randomized uniform scale, lifetime, speed, and alpha fade step. */
#include <psz_stage_v5.h>

void AuraFx_InitRandomizedBurstV5(AuraFxBaseV5 *fx, AtkDescFullV5 *desc, s32 burst_kind)
{
    VecFx32 base_scale;
    VecFx32 out_scale;
    u32 uniform_val;

    AuraFx_InitCommonV5(fx, desc, 1);
    base_scale = desc->vec_b;
    uniform_val = base_scale.x + StageRng_NextRangeV5(FX32_ONE);
    out_scale.x = uniform_val;
    out_scale.y = uniform_val;
    out_scale.z = uniform_val;
    fx->scale = out_scale;

    {
        u32 life_factor = 1;
        u32 speed_mult = 1;
        u32 rand_span;

        if (burst_kind == 1) {
            life_factor = 16;
            speed_mult = 8;
        }
        rand_span = StageRng_NextRangeV5(3) + 5;
        fx->lifetime = life_factor * (rand_span * fx->step_speed);
        fx->sub_state = speed_mult << 7;
        fx->sub_val_a = Arm_DivS32V5(FX_V5_ALPHA_MAX, rand_span);
        fx->alpha = FX_V5_ALPHA_MAX;
    }
}
