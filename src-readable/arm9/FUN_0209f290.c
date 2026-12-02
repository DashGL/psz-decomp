// FUN_0209f290 - readable. matched: src/arm9/FUN_0209f290.c
/* Lazily acquire the effect resource handle when both group and ID are valid. */
#include <psz_world_fx.h>

void FieldEffectObj_EnsureResource(FieldEffectObj *fx_obj)
{
    u32 res_grp = fx_obj->res_group;

    if (res_grp != FIELD_EFFECT_RES_INVALID) {
        u32 res_idx = fx_obj->res_id;

        if (res_idx != FIELD_EFFECT_RES_INVALID && !fx_obj->res_handle)
            fx_obj->res_handle = FieldEffect_AcquireResource(
                res_grp, res_idx, FIELD_EFFECT_DEFAULT_LAYER);
    }
}
