// FUN_0209f2bc - readable. matched: src/arm9/FUN_0209f2bc.c
/* Release the optional FieldEffectObj resource handle and clear the pointer. */
#include <psz_world_fx.h>

void FieldEffectObj_ReleaseResource(FieldEffectObj *fx_obj)
{
    if (fx_obj->res_handle) {
        FieldEffect_ReleaseResource(fx_obj->res_handle);
        fx_obj->res_handle = 0;
    }
}
