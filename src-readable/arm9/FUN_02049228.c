// FUN_02049228 - readable. matched: src/arm9/FUN_02049228.c
/* Reset scale, color, animation slots, and reverse flag on an aura node and its child, freeing aux. */
#include <psz_stage_v5.h>

void AuraFx_ResetScaleAndChildrenV5(AuraFxBaseV5 *fx)
{
    VecFx32 unit_a;
    VecFx32 unit_b;
    AuraFxBaseV5 *child;

    fx->sub_mode = 0;
    fx->sub_state = 0;
    fx->sub_val_a = 0;
    unit_a.x = FX32_ONE;
    unit_a.y = FX32_ONE;
    unit_a.z = FX32_ONE;
    fx->scale = unit_a;
    AuraFx_SetColorScaleV5(fx, FX32_ONE);
    fx->flags &= ~FX_V5_FLAG_REVERSE;
    AuraFxBase_PlayAnimSlotsV5(fx, FX_V5_ATTACH_SLOTS);

    child = fx->sub_child;
    if (child) {
        child->sub_state = 0;
        child->sub_val_a = 0;
        unit_b.x = FX32_ONE;
        unit_b.y = FX32_ONE;
        unit_b.z = FX32_ONE;
        fx->sub_child->scale = unit_b;
        AuraFx_SetColorScaleV5(fx->sub_child, FX32_ONE);
        fx->sub_child->flags &= ~FX_V5_FLAG_REVERSE;
        AuraFxBase_PlayAnimSlotsV5(fx->sub_child, FX_V5_ATTACH_SLOTS);
    }
    FX_V5_DESTROY_EXTRA(fx, sub_alt);
}
