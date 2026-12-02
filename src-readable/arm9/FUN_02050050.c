// FUN_02050050 - readable. matched: src/arm9/FUN_02050050.c
/* Construct a CallbackFx object, bind its vtable, and clear all callback payload fields. */
#include <psz_gameplay_v3.h>

CallbackFxObj *CallbackFx_Ctor(CallbackFxObj *fx)
{
    Gp3_CallbackFxBaseCtor(fx);
    fx->vtable = g_CallbackFxVtbl;
    fx->mode = 0;
    fx->handler = 0;
    fx->ctx = 0;
    fx->arg = 0;
    fx->consumed = 0;
    return fx;
}
