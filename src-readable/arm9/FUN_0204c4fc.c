// FUN_0204c4fc - readable. matched: src/arm9/FUN_0204c4fc.c
/* Create or update a slicer weapon's combo trail object and attach its custom model draw callback. */
#include <psz_stage_v5.h>

void AuraFxTrailHost_BindTrailV5(AuraFxBaseV5 *fx, u32 arg_a, u32 arg_b, u32 arg_c)
{
    AuraFxTrailHostV5 *host = FX_V5_AS_TRAIL_HOST(fx);
    WeaponKey4V5 check_key = host->weapon_key;

    if (ItemKey_HasSubTypeV5(&check_key, 16)) {
        void *trail = host->trail_obj;
        if (trail)
            ComboTrail_UpdateArgsV5(trail, arg_a, arg_b);
        else {
            WeaponKey4V5 create_key = host->weapon_key;
            host->trail_obj = ComboTrail_CreateV5(fx->owner_id, fx->model, &create_key, arg_a, arg_b, arg_c);
        }
        if (host->trail_obj && fx->model) {
            Model3D_SetDrawCbV5(fx->model, g_AuraFxTrailDrawCbV5);
            Model3D_SetDrawCbArgV5(fx->model, fx);
        }
    }
}
