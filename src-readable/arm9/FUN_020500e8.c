// FUN_020500e8 - readable. matched: src/arm9/FUN_020500e8.c
/* Arm a CallbackFx object after base initialization and store its mode, handler, and args. */
#include <psz_gameplay_v3.h>

void CallbackFx_Init(CallbackFxObj *fx, u32 mode, CallbackFxHandler handler, void *ctx, u32 arg)
{
    Gp3_CallbackFxBaseInit(fx);
    fx->state = CALLBACK_FX_STATE_ARMED;
    fx->mode = mode;
    fx->handler = handler;
    fx->ctx = ctx;
    fx->arg = arg;
}
