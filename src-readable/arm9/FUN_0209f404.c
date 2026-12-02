// FUN_0209f404 - readable. matched: src/arm9/FUN_0209f404.c
/* Write param_val to the attached FieldEffectResource if one is bound. */
#include <psz_world_fx.h>

void FieldEffectObj_SetParam(FieldEffectObj *fx_obj, u32 fx_val)
{
    FieldEffectResource *res_handle = fx_obj->res_handle;

    if (res_handle)
        res_handle->fx_param = fx_val;
}
