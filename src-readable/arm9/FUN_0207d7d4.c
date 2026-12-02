// FUN_0207d7d4 - readable. matched: src/arm9/FUN_0207d7d4.c
/* Initialize a kind-29/30 aura effect, clamping mode 2..4 and selecting its animation code. */
#include <psz_menu_sys.h>

void TechAura29_Init(TechAura29 *aura, TechEffectRequest *request, u32 aura_mode)
{
    s32 anim_code;
    u32 base_mode = aura_mode;
    if (aura_mode - TECH_AURA29_MODE_CLAMP_MIN <= TECH_AURA29_MODE_CLAMP_SPAN)
        base_mode = TECH_AURA29_MODE_CLAMP_MIN;
    TechAuraBase_Init(aura, request, base_mode);
    anim_code = TECH_EFFECT_NONE;
    switch (aura_mode) {
    case 0:
        if (request->effect_kind == TECH_AURA29_KIND_A)
            anim_code = TECH_AURA29_ANIM_A0;
        else if (request->effect_kind == TECH_AURA29_KIND_B)
            anim_code = TECH_AURA29_ANIM_B0;
        break;
    case 1:
        if (request->effect_kind == TECH_AURA29_KIND_A)
            anim_code = TECH_AURA29_ANIM_A1;
        else if (request->effect_kind == TECH_AURA29_KIND_B)
            anim_code = TECH_AURA29_ANIM_B1;
        break;
    default:
        break;
    }
    aura->base.effect_flag = 1;
    aura->base.anim_code = anim_code;
    aura->base.anim_param = TECH_HITBOX_NONE_U32;
    aura->base.actor_flags |= TECH_EFFECT_FLAG_SYNC;
}
