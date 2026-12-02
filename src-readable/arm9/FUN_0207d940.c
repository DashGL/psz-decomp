// FUN_0207d940 - readable. matched: src/arm9/FUN_0207d940.c
/* Initialize a kind-12/13 support aura and compute its horizontal scale from technique parameters. */
#include <psz_menu_sys.h>

void TechAura12_Init(TechAura12 *aura, TechEffectRequest *request, s32 tech_level, s32 aura_mode)
{
    s32 tech_type, effect_kind;
    fx32 xz_scale;
    VecFx32 scale_vec;
    TechParamWorkBuf work_buf;
    TechAuraBase_Init(aura, request, aura_mode);
    tech_type = TECH_EFFECT_NONE;
    effect_kind = request->effect_kind;
    if (effect_kind == TECH_AURA12_KIND_A && aura_mode == 0)
        tech_type = 7;
    else if (effect_kind == TECH_AURA12_KIND_A && aura_mode == 1)
        tech_type = 8;
    else if (effect_kind == TECH_AURA12_KIND_B && aura_mode == 0)
        tech_type = 9;
    else if (effect_kind == TECH_AURA12_KIND_B && aura_mode == 1)
        tech_type = 10;
    else if (aura_mode == 2)
        tech_type = 5;
    else if (aura_mode == 3)
        tech_type = 6;
    xz_scale = FX32_ONE;
    if (tech_type != TECH_EFFECT_NONE) {
        TechParam_GetTierEntry(&work_buf.raw, tech_type, tech_level, 1);
        Tech_CopyParamSliceUnpacked(work_buf);
        xz_scale = (work_buf.scale_param << FX32_SHIFT) / TECH_AURA12_SCALE_DIV;
    }
    scale_vec.x = xz_scale;
    scale_vec.y = FX32_ONE;
    scale_vec.z = xz_scale;
    aura->base.scale = scale_vec;
}
