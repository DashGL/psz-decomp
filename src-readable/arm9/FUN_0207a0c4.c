// FUN_0207a0c4 - readable. matched: src/arm9/FUN_0207a0c4.c
/* Populate a mode-14 technique effect request and spawn its base effect. */
#include <psz_menu_sys.h>

void *TechEffect_SpawnMode14(s32 owner_id, const VecFx32 *origin_pos, s32 variant, s32 option_id)
{
    TechEffectRequest request;
    TechRequest_Reset(&request);
    request.effect_kind = TECH_EFFECT_KIND_MODE14;
    request.owner_id = owner_id;
    TechRequest_SetupParams(&request, TECH_EFFECT_KIND_MODE14);
    TechRequest_SetupResource(&request, request.effect_kind);
    if (option_id != TECH_EFFECT_NONE)
        request.option_id = option_id;
    request.pos = *origin_pos;
    request.param_a = 1;
    request.param_b = TECH_EFFECT_KIND_CHAIN21;
    request.param_c = TECH_EFFECT_NONE;
    request.flags |= TECH_EFFECT_FLAG_SYNC;
    return TechEffect_SpawnBase(&request, variant);
}
