// FUN_02050080 - readable. matched: src/arm9/FUN_02050080.c
/* Destroy a CallbackObj: invoke its completion callback unless suppressed, then run base dtor. */
#include <psz_combat.h>

CallbackObj *CallbackObj_Dtor(CallbackObj *cb_obj)
{
    cb_obj->vtable = g_CallbackObjVtbl;
    if (!cb_obj->suppressed)
        cb_obj->on_destroy(cb_obj->cb_arg0, cb_obj->cb_arg1);
    AuraFxBase_Dtor(cb_obj);
    return cb_obj;
}
