// FUN_020500b0 - readable. matched: src/arm9/FUN_020500b0.c
/* Reset CallbackFx vtable, invoke pending callback if unconsumed, destroy base, and delete. */
#include <psz_gameplay_v2.h>

CallbackFxObj *CallbackFx_Delete(CallbackFxObj *fx_obj)
{
    fx_obj->vtable = g_CallbackFxVtbl;
    if (!fx_obj->consumed)
        fx_obj->callback_fn(fx_obj->cb_arg_a, fx_obj->cb_arg_b);
    Gp2_AuraFxBaseDtor(fx_obj);
    psz_delete(fx_obj);
    return fx_obj;
}
